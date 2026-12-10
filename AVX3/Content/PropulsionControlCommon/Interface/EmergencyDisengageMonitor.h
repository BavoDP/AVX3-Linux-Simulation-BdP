/// Monitors the Rollover and Engine Disengage sensors and triggers other classes to take appropriate actions when
/// these conditions are detected and healed.
///

#pragma once

#include "HamRTime/ErrorNo.h"
#include "HJHAL/HAL.h"
#include "PropulsionLineModeSTM.h"


namespace AVX3
{
class EmergencyDisengageMonitor
{
public:

    static void Init( HamJet::Drivers::HWMap::InputPin rollOverPin, HamJet::Drivers::HWMap::InputPin engineDisengagePin );

    /// Poll for Rollover and Engine Disengage every 50ms depending on NodeRecord Configuration.
    ///
    /// From PCU.vsd/ACT Rollover Response:
    /// Polling time should be set so that we will always be able to initiate Throttle Shutdown
    /// within 200ms of the Rollover switch activating.
    ///
    /// Done on CommandTick to avoid multiple concurrent accessing of the shared I2C Driver
    /// providing all GPIOTH pins.
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void Poll();

    /// Get whether any causes of Emergency Disengage were detected on the last Poll
    ///
    static bool IsEmergencyDisengageActive();

    /// http://hamctl/trac/ticket/9600
    /// Signal disengage in progress for 300ms on the rising edge of Emergency Disengage event.
    /// Note that this is different to the rising edge of the inputs.
    static constexpr uint32_t EmergencyInProgressDuration = 300;
    static bool EmergencyDisengageIsInProgress();

    /// Return true if emergency disengage is Continuous (rather than One-Shot)
    ///
    static bool IsDisengageContinuous() { return _emergencyDisengageLevel == EmergencyDisengageLevel::Continuous; }

    /// Handle Propulsion-Line Mode Changed
    ///
    /// @param previous        The previous state of the STM
    /// @param current         The current state of the STM
    ///
    /// @attribute Handler(PropulsionLineModeSTMChanged, Function)
    ///
    static void HandlePropulsionLineModeSTMChanged( PropulsionLineModeSTM::State previous,
                                                    PropulsionLineModeSTM::State current );

    /// @attribute Trigger(EmergencyDisengageActive, Function)
    ///
    static void EmergencyDisengageActive( bool signalChanged );

    /// @attribute Trigger(EmergencyDisengageInactive, Function)
    ///
    static void EmergencyDisengageInactive( bool signalChanged );

    static ErrorNo Status;

private:

    enum class EmergencyDisengageLevel
    {
        // Lowest
        Inactive = 0,
        // Transition into Throttle Shutdown. Change gear to neutral after neutral delay.
        OneShot,
        // Transition into Throttle Shutdown and stay in Throttle Shutdown. Change gear to neutral after neutral delay.
        Continuous
        // Highest
    };

    // Determine the highest level of emergency disengage
    static EmergencyDisengageLevel DetermineEmergencyDisengageLevel( bool priorIsRolloverDetected, bool priorIsEngineDisengageDetected, bool priorIsForcedEngineDisengageDetected,
                                                                     bool currentIsRolloverDetected, bool currentIsEngineDisengageDetected, bool currentIsForcedEngineDisengageDetected );

    // PENDING: http://hamctl/trac/ticket/8400 - For improvement of the Disengage delay/duration implementation
    //
    // Task #8399- http://hamctl/trac/ticket/8399 - On entry to Backup or Local the PCU will enter the
    // Engine Disengage mode (the same as if the external input "Engine Disengage" was asserted).
    //  - To simulate an external input "engine disengage" assertion, a timer is implemented to emulate an "input pulse"
    //    with 2000ms duration.
    //  - The system should not be in "Emergency Disengage" state for the whole duration of backup/local, hence
    //    the duration timer is implemented.
    //  - On entry to backup/local, a 500ms delay is implemented before it starts emulating "engine disengage" assertion.
    //    This is done so to ensure that the warning notification will be visible to the user. ( alarm notification on backup/local entry
    //    then warning notification "Jet Emergency Disengage"
    //
    // Expiry Timer works in ms.
    static constexpr uint32_t _EnterEmergencyDisengageOnEntryOrExitToBackupOrLocalDelay = 500;
    static constexpr uint32_t _EntryToOrExitFromBackupOrLocalEmergencyDisengageDuration = 2000;

    static bool _isForcedEngineDisengageDetected;
    static HamJet::RTE::Timing::ExpiryTimer _forcedEngineDisengageDurationTimer;
    static HamJet::RTE::Timing::ExpiryTimer _forceEngineDisengageDelayTimer;

    static HamJet::Drivers::HWMap::InputPin _rollOverPin;
    static HamJet::Drivers::HWMap::InputPin _engineDisengagePin;
    static bool _isRolloverDetected;
    static bool _isEngineDisengageDetected;

    static HamJet::RTE::Timing::ExpiryTimer _disengageIsInProgressTimer;
    static EmergencyDisengageLevel _emergencyDisengageLevel;
};

}
