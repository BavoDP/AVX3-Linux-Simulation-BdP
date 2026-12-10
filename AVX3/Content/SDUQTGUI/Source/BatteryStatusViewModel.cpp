/// The ViewModel for the Battery Status
///

#include "BatteryStatusViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using SDUGUITypes::BatteryCharge;
using SDUGUITypes::BatteryStatus;
using SDUGUITypes::PowerSupplyStatus;
using SDUGUITypes::ShoreChargingState;
using HamJet::Protocols::GUIProtocol::IPCResult;

namespace
{
    const char* MakeName( uint32_t index )
    {
        switch ( index )
        {
            case 0:
                return "batterystatus_0";
            case 1:
                return "batterystatus_1";
            default:
                return nullptr;
        }
    }
}

BatteryStatusViewModel::BatteryStatusViewModel()
    :
    _isFitted( false ),
    _chargeLevel( BatteryCharge::Unknown ),
    _chargePercentage( UINT8_MAX ),
    _dischargePower( INT32_MAX ),
    _batteryStatus( BatteryStatus::Unknown ),
    _powerSupplyStatus( PowerSupplyStatus::None ),
    _shoreChargingState( ShoreChargingState::NotFitted ),
    _hasFault( false ),
    _timeToFull( "" )
{
    IPCServer::RegisterViewModel( "batterystatus", this );
}

BatteryStatusViewModel::BatteryStatusViewModel( const uint32_t index )
    :
    _isFitted( false ),
    _chargeLevel( BatteryCharge::Unknown ),
    _chargePercentage( UINT8_MAX ),
    _dischargePower( INT32_MAX ),
    _batteryStatus( BatteryStatus::Unknown ),
    _powerSupplyStatus( PowerSupplyStatus::None ),
    _shoreChargingState( ShoreChargingState::NotFitted ),
    _hasFault( false ),
    _timeToFull( "" )
{

    IPCServer::RegisterViewModel( MakeName( index ), this);
}

IPCResult BatteryStatusViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "isFitted" ) == 0 )
    {
        result = PopulateBool( _isFitted, value, changed );
        if ( changed )
        {
            emit isFittedChanged();
        }
    }
    else if ( strcmp( attrib, "chargeLevel" ) == 0 )
    {
        result = PopulateEnum( _chargeLevel, value, BatteryCharge::Count, changed );
        if ( changed )
        {
            emit chargeLevelChanged();
        }
    }
    else if ( strcmp( attrib, "dischargePower" ) == 0 )
    {
        result = PopulateInt( _dischargePower, value, changed );
        if ( changed )
        {
            emit dischargePowerChanged();
        }
    }
    else if ( strcmp( attrib, "batteryStatus" ) == 0 )
    {
        result = PopulateEnum( _batteryStatus, value, BatteryStatus::Count, changed );
        if ( changed )
        {
            emit batteryStatusChanged();
        }
    }
    else if ( strcmp( attrib, "powerSupplyStatus" ) == 0 )
    {
        result = PopulateEnum( _powerSupplyStatus, value, PowerSupplyStatus::Count, changed );
        if ( changed )
        {
            emit powerSupplyStatusChanged();
        }
    }
    else if ( strcmp( attrib, "shoreChargingState" ) == 0 )
    {
        result = PopulateEnum( _shoreChargingState, value, ShoreChargingState::Count, changed );
        if ( changed )
        {
            emit shoreChargingStateChanged();
        }
    }
    else if ( strcmp( attrib, "hasFault" ) == 0 )
    {
        result = PopulateBool( _hasFault, value, changed );
        if ( changed )
        {
            emit hasFaultChanged();
        }
    }
    else if ( strcmp( attrib, "timeToFull" ) == 0 )
    {
        result = PopulateQString( _timeToFull, value, changed );
        if ( changed )
        {
            emit timeToFullChanged();
        }
    }
    else if ( strcmp( attrib, "chargePercentage" ) == 0 )
    {
        result = PopulateInt( _chargePercentage, value, changed );
        if ( changed )
        {
            emit chargePercentageChanged();
        }
    }
    else
    {
        // Unknown attribute - not handled
    }

    return result;
}
