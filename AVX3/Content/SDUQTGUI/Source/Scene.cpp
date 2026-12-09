/// The Scene, containing all ViewModels for this GUI
///

#include "Scene.h"

using namespace AVX3;


Scene::Scene( bool frameless, QString splashScreenImagePath, bool enableFPSCounter ) :
    _main( frameless, enableFPSCounter ),
    _mainArea( splashScreenImagePath )
{ }


void Scene::SetContexts( QQmlContext * pcontext )
{
    if ( pcontext != nullptr )
    {
        pcontext->setContextProperty( "main", &_main );
        pcontext->setContextProperty( "mainArea", &_mainArea );
        pcontext->setContextProperty( "indicatorArea", &_indicatorArea );
        pcontext->setContextProperty( "softkeyArea", &_softkeyArea );
    }
}
