/// Class that models a set of indicators
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/Types.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class IndicatorViewModel : public ViewModel
{
public:
    /// Construct a ControlIndicator ViewModel
    ///
    IndicatorViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// The possible states of the Alarm attribute
    enum class AlarmState : uint32_t
    {
        NoAlarm = 0,
        Alarm = 1,
        Warning = 2,
    };

    /// The possible states of the InputType attribute
    enum class InputTypeState : uint32_t
    {
        Unknown = 0,
        Wheel = 1,
        ApEngaged = 2,
        ApDisengaged = 3,
        Boat = 4,
        BoatWithPulse = 5,
        BoatWithArrow = 6,
        Anchor = 7,
        BoatWithForwardArrow = 8
    };



    /// Set the state of the Alarm attribute
    ///
    bool SetAlarm( AlarmState value );

    /// Set the state of the InputType attribute
    ///
    bool SetInputType(InputTypeState value );

    /// Set the state of the Backup attribute
    ///
    bool SetBackup( bool value );

    /// Set the state of the Control attribute
    ///
    bool SetControl( bool value );

    /// Set the text in the StationText attribute
    /// Note this will copy the value string into a local buffer
    /// up to MaximumStationTextLength
    ///
    bool SetStationText( const char* pvalue  );

    /// Set the state of the LocalControl attribute
    ///
    bool SetLocalControl( bool value );

    /// Set the state of the Locked attribute
    ///
    bool SetLockState( SDUDisplayTypes::LockState value );

    /// Set the state of the ThrottleShutdown attribute
    ///
    bool SetThrottleShutdown( bool value );

    /// Set the state of the EmergencyDisengage attribute
    ///
    bool SetEmergencyDisengage( bool value );

    /// Set the JETfighterStatus attribute
    ///
    bool SetFiFiStatus( SDUDisplayTypes::JETfighterStatus value );

    /// Set the DP Priority to be displayed in the indicator area
    ///
    bool SetDirectPropulsionPriority( HamJet::Types::HJTypes::DirectPropulsionControlPriority highestDirectPropulsionInControlPriority );

    /// The maximum length of the StationText char* attribute ( including terminating '\0' )
    static const uint32_t MaximumStationTextLength = 20;

private:
    char _stationTextBuffer[MaximumStationTextLength];

    const char* _pName = "indicator";

    // The attributes of this ViewModel
    // Note that to have attributes with enum values, uint32_t is used,
    // but the interface is specified as the enum. This allows the GUIAttribute
    // template class to automatically put them in messages
    GUIAttribute<uint32_t> _alarm;
    GUIAttribute<uint32_t> _inputType;
    GUIAttribute<bool> _backup;
    GUIAttribute<bool> _control;
    GUIAttribute<const char*> _stationText;
    GUIAttribute<bool> _localControl;
    GUIAttribute<int8_t> _lockState;
    GUIAttribute<bool> _throttleShutdown;
    GUIAttribute<bool> _emergencyDisengage;
    GUIAttribute<int8_t> _fifiStatus;
    GUIAttribute<int8_t> _directPropulsionPriority;

    // The minimum number of ticks each "positive" state should be shown for
    static const uint32_t _MinimumTicks = 1000;

};
}
