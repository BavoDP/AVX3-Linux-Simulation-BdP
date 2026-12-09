/// The Scene, containing all properties for this GUI
///
/// @file Scene.cpp
///

#include "Scene.h"
#include <QDateTime>

using namespace AVX3;

Scene::Scene()
    :
    _essid( "???" ),
    _passkey( "???" ),
    _time( "???" )
{
}

void Scene::SetContexts( QQmlContext * pcontext )
{
    if ( pcontext != nullptr )
    {
        pcontext->setContextProperty( "scene", this );
    }
}

void Scene::Tick()
{
    if ( PopulateESSID() )
    {
        emit essidChanged();
    }

    if ( PopulatePasskey() )
    {
        emit passkeyChanged();
    }

    if ( PopulateTime() )
    {
        emit timeChanged();
    }
}

bool AVX3::Scene::PopulateESSID()
{
    FILE *f;
    char str[100];

    f = fopen( "/tmp/wifi-properties/essid", "r" );

    if ( !f )
    {
        return false;
    }
    if ( fscanf( f, "%s", str ) != 1 )
    {
        fclose( f );
        return false;
    }
    fclose( f );

    if ( str != _essid )
    {
        _essid = str;
        return true;
    }
    else
    {
        return false;
    }
}

bool AVX3::Scene::PopulatePasskey()
{
    FILE *f;
    char str[100];

    f = fopen( "/tmp/wifi-properties/passwd", "r" );

    if ( !f )
    {
        return false;
    }
    if ( fscanf( f, "%s", str ) != 1 )
    {
        fclose( f );
        return false;
    }
    fclose( f );

    if ( str != _passkey )
    {
        _passkey = str;
        return true;
    }
    else
    {
        return false;
    }
}

bool AVX3::Scene::PopulateTime()
{
    QDateTime t = QDateTime::currentDateTimeUtc();
    _time = t.toString();
    // Time always changes on tick
    return true;
}

