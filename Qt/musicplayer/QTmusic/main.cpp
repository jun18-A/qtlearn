#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "musicmanager.h"
#include "playlistmodel.h"
#include "metadatareader.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    // 创建 C++ 对象实例
    MusicManager musicManager;
    PlaylistModel playlistModel;
    MetadataReader metadataReader;

    // 注册到 QML 上下文
    engine.rootContext()->setContextProperty("musicManager", &musicManager);
    engine.rootContext()->setContextProperty("playlistModel", &playlistModel);
    engine.rootContext()->setContextProperty("metadataReader", &metadataReader);

    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/QTmusic/Window.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}