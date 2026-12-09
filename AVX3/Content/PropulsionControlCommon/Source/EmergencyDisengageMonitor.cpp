/// Monitors the Rollover and Engine Disengage sensors and triggers other classes to take appropriate actions when
/// these conditions are detected and healed.
///

// Includes
#include "EmergencyDisengageMonitor.h"

#include "PropulsionControlParameters.h"
#include "PropulsionOutputController.h"
#include "InterlockOverrideMonitor.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Utilities;

ErrorNo EmergencyDisengageMonitor::Status = ErrorNotInitialised;

bool EmergencyDisengageMonitor::_isForcedEngineDisengageDetected = false;
HamJet::RTE::Timing::ExpiryTimer EmergencyDisengageMonitor::_forceEngineDisengageDelayTimer;
HamJet::RTE::Timing::ExpiryTimer EmergencyDisengageMonitor::_forcedEngineDisengageDurationTimer;


HWMap::InputPin EmergencyDisengageMonitor::_rollOverPin( (HWMap::InputPin)HWMap::ChannelNone );
HWMap::InputPin EmergencyDisengageMonitor::_engineDisengagePin( (HWMap::InputPin)HWMap::ChannelNone );
bool EmergencyDisengageMonitor::_isRolloverDetected = false;
bool EmergencyDisengageMonitor::_isEngineDisengageDetected = false;

HamJet::RTE::Timing::ExpiryTimer EmergencyDisengageMonitor::_disengageIsInProgressTimer;
EmergencyDisengageMonitor::EmergencyDisengageLevel EmergencyDisengageMonitor::_emergencyDisengageLevel( EmergencyDisengageMonitor::EmergencyDisengageLevel::Inactive );


void EmergencyDisengageMonitor::Init( HWMap::InputPin rollOverPin, HWMap::InputPin engineDisengagePin )
{
    _rollOverPin = rollOverPin;
    _engineDisengagePin = engineDisengagePin;

    Status = ErrorNo::ErrorOK;
}

void EmergencyDisengageMonitor::Poll()
{
    if ( Status == ErrorNo::ErrorOK )
    {
        const bool priorIsRolloverDetected = _isRolloverDetected;
        const bool priorIsEngineDisengageDetected = _isEngineDisengageDetected;
        const bool priorIsForcedEngineDisengageDetected = _isForcedEngineDisengageDetected;

        if ( ( _rollOverPin != (HWMap::InputPin)HWMap::ChannelNone ) &&
             PropulsionControlParameters::RolloverStateInputIsFitted() )
        {
            // NOTE that if the call to ReadPin() fails (for whatever reason), then '_isRolloverDetected' will
            // stay at whatever value we read last - or the initial value if we have never successfully read it.
            // This is deemed by the Software Team as the safest thing to do...
            (void)HAL::ReadPin( _rollOverPin, _isRolloverDetected, true );
        }
        else
        {
            // Can't detect Rollover if no Interface fitted.
            _isRolloverDetected = false;
        }

        if ( (_engineDisengagePin != (HWMap::InputPin)HWMap::ChannelNone) &&
             PropulsionControlParameters::EngineDisengageInputIsFitted() )
        {
            // NOTE that if the call to ReadPin() fails (for whatever reason), then '_isEngineDisengageDetected' will
            // stay at whatever value we read last - or the initial value if we have never successfully read it.
            // This is deemed by the Software Team as the safest thing to do...
            (void)HAL::ReadPin( _engineDisengagePin, _isEngineDisengageDetected, true );
        }
        else
        {
            // Can't detect Engine Disengage if no Interface fitted
            _isEngineDisengageDetected = false;
        }

        if ( PropulsionControlParameters::PropulsionType() == HamJet::Types::HJTypes::VesselPropulsionType::ExternalHybrid )
        {
            if ( PropulsionControlParameters::ForceEngineDisengageOnEntryToBackupOrLocal() ||
                 PropulsionControlParameters::ForceEngineDisengageOnExitFromBackupOrLocal() )
            {
                // System entered/exited Backup or Local.
                if ( _forceEngineDisengageDelayTimer.IsExpired() )
                {
                    _forceEngineDisengageDelayTimer.Stop();
                    _forcedEngineDisengageDurationTimer.StartIfNotAlreadyRunning( _EntryToOrExitFromBackupOrLocalEmergencyDisengageDuration );
                }

                if ( _forcedEngineDisengageDurationTimer.IsExpired() )
                {
                    _forcedEngineDisengageDurationTimer.Stop();
                    _isForcedEngineDisengageDetected = false;
                }

                if ( _forcedEngineDisengageDurationTimer.IsRunning() )
                {
                    _isForcedEngineDisengageDetected = true;
                }
            }
            else
            {
                // Always set false. Feature is not enabled.
                _isForcedEngineDisengageDetected = false;
            }
        }

        const auto priorEmergencyDisengageLevel = _emergencyDisengageLevel;
        _emergencyDisengageLevel = DetermineEmergencyDisengageLevel( priorIsRolloverDetected, priorIsEngineDisengageDetected, priorIsForcedEngineDisengageDetected,
                                                                     _isRolloverDetected, _isEngineDisengageDetected, _isForcedEngineDisengageDetected );

        const bool changed = ( priorEmergencyDisengageLevel != _emergencyDisengageLevel );
        if ( changed && ( priorEmergencyDisengageLevel == EmergencyDisengageLevel::Inactive ) )
        {
            // Changed from Inactive to One-shot or Continuous. Signal disengageIsInProgress!
            _disengageIsInProgressTimer.StartIfNotAlreadyRunning( EmergencyInProgressDuration );
        }

        bool disengageIsInProgress = _disengageIsInProgressTimer.IsActive();
        if ( ( _emergencyDisengageLevel == EmergencyDisengageLevel::Continuous ) || disengageIsInProgress )
        {
            // Only signal changed when disengageIsInProgress - which is set by the rising edge of the event.
            // Changing from One-Shot to Continuous does not count as a change here.
            EmergencyDisengageActive( disengageIsInProgress );
        }
        else
        {
            // Inactive and not disengageIsInProgress
            // Signal changed when:
            // Has just changed to inactive, or
            // Has just done signaling disengageIsInProgress, which means the timer is Running but Out Of Time.
            // Setting changed will allow other nodes to act quickly.
            EmergencyDisengageInactive( changed || _disengageIsInProgressTimer.IsExpired() );

            _disengageIsInProgressTimer.Stop();
        }
    }
    else
    {
        // Hasn't been initialised or no NodeRecord... can't really do much yet
    }
}

bool EmergencyDisengageMonitor::IsEmergencyDisengageActive()
{
    return ( !InterlockOverrideMonitor::IsInterlockOverrideActive() &&
             ( _isRolloverDetected || _isEngineDisengageDetected || _isForcedEngineDisengageDetected ) );
}

bool EmergencyDisengageMonitor::EmergencyDisengageIsInProgress()
{
    return _disengageIsInProgressTimer.IsActive();
}

void EmergencyDisengageMonitor::HandlePropulsionLineModeSTMChanged( PropulsionLineModeSTM::State previous,
                                                                    PropulsionLineModeSTM::State current )
{
    // The features 'ForceEngineDisengageOnEntry/ExitToBackupOrLocal' are only for External Hybrid".
    if ( PropulsionControlParameters::PropulsionType() != HamJet::Types::HJTypes::VesselPropulsionType::ExternalHybrid )
    {
        // nothing to do.
        return;
    }

    if ( !PropulsionControlParameters::ForceEngineDisengageOnEntryToBackupOrLocal() )
    {
        // This parameter ForceEngineDisengageOnExitFromBackupOrLocal is only enabled when the parameter ForceEngineDisengageOnEntryToBackupOrLocal
        // is set to True, thus only the ForceEngineDisengageOnEntryToBackupOrLocal is checked
        return;
    }

    if ( previous != current )
    {
        // It has been checked that parameter ForceEngineDisengageOnEntryToBackupOrLocal is enabled, set startEngineDisengageProcedure = true when current state is
        //  either Backup or Local
        bool startEngineDisengageProcedure = ( current == PropulsionLineModeSTM::State::Backup ) ||
                                             ( current == PropulsionLineModeSTM::State::Local );

        // When parameter ForceEngineDisengageOnExitFromBackupOrLocal is enabled, the engine also disengage when it exits from Backup or Local.
        // In AVX3Interact, the ForceEngineDisengageOnExitFromBackupOrLocal is only available when ForceEngineDisengageOnEntryToBackupOrLocal is set to true.
        startEngineDisengageProcedure = startEngineDisengageProcedure || ( PropulsionControlParameters::ForceEngineDisengageOnExitFromBackupOrLocal() &&
                                                                           ( ( previous == PropulsionLineModeSTM::State::Backup ) ||
                                                                             ( previous == PropulsionLineModeSTM::State::Local ) ) );

        // Two notifications are enabled. "Jet Emergency Disengage" warning and "Backup Control Activated"/"Local Control Activated" alarm
        //  The Warning disappears after a certain period time and the Alarm stays until acknowledged. It is desired that the warning
        //  message will always be visible when the user entered to or exited from Backup or Local.
        if ( startEngineDisengageProcedure )
        {
            // Start the delay timer to guarantee that the disengage warning notification comes after the Backup/Local alarm.
            _forceEngineDisengageDelayTimer.StartIfNotAlreadyRunning( _EnterEmergencyDisengageOnEntryOrExitToBackupOrLocalDelay );
        }
    }
}

EmergencyDisengageMonitor::EmergencyDisengageLevel EmergencyDisengageMonitor::DetermineEmergencyDisengageLevel( bool priorIsRolloverDetected, bool priorIsEngineDisengageDetected, bool priorIsForcedEngineDisengageDetected,
                                                                                                                bool currentIsRolloverDetected, bool currentIsEngineDisengageDetected, bool currentIsForcedEngineDisengageDetected )
{
    if ( InterlockOverrideMonitor::IsInterlockOverrideActive() )
    {
        // Overridden means never active [SID-4-15010]
        // which also means never disengageIsInProgress
        if ( _disengageIsInProgressTimer.IsActive() )
        {
            _disengageIsInProgressTimer.Stop();
        }
        return EmergencyDisengageLevel::Inactive;
    }

    EmergencyDisengageLevel highestLevel = EmergencyDisengageLevel::Inactive;
    auto updateLevelLambda = [&highestLevel] ( EmergencyDisengageLevel newLevel ) -> void
    {
        if ( newLevel > highestLevel )
        {
            highestLevel = newLevel;
        }
    };

    if ( PropulsionControlParameters::RolloverStateInputSignalType() == TriggeringType::LevelTriggered )
    {
        if ( currentIsRolloverDetected )
        {
            updateLevelLambda( EmergencyDisengageLevel::Continuous );
        }
    }
    else if ( PropulsionControlParameters::RolloverStateInputSignalType() == TriggeringType::EdgeTriggered )
    {
        if ( currentIsRolloverDetected && ( priorIsRolloverDetected != currentIsRolloverDetected ) )
        {
            updateLevelLambda( EmergencyDisengageLevel::OneShot );
        }
    }
    else
    {
        // Can't detect. Possibly not fitted.
    }

    // Skip if we have reached the highest level
    if ( highestLevel != EmergencyDisengageLevel::Continuous )
    {
        if ( PropulsionControlParameters::EngineDisengageInputSignalType() == TriggeringType::LevelTriggered )
        {
            if ( currentIsEngineDisengageDetected )
            {
                updateLevelLambda( EmergencyDisengageLevel::Continuous );
            }
        }
        else if ( PropulsionControlParameters::EngineDisengageInputSignalType() == TriggeringType::EdgeTriggered )
        {
            if ( currentIsEngineDisengageDetected && ( priorIsEngineDisengageDetected != currentIsEngineDisengageDetected ) )
            {
                updateLevelLambda( EmergencyDisengageLevel::OneShot );
            }
        }
        else
        {
            // Can't detect. Possibly not fitted.
        }
    }

    // Skip if we have reached the highest level
    if ( highestLevel != EmergencyDisengageLevel::Continuous )
    {
        if ( currentIsForcedEngineDisengageDetected && ( priorIsForcedEngineDisengageDetected != currentIsForcedEngineDisengageDetected ) )
        {
            updateLevelLambda( EmergencyDisengageLevel::OneShot );
        }
    }

    return highestLevel;
}
