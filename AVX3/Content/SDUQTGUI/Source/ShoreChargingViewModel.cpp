/// The ViewModel for the Shore Charging screen
///

#include "ShoreChargingViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

ShoreChargingViewModel::ShoreChargingViewModel()
    :
    _systemCount( 0 ),
    _power(),
    _buttonText( "" ),
    _buttonIsAvailable( false ),
    _plugIsConnected( false ),
    _plugIsFaulty( false ),
    _lockState( SDUGUITypes::ShoreChargingLockState::NotFitted )
{
    for ( uint32_t i = 0; i < _MaximumShoreChargingSystems; i++ )
    {
        _power.append( INT32_MAX );
    }
    IPCServer::RegisterViewModel( "shoreCharging", this );
}

IPCResult ShoreChargingViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;
    uint32_t index;

    if ( strcmp( attrib, "systemCount" ) == 0 )
    {
        result = PopulateInt( _systemCount, value, changed );
        if ( changed )
        {
            emit systemCountChanged();
        }
    }
    else if ( ( sscanf( attrib, "power_%u", &index ) == 1 ) &&
              ( index < _MaximumShoreChargingSystems ) )
    {
        result = PopulateInt( _power[index], value, changed );
        if (changed)
        {
            emit powerChanged();
        }
    }
    else if ( strcmp( attrib, "buttonText" ) == 0 )
    {
        result = PopulateQString( _buttonText, value, changed );
        if ( changed )
        {
            emit buttonTextChanged();
        }
    }
    else if ( strcmp( attrib, "buttonIsAvailable" ) == 0 )
    {
        result = PopulateBool( _buttonIsAvailable, value, changed );
        if ( changed )
        {
            emit buttonIsAvailableChanged();
        }
    }
    else if ( strcmp( attrib, "plugIsConnected" ) == 0 )
    {
        result = PopulateBool( _plugIsConnected, value, changed );
        if ( changed )
        {
            emit plugIsConnectedChanged();
        }
    }
    else if ( strcmp( attrib, "plugIsFaulty" ) == 0 )
    {
        result = PopulateBool( _plugIsFaulty, value, changed );
        if ( changed )
        {
            emit plugIsFaultyChanged();
        }
    }
    else if ( strcmp( attrib, "lockState" ) == 0 )
    {
        result = PopulateEnum( _lockState, value, SDUGUITypes::ShoreChargingLockState::Count, changed );
        if ( changed )
        {
            emit lockStateChanged();
        }
    }
    else
    {
    }

    return result;
}

