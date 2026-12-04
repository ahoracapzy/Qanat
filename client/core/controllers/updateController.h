#ifndef UPDATECONTROLLER_H
#define UPDATECONTROLLER_H

#include <QObject>
#include <QUrl>
#include <functional>
#include <QQmlEngine>
#include <QStringList>
#include <QTimer>

#include "core/repositories/secureAppSettingsRepository.h"

namespace UpdateState
{
    Q_NAMESPACE
    enum class State {
        Idle = 0,
        Downloading,
        ReadyToInstall,
        DownloadError
    };
    Q_ENUM_NS(State)

    inline void declareQmlUpdateStateEnum()
    {
        qmlRegisterUncreatableMetaObject(UpdateState::staticMetaObject, "UpdateState", 1, 0, "UpdateState",
                                         "Error: only enums");
    }
}

class UpdateController : public QObject
{
    Q_OBJECT
public:
    explicit UpdateController(SecureAppSettingsRepository* appSettingsRepository, QObject *parent = nullptr);

    QString getVersion() const;
    QString getReleaseDate() const;
    QString getDescription() const;
    QStringList getTags() const;
    QStringList getNewFeatures() const;
    QStringList getImprovements() const;
    QStringList getBugFixes() const;
    UpdateState::State getUpdateState() const;
    bool isStoreUpdate() const;
    bool isUpdateCheckRunning() const;
    bool isMandatory() const;
    bool isConnectionBlocked() const;
    int getDaysLeft() const;

public slots:
    void checkForUpdates();
    void checkInBackground();
    void startUpdate();
    void installUpdate();

signals:
    void updateFound();
    void updateNotFound();
    void updateCheckFailed();
    void updateStateChanged();
    void updateCheckRunningChanged();
    void enforcementChanged();

private:
    struct StoredState
    {
        QString version;
        qint64 firstSeen = 0;
        qint64 lastPromptDay = 0;
        int graceDays = 0;
        bool required = false;
    };

    void runCheck(bool manual);
    void fetchFromMirror(int mirrorIndex, bool manual);
    void fetchBytes(const QUrl &url, std::function<void(bool, QByteArray)> done);
    void handleManifest(const QByteArray &manifest, bool manual);
    void finishCheckWithFailure(bool manual);
    StoredState loadState() const;
    void saveState(const StoredState &state);
    void clearState();

    void setUpdateState(UpdateState::State state);
    void setUpdateCheckRunning(bool running);
    void downloadInstaller();
    void openStorePage() const;

    SecureAppSettingsRepository* m_appSettingsRepository;

    QString m_version;
    QString m_releaseDate;
    QString m_description;
    QStringList m_tags;
    QStringList m_newFeatures;
    QStringList m_improvements;
    QStringList m_bugFixes;
    QString m_downloadUrl;
    QString m_downloadSha256;
    QString m_releasePageUrl;
    bool m_mandatory = false;
    int m_daysLeft = 0;
    QTimer m_backgroundTimer;

    UpdateState::State m_updateState = UpdateState::State::Idle;
    bool m_updateCheckRunning = false;

#if defined(Q_OS_WINDOWS)
    int runWindowsInstaller(const QString &installerPath);
#elif defined(Q_OS_MACOS) && !defined(MACOS_NE)
    int runMacInstaller(const QString &installerPath);
#elif defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    int runLinuxInstaller(const QString &installerPath);
#endif
};

#endif // UPDATECONTROLLER_H
