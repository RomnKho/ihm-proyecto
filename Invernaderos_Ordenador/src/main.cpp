#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QUrl>

#include "controlinvernaderos.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Invernaderos");
    app.setOrganizationName("IHM-UPV");

    QQuickStyle::setStyle("Basic");

    ControlInvernaderos control;

    QQmlApplicationEngine engine;
    engine.addImportPath("qrc:/qml");

    engine.rootContext()->setContextProperty("controlador", &control);
    engine.rootContext()->setContextProperty("alarmasModel", control.alarmasModel());
    engine.rootContext()->setContextProperty("historicosModel", control.historicosModel());

    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed,
        &app, []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection
    );

    engine.load(QUrl(QStringLiteral("qrc:/qml/Main.qml")));
    return app.exec();
}
