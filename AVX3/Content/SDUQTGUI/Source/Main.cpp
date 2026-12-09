/// The entry point for the GUI application.
/// Sets up the IPCServer, the Scene and the main Window
///

#include "Scene.h"
#include "IPCServer.h"
#include "Types.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QScreen>
#include <QFontDatabase>
#include <QDateTime>

static QTextStream*  plogStream;
static const QtMessageHandler defaultMessageHandler = qInstallMessageHandler( 0 );

// This is installed by qInstallMessageHandler() below and hooks the QT event logging infrastructure
// to log any QT error/info messages into plogStream
void MessageHandler( QtMsgType type, const QMessageLogContext& context, const QString& msg )
{
    if ( plogStream == nullptr )
    {
        return;
    }

    switch ( type )
    {
        case QtDebugMsg:
            *plogStream << "Debug: ";
            break;
        case QtInfoMsg:
            *plogStream << "Info: ";
            break;
        case QtWarningMsg:
            *plogStream << "Warning: ";
            break;
        case QtCriticalMsg:
            *plogStream << "Critical: ";
            break;
        case QtFatalMsg:
            *plogStream << "Fatal: ";
            break;
    }
    *plogStream << context.file << ":" << context.line << " ";
    *plogStream << context.function << " ";
    if ( context.category != nullptr )
    {
        *plogStream << "[" << context.category << "] ";
    }

    *plogStream << msg << Qt::endl;

    ( *defaultMessageHandler )( type, context, msg );

    if ( type == QtFatalMsg )
    {
        abort();
    }
}

int32_t main( int32_t argc, char *argv[] )
{
    QString title = "SDUQTGUI";

    QGuiApplication app( argc, argv );

    // In Win32 if a pipe is specified assume it's going into a HWEmulator and is frameless.
    // It's nasty to have it frameless usually as you can't close it without task manager!
    bool frameless = false;

#ifdef WIN32
    QStringList args = app.arguments();
    // args[1] = Unit Instance
    // args[2] = NVStore Path

    // On Windows we open a log file (in the same folder as the .exe) for QT messages.
    // This is otherwise only available via debug-output. On Linux we retain the default
    // behaviour, and QT messages are routed, via STDERR, to our unmatched logs.
    QString logFileName = QCoreApplication::applicationDirPath() + "/SDUQTGUILog";
    if ( args.count() > 1 )
    {
        logFileName.append( "_" );
        logFileName.append( args[1] );
    }
    logFileName.append( ".txt" );
    QFile logFile( logFileName );
    if ( logFile.open( QIODevice::Text | QIODevice::WriteOnly ) )
    {
        static QTextStream logStream( &logFile );
        plogStream = &logStream;
        *plogStream << "Logging started: " << QDateTime::currentDateTimeUtc().toString() << Qt::endl;
        qInstallMessageHandler( MessageHandler );
    }

    QString pipeName = "\\\\.\\pipe\\gui_pipe";
    QString nvstorePath = QCoreApplication::applicationDirPath();
    // For Win32 we need to support multiple instances (with multiple corresponding node apps)
    // so SDUQTGUI.exe 2 will use pipe IPC_PIPE_NAME_2
    if ( args.count() > 1 )
    {
        frameless = true;
        pipeName.append( "_" );
        pipeName.append( args[1] );
        qDebug() << "Starting with pipe:" << pipeName << "\n";
        title.append( " " );
        title.append( args[1] );

        if ( args.count() > 2 )
        {
            // Add the NVStore path from the args.
            if ( args[2].startsWith( '/' ) || args[2].startsWith( '\\' ) || (args[2][1] == ':') )
            {
                // Absolute path!!!
                nvstorePath = args[2] + "\\SDU" + args[1];
            }
            else
            {
                // Relative path...
                nvstorePath.append( "\\" + args[2] + "\\SDU" + args[1]);
            }
        }
        else
        {
            // No NV Store specified - just use the Applications directory...
            nvstorePath.append( "\\SDU" + args[1] );
        }
    }
    else
    {
        nvstorePath.append( "\\SDU0" );
    }
    QString splashScreenSelectFilePath = nvstorePath + "\\com_0\\mnt\\small\\splashScreenSelect";
    QString enableFPSCounterFilePath = nvstorePath + "\\com_0\\mnt\\small\\enableFPSCounter";

#else
    QString pipeName = "/tmp/hj/gui_pipe";
    QString splashScreenSelectFilePath = "/mnt/small/splashScreenSelect";
    QString enableFPSCounterFilePath = "/mnt/small/enableFPSCounter";

#endif

    AVX3::IPCServer::Init( pipeName );
    SDUGUITypes::QMLWrapper::Register();

    QString pathToSplashScreenImage = "";
    QFile splashScreenPathFile( splashScreenSelectFilePath );
    if ( splashScreenPathFile.open( QIODevice::ReadOnly | QIODevice::Text ) )
    {
        QTextStream file( &splashScreenPathFile );
        // First line is the path to the Image...
        pathToSplashScreenImage.append( file.readLine() );
        splashScreenPathFile.close();
    }
    else
    {
        qInfo() << "Failed to open splashScreenImagePath File @:" << splashScreenSelectFilePath << " - defaulting...";
        // NOTE: The defaults here MUST be kept aligned with:
        //  - SDUDisplay: "SplashScreenSelector.cpp"
        //  - Linux: "avx3_extras/overlay/etc/init.d/rcS"
        pathToSplashScreenImage.append( "Images/HJBackGround" );
    }

    // We don't need to check the content of the file. Just whether it exists or not is our signal.
    bool enableFPSCounter = QFile::exists( enableFPSCounterFilePath );

    QQmlApplicationEngine engine;
    AVX3::Scene scene( frameless, pathToSplashScreenImage, enableFPSCounter );
    scene.SetContexts( engine.rootContext() );
    qInfo() << "Loading Main.qml";

    engine.load( QUrl( QStringLiteral( "qrc:/Views/Main.qml" ) ) );

    qInfo() << "Initialisation complete, executing Main.qml";

    return app.exec();
}
