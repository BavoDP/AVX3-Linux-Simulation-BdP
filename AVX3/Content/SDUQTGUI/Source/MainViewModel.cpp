/// The ViewModel for a main view.
///

#include "MainViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

MainViewModel::MainViewModel( bool frameless, bool enableFPSCounter ) :
    _Frameless( frameless ),
    _EnableFPSCounter( enableFPSCounter ),
    _externalProgrammingIsInProgress( false ),
    _inNightVisionColour( false )
{

    IPCServer::RegisterViewModel( "main", this );
}

IPCResult MainViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "inSupportExternalProgramming" ) == 0 )
    {
        result = PopulateInt( _externalProgrammingIsInProgress, value, changed );
        if ( changed )
        {
            emit inSupportExternalProgrammingChanged();
        }
    }
    else if ( strcmp( attrib, "inNightVision" ) == 0 )
    {
        result = PopulateBool( _inNightVisionColour, value, changed );
        if ( changed )
        {
            emit inNightVisionColourChanged();
        }
    }
    else
    {
    }

    return result;
}