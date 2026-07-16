// Date:   Thu Jul 16 20:58:16 2026
// Mail:   lunar_ubuntu@qq.com
// Author: https://github.com/xiaoqixian
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QSurfaceFormat>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName("KCalculator");
    app.setOrganizationName("KCalculator");

    // 设置 OpenGL 格式 (Qt5/Qt6 兼容)
    QSurfaceFormat format;
    format.setSamples(4);
    QSurfaceFormat::setDefaultFormat(format);

    QQmlApplicationEngine engine;

    // 加载 QML 文件（优先 qrc，其次本地文件系统）
    const QUrl url(QStringLiteral("qrc:/main.qml"));

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
        &app, []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.load(url);

    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    return app.exec();
}


