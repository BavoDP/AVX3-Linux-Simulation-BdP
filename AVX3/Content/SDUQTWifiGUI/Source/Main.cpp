/// The entry point for the GUI application.
/// Sets up the Scene and the main Window
///
/// @file   Main.cpp
///

#include "Scene.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QScreen>
#include <QFontDatabase>
#include <iostream>
#include <QTimer>

int32_t main( int32_t argc, char *argv[] )
{
    QString title = "SDUQTWifiGUI";
    QGuiApplication app( argc, argv );

    QQmlApplicationEngine engine;
    AVX3::Scene scene;
    QTimer timer;
    QObject::connect( &timer, SIGNAL( timeout() ), &scene, SLOT( Tick() ) );
    scene.SetContexts( engine.rootContext() );
    
    engine.load( QUrl( QStringLiteral( "qrc:/Views/Main.qml" ) ) );
    
    timer.start( 1000 );

    return app.exec();
}
