#include <QGuiApplication>
#include <QThread>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "weathergarabber.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    WeatherGrabber worker;

    engine.rootContext()->setContextProperty("myWeatherGrabber", &worker);
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    if(engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
