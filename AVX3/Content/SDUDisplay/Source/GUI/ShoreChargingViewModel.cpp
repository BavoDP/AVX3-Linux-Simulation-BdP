/// Class that models the View for Shore Charging
///

// Includes
#include "ShoreChargingViewModel.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities::Convert;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;


ShoreChargingViewModel::ShoreChargingViewModel() :
    _systemCount( _pName, "systemCount", 0 ),
    _power( _pName, "power_", 0 ),
    _plugIsConnected( _pName, "plugIsConnected", false ),
    _plugIsFaulty( _pName, "plugIsFaulty", false ),
    _lockState( _pName, "lockState", ShoreChargingLockState::NotFitted ),
    _buttonText( _pName, "buttonText", "" ),
    _buttonIsAvailable( _pName, "buttonIsAvailable", false )
{}

void ShoreChargingViewModel::Refresh()
{
    _systemCount.NotifyChanged();
    _power.NotifyChanged();
    _plugIsConnected.NotifyChanged();
    _plugIsFaulty.NotifyChanged();
    _lockState.NotifyChanged();
    _buttonText.NotifyChanged();
    _buttonIsAvailable.NotifyChanged();
}

bool ShoreChargingViewModel::SetSystemCount( uint32_t systemCount )
{
    if ( systemCount > _MaximumShoreChargingSystems )
    {
        return false;
    }
    return _systemCount.SetValue( systemCount );
}

bool ShoreChargingViewModel::SetPower( uint32_t index, HJTypes::PowerUltraHighBipolar value )
{
    if ( index > _MaximumShoreChargingSystems )
    {
        return false;
    }
    int32_t intValue = INT32_MAX;
    if ( IsInRange( value ) )
    {
        // Divide by 1000 as the base type for power is W but we want to show kW
        // Only need kW resolution
        intValue = Divide( ToInteger<int32_t>( value ), 1000 );
    }
    return _power.SetValue( index, intValue );
}

bool ShoreChargingViewModel::SetPlugIsConnected( bool isConnected )
{
    return _plugIsConnected.SetValue( isConnected );
}

bool ShoreChargingViewModel::SetPlugIsFaulty( bool isFaulty )
{
    return _plugIsFaulty.SetValue( isFaulty );
}

bool ShoreChargingViewModel::SetLockState( ShoreChargingLockState lockState )
{
    return _lockState.SetValue( lockState );
}

bool ShoreChargingViewModel::SetButtonText( const char* buttonText )
{
    return _buttonText.SetValue( buttonText );
}

bool ShoreChargingViewModel::SetButtonIsAvailable( bool isAvailable )
{
    return _buttonIsAvailable.SetValue( isAvailable );
}

