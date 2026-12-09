/// The ViewModel for the current Lamp Test
///

#include "LampTestViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

LampTestViewModel::LampTestViewModel() :
    _lampTestTime( 0 ),
    _lampTestInProgress( false ),
    _lampTestIsAvailable( true )
{
    IPCServer::RegisterViewModel( "lamptest", this );
}

IPCResult LampTestViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "lampTestTime" ) == 0 )
    {
        result = PopulateInt( _lampTestTime, value, changed );
        if ( changed )
        {
            emit lampTestTimeChanged();
        }
    }
    else if ( strcmp( attrib, "lampTestInProgress" ) == 0 )
    {
        result = PopulateBool( _lampTestInProgress, value, changed );
        if ( changed )
        {
            emit lampTestInProgressChanged();
        }
    }
    else if ( strcmp( attrib, "isAvailable" ) == 0 )
    {
        result = PopulateBool( _lampTestIsAvailable, value, changed );
        if ( changed )
        {
            emit lampTestIsAvailableChanged();
        }
    }
    else
    {
    }

    return result;
}
