/// Class that models a set of indicators
///
///

// Includes
#include "IndicatorViewModel.h"
#include "HamRTime/Utilities/StringHelper.h"
#include <stdio.h>
#include "HamRTime/Timing/SystemTick.h"
#include "SDUDisplayParameters.h"

// Class Implementation

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using HamJet::RTE::Timing::SystemTick;

IndicatorViewModel::IndicatorViewModel() :
    _alarm( _pName, "alarm", static_cast<uint32_t>( AlarmState::NoAlarm ) ),
    _inputType( _pName, "inputtype", static_cast<uint32_t>( InputTypeState::Wheel ) ),
    _backup( _pName, "backup", false ),
    _control( _pName, "incontrol", false ),
    _stationText( _pName, "station", "Unknown" ),
    _localControl( _pName, "localcontrol", false ),
    _lockState( _pName, "lockState", static_cast<int32_t>( SDUDisplayTypes::LockState::NotLockable) ),
    _throttleShutdown( _pName, "lowrevs", false ),
    _emergencyDisengage( _pName, "emergency", false ),
    _fifiStatus( _pName, "fifi", static_cast<int32_t>( SDUDisplayTypes::JETfighterStatus::NotFitted ) ),
    _directPropulsionPriority( _pName, "directPropulsionPriority", 0 )
{
    // No need to initialise the _stationTextBuffer here
    // as it won't be used before it's set
}

void IndicatorViewModel::Refresh()
{
    _alarm.NotifyChanged();
    _inputType.NotifyChanged();
    _backup.NotifyChanged();
    _control.NotifyChanged();
    _stationText.NotifyChanged();
    _localControl.NotifyChanged();
    _lockState.NotifyChanged();
    _throttleShutdown.NotifyChanged();
    _emergencyDisengage.NotifyChanged();
    _fifiStatus.NotifyChanged();
    _directPropulsionPriority.NotifyChanged();
}

bool IndicatorViewModel::SetAlarm( AlarmState value )
{
    bool healedAlarm = ( ( value == AlarmState::NoAlarm ) &&
                         ( _alarm.Value() != static_cast<uint32_t>( AlarmState::NoAlarm ) ) );
    bool warningOverAlarm = ( ( value == AlarmState::Warning ) &&
                              ( _alarm.Value() == static_cast<uint32_t>( AlarmState::Alarm ) ) );

    uint32_t delta = SystemTick::GetTickCount() - _alarm.LastChanged();
    if ( ( healedAlarm || warningOverAlarm ) &&
         ( delta < _MinimumTicks ) )
    {
        // Don't turn off an alarm or a warning, or switch an alarm for a warning, if it hasn't been shown for long enough
        return false;
    }
    else
    {
        return _alarm.SetValue( static_cast<uint32_t>( value ) );
    }
}

bool IndicatorViewModel::SetInputType( IndicatorViewModel::InputTypeState value )
{
    return _inputType.SetValue( static_cast<uint32_t>(value) );
}

bool IndicatorViewModel::SetBackup( bool value )
{
    uint32_t delta = SystemTick::GetTickCount() - _backup.LastChanged();
    if ( ( value == false ) && ( _backup.Value() == true ) && ( delta < _MinimumTicks ) )
    {
        // Don't turn off the backup indicator if it hasn't been shown for long enough
        return false;
    }
    else
    {
        return _backup.SetValue( value );
    }
}

bool IndicatorViewModel::SetControl( bool value )
{
    return _control.SetValue( value );
}

bool IndicatorViewModel::SetStationText( const char* pvalue  )
{
    if ( pvalue == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    HamJet::RTE::Utilities::StringHelper::Format( _stationTextBuffer, MaximumStationTextLength, "%s", pvalue );
    return _stationText.SetValue( _stationTextBuffer );
}

bool IndicatorViewModel::SetLocalControl( bool value )
{
    uint32_t delta = SystemTick::GetTickCount() - _localControl.LastChanged();
    if ( ( value == false ) && ( _localControl.Value() == true ) && ( delta < _MinimumTicks ) )
    {
        // Don't turn off the local control indicator if it hasn't been shown for long enough
        return false;
    }
    else
    {
        return _localControl.SetValue( value );
    }
}

bool IndicatorViewModel::SetLockState( SDUDisplayTypes::LockState value )
{
    return _lockState.SetValue( static_cast<int8_t>(value) );
}

bool IndicatorViewModel::SetThrottleShutdown( bool value )
{
    uint32_t delta = SystemTick::GetTickCount() - _throttleShutdown.LastChanged();
    if ( ( value == false ) && ( _throttleShutdown.Value() == true ) && ( delta < _MinimumTicks ) )
    {
        // Don't turn off the throttle shutdown indicator if it hasn't been shown for long enough
        return false;
    }
    else
    {
        return _throttleShutdown.SetValue( value );
    }

}

bool IndicatorViewModel::SetEmergencyDisengage( bool value )
{
    uint32_t delta = SystemTick::GetTickCount() - _emergencyDisengage.LastChanged();
    if ( ( value == false ) && ( _emergencyDisengage.Value() == true ) && ( delta < _MinimumTicks ) )
    {
        // Don't turn off the emergency disengage indicator if it hasn't been shown for long enough
        return false;
    }
    else
    {
        return _emergencyDisengage.SetValue( value );
    }
}

bool IndicatorViewModel::SetFiFiStatus( SDUDisplayTypes::JETfighterStatus value )
{
    uint32_t delta = SystemTick::GetTickCount() - _fifiStatus.LastChanged();
    if ( ( value == SDUDisplayTypes::JETfighterStatus::Inactive ) &&
         ( static_cast<SDUDisplayTypes::JETfighterStatus>( _fifiStatus.Value() ) == SDUDisplayTypes::JETfighterStatus::Active ) && ( delta < _MinimumTicks ) )
    {
        // Don't turn off the FiFi active indicator if it hasn't been shown for long enough
        return false;
    }
    else
    {
        return _fifiStatus.SetValue( static_cast<int8_t>( value ) );
    }
}


bool IndicatorViewModel::SetDirectPropulsionPriority( DirectPropulsionControlPriority highestDirectPropulsionInControlPriority )
{
    /// SDUQTGUI uses 0 = None, 1=DP1, 2=DP2, etc.
    int8_t priority = (highestDirectPropulsionInControlPriority == DirectPropulsionControlPriority::None) ? 0
                                                                                                          : (int)highestDirectPropulsionInControlPriority + 1;
    return _directPropulsionPriority.SetValue( priority );
}