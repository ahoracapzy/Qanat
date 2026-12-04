#include "updateController.h"

#include <QCryptographicHash>
#include <QDateTime>
#include <QDesktopServices>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTimer>
#include <QUrl>

#include "amneziaApplication.h"
#include "logger.h"
#include "version.h"
#include "core/utils/selfhosted/scriptsRegistry.h"
#include "core/utils/appUiConfig.h"
#include "core/utils/updateSecurity.h"

#if defined(Q_OS_ANDROID)
    #include "platforms/android/android_controller.h"
#endif

namespace
{
    Logger logger("UpdateController");

    constexpr int backgroundCheckIntervalMsecs = 6 * 60 * 60 * 1000;
    constexpr int requestTimeoutMsecs = 15000;
    constexpr qint64 maxManifestBytes = 256 * 1024;
    constexpr int defaultGraceDays = 10;
    constexpr int maxGraceDays = 365;

#if defined(Q_OS_WINDOWS)
    const QString kPlatformKey = QStringLiteral("windows");
    const QString kInstallerLocalPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/Qanat_installer.exe";
#elif defined(Q_OS_MACOS) && !defined(MACOS_NE)
    const QString kPlatformKey = QStringLiteral("macos");
    const QString kInstallerLocalPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/Qanat.pkg";
#elif defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    const QString kPlatformKey = QStringLiteral("linux");
    const QString kInstallerLocalPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/Qanat.run";
#else
    const QString kPlatformKey = QStringLiteral("other");
#endif

    QStringList stringListFromJsonValue(const QJsonValue &value)
    {
        QStringList result;
        for (const QJsonValue &item : value.toArray()) {
            const QString text = item.toString();
            if (!text.isEmpty()) {
                result.append(text);
            }
        }
        return result;
    }

    QStringList mirrorBaseUrls()
    {
        QStringList result;
        for (QString url : QString(UPDATE_BASE_URLS).split(',', Qt::SkipEmptyParts)) {
            url = url.trimmed();
            while (url.endsWith('/')) {
                url.chop(1);
            }
            if (updateSecurity::isHttpsUrl(url.toStdString())) {
                result.append(url);
            }
        }
        return result;
    }

    bool isHexSha256(const QString &value)
    {
        static const QRegularExpression pattern("^[0-9a-f]{64}$");
        return pattern.match(value).hasMatch();
    }
}

UpdateController::UpdateController(SecureAppSettingsRepository* appSettingsRepository, QObject *parent)
    : QObject(parent), m_appSettingsRepository(appSettingsRepository)
{
    m_backgroundTimer.setInterval(backgroundCheckIntervalMsecs);
    connect(&m_backgroundTimer, &QTimer::timeout, this, &UpdateController::checkInBackground);
}

QString UpdateController::getVersion() const
{
    return m_version;
}

QString UpdateController::getReleaseDate() const
{
    return m_releaseDate;
}

QString UpdateController::getDescription() const
{
    return m_description;
}

QStringList UpdateController::getTags() const
{
    return m_tags;
}

QStringList UpdateController::getNewFeatures() const
{
    return m_newFeatures;
}

QStringList UpdateController::getImprovements() const
{
    return m_improvements;
}

QStringList UpdateController::getBugFixes() const
{
    return m_bugFixes;
}

UpdateState::State UpdateController::getUpdateState() const
{
    return m_updateState;
}

bool UpdateController::isStoreUpdate() const
{
#if defined(Q_OS_IOS) || defined(MACOS_NE)
    return true;
#elif defined(Q_OS_ANDROID)
    return AndroidController::instance()->isPlay();
#else
    return false;
#endif
}

void UpdateController::setUpdateState(UpdateState::State state)
{
    if (m_updateState == state) {
        return;
    }
    m_updateState = state;
    emit updateStateChanged();
}

bool UpdateController::isUpdateCheckRunning() const
{
    return m_updateCheckRunning;
}

void UpdateController::setUpdateCheckRunning(bool running)
{
    if (m_updateCheckRunning == running) {
        return;
    }
    m_updateCheckRunning = running;
    emit updateCheckRunningChanged();
}

bool UpdateController::isMandatory() const
{
    return m_mandatory;
}

int UpdateController::getDaysLeft() const
{
    return m_daysLeft;
}

UpdateController::StoredState UpdateController::loadState() const
{
    StoredState state;
    if (!m_appSettingsRepository) {
        return state;
    }
    const QJsonObject json = QJsonDocument::fromJson(m_appSettingsRepository->updateStateJson().toUtf8()).object();
    state.version = json.value("version").toString();
    state.firstSeen = json.value("firstSeen").toVariant().toLongLong();
    state.lastPromptDay = json.value("lastPromptDay").toVariant().toLongLong();
    state.graceDays = json.value("graceDays").toInt();
    state.required = json.value("required").toBool();
    return state;
}

void UpdateController::saveState(const StoredState &state)
{
    if (!m_appSettingsRepository) {
        return;
    }
    QJsonObject json;
    json.insert("version", state.version);
    json.insert("firstSeen", QString::number(state.firstSeen));
    json.insert("lastPromptDay", QString::number(state.lastPromptDay));
    json.insert("graceDays", state.graceDays);
    json.insert("required", state.required);
    m_appSettingsRepository->setUpdateStateJson(QString::fromUtf8(QJsonDocument(json).toJson(QJsonDocument::Compact)));
}

void UpdateController::clearState()
{
    if (m_appSettingsRepository) {
        m_appSettingsRepository->setUpdateStateJson(QString());
    }
}

bool UpdateController::isConnectionBlocked() const
{
    const StoredState state = loadState();
    if (!state.required || state.version.isEmpty()) {
        return false;
    }
    if (updateSecurity::compareVersions(state.version.toStdString(), APP_VERSION) <= 0) {
        return false;
    }
    return updateSecurity::evaluateEnforcement(QDateTime::currentSecsSinceEpoch(), state.firstSeen, state.graceDays,
                                               state.lastPromptDay, true)
            .blocked;
}

void UpdateController::checkForUpdates()
{
    runCheck(true);
}

void UpdateController::checkInBackground()
{
    if (!m_backgroundTimer.isActive()) {
        m_backgroundTimer.start();
    }
    runCheck(false);
}

void UpdateController::runCheck(bool manual)
{
#if !CLIENT_ENABLE_APP_UPDATES
    Q_UNUSED(manual)
    return;
#endif

    if (m_updateCheckRunning) {
        return;
    }

    if (QByteArray(UPDATE_PUBLIC_KEY).isEmpty() || mirrorBaseUrls().isEmpty()) {
        logger.error() << "Update channel is not configured";
        if (manual) {
            emit updateCheckFailed();
        }
        return;
    }

    setUpdateCheckRunning(true);
    fetchFromMirror(0, manual);
}

void UpdateController::fetchBytes(const QUrl &url, std::function<void(bool, QByteArray)> done)
{
    QNetworkRequest request(url);
    request.setTransferTimeout(requestTimeoutMsecs);

    QNetworkReply *reply = amnApp->networkManager()->get(request);
    QObject::connect(reply, &QNetworkReply::finished, this, [reply, done]() {
        reply->deleteLater();
        const bool ok = reply->error() == QNetworkReply::NoError
                && reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() == 200;
        done(ok, ok ? reply->read(maxManifestBytes + 1) : QByteArray());
    });
}

void UpdateController::fetchFromMirror(int mirrorIndex, bool manual)
{
    const QStringList mirrors = mirrorBaseUrls();
    if (mirrorIndex >= mirrors.size()) {
        finishCheckWithFailure(manual);
        return;
    }

    const QString base = mirrors.at(mirrorIndex);
    fetchBytes(QUrl(base + "/manifest.json"), [this, base, mirrorIndex, manual](bool manifestOk, QByteArray manifest) {
        if (!manifestOk || manifest.size() > maxManifestBytes) {
            fetchFromMirror(mirrorIndex + 1, manual);
            return;
        }

        fetchBytes(QUrl(base + "/manifest.json.sig"), [this, manifest, mirrorIndex, manual](bool signatureOk, QByteArray signature) {
            if (!signatureOk) {
                fetchFromMirror(mirrorIndex + 1, manual);
                return;
            }

            if (!updateSecurity::verifyEd25519(manifest.toStdString(), signature.trimmed().toStdString(), UPDATE_PUBLIC_KEY)) {
                logger.error() << "Update manifest signature is invalid";
                fetchFromMirror(mirrorIndex + 1, manual);
                return;
            }

            handleManifest(manifest, manual);
        });
    });
}

void UpdateController::finishCheckWithFailure(bool manual)
{
    setUpdateCheckRunning(false);
    if (manual) {
        emit updateCheckFailed();
    }
}

void UpdateController::handleManifest(const QByteArray &manifest, bool manual)
{
    setUpdateCheckRunning(false);

    const QJsonObject data = QJsonDocument::fromJson(manifest).object();
    const QString version = data.value("version").toString();
    if (version.isEmpty()) {
        logger.error() << "Update manifest has no version";
        finishCheckWithFailure(manual);
        return;
    }

    if (updateSecurity::compareVersions(version.toStdString(), APP_VERSION) <= 0) {
        logger.info() << "No application update available";
        clearState();
        m_mandatory = false;
        m_daysLeft = 0;
        emit enforcementChanged();
        if (manual) {
            emit updateNotFound();
        }
        return;
    }

    const QJsonObject platformDownload = data.value("downloads").toObject().value(kPlatformKey).toObject();
    const QString downloadUrl = platformDownload.value("url").toString();
    const QString downloadSha256 = platformDownload.value("sha256").toString().toLower();
    const QString releasePage = data.value("release_page").toString();

    bool payloadValid = true;
#if defined(Q_OS_ANDROID)
    payloadValid = isStoreUpdate() || updateSecurity::isHttpsUrl(releasePage.toStdString());
#elif !defined(Q_OS_IOS) && !defined(MACOS_NE)
    payloadValid = updateSecurity::isHttpsUrl(downloadUrl.toStdString()) && isHexSha256(downloadSha256);
#endif
    if (!payloadValid) {
        logger.error() << "Update manifest has no valid download for this platform";
        finishCheckWithFailure(manual);
        return;
    }

    m_version = version;
    m_releaseDate = data.value("release_date").toString();
    m_description = data.value("description").toString();
    m_tags = stringListFromJsonValue(data.value("tags"));
    m_newFeatures = stringListFromJsonValue(data.value("new_features"));
    m_improvements = stringListFromJsonValue(data.value("improvements"));
    m_bugFixes = stringListFromJsonValue(data.value("bug_fixes"));
    m_downloadUrl = downloadUrl;
    m_downloadSha256 = downloadSha256;
    m_releasePageUrl = releasePage;

    const bool required = data.value("required").toBool();
    const int graceDays = qBound(0, data.value("grace_days").toInt(defaultGraceDays), maxGraceDays);
    const qint64 now = QDateTime::currentSecsSinceEpoch();

    StoredState state = loadState();
    if (state.version != version) {
        state = StoredState();
        state.version = version;
        state.firstSeen = now;
    }
    state.graceDays = graceDays;
    state.required = required;

    const updateSecurity::Enforcement enforcement =
            updateSecurity::evaluateEnforcement(now, state.firstSeen, state.graceDays, state.lastPromptDay, state.required);

    m_mandatory = required;
    m_daysLeft = enforcement.daysLeft;

    const bool showDialog = manual || enforcement.promptToday;
    if (showDialog) {
        state.lastPromptDay = now / updateSecurity::secondsPerDay;
    }
    saveState(state);
    emit enforcementChanged();

    logger.info() << "Application update available:" << m_version;
    if (showDialog) {
        setUpdateState(UpdateState::State::Idle);
        emit updateFound();
    }
}

void UpdateController::openStorePage() const
{
    if (!m_releasePageUrl.isEmpty()) {
        QDesktopServices::openUrl(QUrl(m_releasePageUrl));
    }
}

void UpdateController::startUpdate()
{
    if (isStoreUpdate()) {
        openStorePage();
        return;
    }

#if defined(Q_OS_ANDROID)
    if (m_releasePageUrl.isEmpty()) {
        logger.error() << "Release page URL is empty";
        setUpdateState(UpdateState::State::DownloadError);
        return;
    }
    QDesktopServices::openUrl(QUrl(m_releasePageUrl));
#elif !defined(Q_OS_IOS) && !defined(MACOS_NE)
    downloadInstaller();
#endif
}

void UpdateController::downloadInstaller()
{
#if !defined(Q_OS_ANDROID) && !defined(Q_OS_IOS) && !defined(MACOS_NE)
    if (m_updateState == UpdateState::State::Downloading) {
        return;
    }

    if (!updateSecurity::isHttpsUrl(m_downloadUrl.toStdString()) || m_downloadSha256.isEmpty()) {
        logger.error() << "Download URL or checksum is empty";
        setUpdateState(UpdateState::State::DownloadError);
        return;
    }

    setUpdateState(UpdateState::State::Downloading);

    QNetworkRequest request;
    request.setTransferTimeout(30000);
    request.setUrl(QUrl(m_downloadUrl));

    QNetworkReply *reply = amnApp->networkManager()->get(request);

    QObject::connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            logger.error() << "Installer download failed, network error:" << static_cast<int>(reply->error())
                           << reply->errorString();
            logger.error() << "HTTP status:" << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            setUpdateState(UpdateState::State::DownloadError);
            return;
        }

        const QByteArray payload = reply->readAll();
        const QString actualSha256 = QString::fromLatin1(QCryptographicHash::hash(payload, QCryptographicHash::Sha256).toHex());
        if (actualSha256 != m_downloadSha256) {
            logger.error() << "Installer checksum mismatch, refusing to install";
            setUpdateState(UpdateState::State::DownloadError);
            return;
        }

        QFile file(kInstallerLocalPath);
        if (!file.open(QIODevice::WriteOnly)) {
            logger.error() << "Failed to open installer file for writing:" << kInstallerLocalPath
                           << "Error:" << file.errorString();
            setUpdateState(UpdateState::State::DownloadError);
            return;
        }

        if (file.write(payload) == -1) {
            logger.error() << "Failed to write installer data to file:" << kInstallerLocalPath
                           << "Error:" << file.errorString();
            file.close();
            setUpdateState(UpdateState::State::DownloadError);
            return;
        }

        file.close();
        setUpdateState(UpdateState::State::ReadyToInstall);
    });
#endif
}

void UpdateController::installUpdate()
{
#if !defined(Q_OS_ANDROID) && !defined(Q_OS_IOS) && !defined(MACOS_NE)
    if (m_updateState != UpdateState::State::ReadyToInstall) {
        logger.error() << "Installer is not downloaded yet";
        return;
    }

    // The installer sits in a temporary folder between the download and this click. Check it
    // again right before running it, so a file that was swapped in the meantime is never started.
    {
        QFile installerFile(kInstallerLocalPath);
        QCryptographicHash hash(QCryptographicHash::Sha256);
        const bool readable = installerFile.open(QIODevice::ReadOnly) && hash.addData(&installerFile);
        installerFile.close();
        if (!readable || QString::fromLatin1(hash.result().toHex()) != m_downloadSha256) {
            logger.error() << "Installer on disk does not match the signed checksum, refusing to run it";
            QFile::remove(kInstallerLocalPath);
            setUpdateState(UpdateState::State::DownloadError);
            return;
        }
    }

    int started = -1;
    #if defined(Q_OS_WINDOWS)
    started = runWindowsInstaller(kInstallerLocalPath);
    #elif defined(Q_OS_MACOS) && !defined(MACOS_NE)
    started = runMacInstaller(kInstallerLocalPath);
    #elif defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    started = runLinuxInstaller(kInstallerLocalPath);
    #endif

    // The installer refuses to replace a running app, so the app closes itself once the installer is up.
    // The user does not have to quit it by hand.
    if (started == 0) {
        QTimer::singleShot(1500, this, []() { amnApp->forceQuit(); });
    }
#endif
}

#if defined(Q_OS_WINDOWS)
int UpdateController::runWindowsInstaller(const QString &installerPath)
{
    qint64 pid;
    bool success = QProcess::startDetached(installerPath, QStringList(), QString(), &pid);

    if (success) {
        logger.info() << "Installation process started with PID:" << pid;
    } else {
        logger.error() << "Failed to start installation process";
        return -1;
    }

    return 0;
}
#endif

#if defined(Q_OS_MACOS) && !defined(MACOS_NE)
int UpdateController::runMacInstaller(const QString &installerPath)
{
    // Create temporary directory for extraction
    QTemporaryDir extractDir;
    extractDir.setAutoRemove(false);
    if (!extractDir.isValid()) {
        logger.error() << "Failed to create temporary directory";
        return -1;
    }
    logger.info() << "Temporary directory created:" << extractDir.path();

    // Create script file in the temporary directory
    QString scriptPath = extractDir.path() + "/mac_installer.sh";
    QFile scriptFile(scriptPath);
    if (!scriptFile.open(QIODevice::WriteOnly)) {
        logger.error() << "Failed to create script file";
        return -1;
    }

    // Get script content from registry
    QString scriptContent = amnezia::scriptData(amnezia::ClientScriptType::mac_installer);
    if (scriptContent.isEmpty()) {
        logger.error() << "macOS installer script content is empty";
        scriptFile.close();
        return -1;
    }

    scriptFile.write(scriptContent.toUtf8());
    scriptFile.close();
    logger.info() << "Script file created:" << scriptPath;

    // Make script executable
    QFile::setPermissions(scriptPath, QFile::permissions(scriptPath) | QFile::ExeUser);

    // Start detached process
    qint64 pid;
    bool success =
            QProcess::startDetached("/bin/bash", QStringList() << scriptPath << extractDir.path() << installerPath, extractDir.path(), &pid);

    if (success) {
        logger.info() << "Installation process started with PID:" << pid;
    } else {
        logger.error() << "Failed to start installation process";
        return -1;
    }

    return 0;
}
#endif

#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
int UpdateController::runLinuxInstaller(const QString &installerPath)
{
    QFile::setPermissions(installerPath, QFile::permissions(installerPath) | QFile::ExeUser);

    qint64 pid;
    bool success = QProcess::startDetached(installerPath, QStringList(), QString(), &pid);

    if (success) {
        logger.info() << "Installation process started with PID:" << pid;
    } else {
        logger.error() << "Failed to start installation process";
        return -1;
    }

    return 0;
}
#endif
