// Renders one QML page of the app to a PNG, offscreen, with fake controllers.
// Usage: shot <import paths separated by ;> <qml file> <out.png> <width> <height> <scale> [stubs.js]
// Environment: SHOT_RCC = compiled images.rcc (icons and the app font)
// A stub file is a JavaScript object: every key becomes a context property. The special key
// __models builds list models: { Name: { roles: [...], rows: [{...}] } }.
#include <QGuiApplication>
#include <QResource>
#include <QFontDatabase>
#include "ui/utils/pageEnum.h"
#include "updatestate_stub.h"
#include <QQuickView>
#include <QQmlEngine>
#include <QQuickItem>
#include <QImage>
#include <QTimer>
#include <QFile>
#include <QStandardItemModel>
#include <QVariantMap>
#include <QVariantList>
#include <QJSValueIterator>
#include <QQmlContext>
#include <QElapsedTimer>
int main(int argc, char **argv) {
    qputenv("QT_QPA_PLATFORM", "offscreen"); qputenv("QT_QUICK_BACKEND", "software");
    QGuiApplication app(argc, argv);
    if (argc < 7) return 64;
    QResource::registerResource(qEnvironmentVariable("SHOT_RCC"));
    QGuiApplication::setFont(QFont("PT Root UI VF"));
    PageLoader::declareQmlPageEnum();
    UpdateState::declareQmlUpdateStateEnum();
    QFontDatabase::addApplicationFont(":/fonts/pt-root-ui_vf.ttf");
    QQuickView view;
    for (const QString &p : QString(argv[1]).split(';')) if (!p.isEmpty()) view.engine()->addImportPath(p);
    if (argc > 7) {
        QFile f(argv[7]);
        if (f.open(QIODevice::ReadOnly)) {
            QJSValue all = view.engine()->evaluate(QString::fromUtf8(f.readAll()), argv[7]);
            if (all.isError()) { qWarning() << "stub error:" << all.toString(); return 4; }
            QJSValueIterator it(all);
            while (it.hasNext()) {
                it.next();
                if (it.name() == "__models") {
                    const QVariantMap models = it.value().toVariant().toMap();
                    for (auto m = models.begin(); m != models.end(); ++m) {
                        const QVariantMap spec = m.value().toMap();
                        const QStringList roles = spec.value("roles").toStringList();
                        auto *model = new QStandardItemModel(&view);
                        QHash<int, QByteArray> names;
                        for (int i = 0; i < roles.size(); ++i) names[Qt::UserRole + 1 + i] = roles[i].toUtf8();
                        model->setItemRoleNames(names);
                        for (const QVariant &row : spec.value("rows").toList()) {
                            const QVariantMap r = row.toMap();
                            auto *item = new QStandardItem;
                            for (int i = 0; i < roles.size(); ++i) item->setData(r.value(roles[i]), Qt::UserRole + 1 + i);
                            model->appendRow(item);
                        }
                        view.rootContext()->setContextProperty(m.key(), model);
                    }
                    continue;
                }
                view.rootContext()->setContextProperty(it.name(), QVariant::fromValue(it.value()));
            }
        }
    }
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    view.setSource(QUrl::fromLocalFile(argv[2]));
    if (view.status() != QQuickView::Ready) { for (auto &e : view.errors()) qWarning().noquote() << e.toString(); return 2; }
    const int w = atoi(argv[4]), h = atoi(argv[5]);
    view.resize(w, h); view.show();
    QElapsedTimer t; t.start();
    while (t.elapsed() < 900) app.processEvents(QEventLoop::AllEvents, 50);
    QImage img = view.grabWindow();
    double s = atof(argv[6]);
    if (s != 1.0) img = img.scaled(int(img.width()*s), int(img.height()*s), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    return img.save(argv[3]) ? 0 : 3;
}
