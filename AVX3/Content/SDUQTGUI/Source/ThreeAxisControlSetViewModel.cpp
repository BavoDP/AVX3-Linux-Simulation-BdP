/// The ViewModel for the ThreeAxisControlSet Screen
///

#include "ThreeAxisControlSetViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

ThreeAxisControlSetViewModel::ThreeAxisControlSetViewModel()
    :
    _surge( 0 ),
    _sway( 0 ),
    _yaw( 0 )
{
    IPCServer::RegisterViewModel( "threeaxisinput", this );
}

IPCResult ThreeAxisControlSetViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* pattribute = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* pfield = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( pattribute, "yaw" ) == 0 )
    {
        result = PopulateInt( _yaw, pfield, changed );
        if ( changed )
        {
            emit yawChanged();
        }
    }
    else if ( strcmp( pattribute, "sway" ) == 0 )
    {
        result = PopulateInt( _sway, pfield, changed );
        if ( changed )
        {
            emit swayChanged();
        }
    }
    else if ( strcmp( pattribute, "surge" ) == 0 )
    {
        result = PopulateInt( _surge, pfield, changed );
        if ( changed )
        {
            emit surgeChanged();
        }
    }
    else
    {
        // Not handled
    }

    return result;
}
