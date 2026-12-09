/// Backup Demand Controller
///
/// Static class to handle BackupButtonInput from the BIU,
/// PropulsionFeedback from the PCUPropulsionLine
/// and generate BackupPropulsionDemand messages
///
/// Periodically sends BackupPropulsionDemand messages.
///

// Includes
#include "HJTypes/Utilities.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HJDataUtilities/Enum.h"

#include "BackupAvailabilityManager.h"
#include "PCUBackupControl.h"
#include "PCUBackupControlParameters.h"
#include "BackupIndicationController.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "Context.h"
#include "BackupModelManager.h"

#include "BackupDemandController.h"

using namespace HamJet::Comms;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities;

namespace AVX3
{
    Network::NetworkPortReference BackupDemandController::_systemNetwork0Reference( Network::NoNetwork );
    Network::NetworkPortReference BackupDemandController::_systemNetwork1Reference( Network::NoNetwork );

    GearboxDemandSTM BackupDemandController::_gearboxDemandSTM{};
    ControlPanel BackupDemandController::_controlPanel( &_gearboxDemandSTM );

    BackupDemandController::BackupButtonReceiver BackupDemandController::_gearboxButton;
    BackupDemandController::BackupButtonReceiver BackupDemandController::_rpmIncButton;
    BackupDemandController::BackupButtonReceiver BackupDemandController::_rpmDecButton;
    BackupDemandController::BackupButtonReceiver BackupDemandController::_steeringIncButton;
    BackupDemandController::BackupButtonReceiver BackupDemandController::_steeringDecButton;
    BackupDemandController::BackupButtonReceiver BackupDemandController::_reverseIncButton;
    BackupDemandController::BackupButtonReceiver BackupDemandController::_reverseDecButton;

    AVX3Types::PropulsionLineMode BackupDemandController::_propulsionLineMode = AVX3Types::PropulsionLineMode::Initial;

    bool BackupDemandController::_backupDemandPending = false;

    RateLimitedSender BackupDemandController::_backupDemandSender;

    RateLimitedSender BackupDemandController::_sharedGearboxButtonInputSender[BackupIndex::MaximumBackupControlSetCount];
    ButtonState BackupDemandController::_lastSharedGearboxButtonState[BackupIndex::MaximumBackupControlSetCount];
    ButtonState BackupDemandController::_rpmIncrementButtonState[BackupIndex::MaximumBackupControlSetCount];
    ButtonState BackupDemandController::_rpmDecrementButtonState[BackupIndex::MaximumBackupControlSetCount];

    ButtonState BackupDemandController::_fixedButtonState[RemoteFixedButtonInputCount] =
    {
        ButtonState::IsNotFitted, ButtonState::IsNotFitted, ButtonState::IsNotFitted,
        ButtonState::IsNotFitted
    };

    ButtonState BackupDemandController::_boundButtonState[RemoteBoundButtonInputCount] =
    {
        ButtonState::IsNotFitted, ButtonState::IsNotFitted, ButtonState::IsNotFitted,
        ButtonState::IsNotFitted, ButtonState::IsNotFitted,
    };

    AVX3Types::BoundButtonFunction BackupDemandController::_boundButtonFunction[RemoteBoundButtonInputCount] =
    {
        AVX3Types::BoundButtonFunction::NoFunction, AVX3Types::BoundButtonFunction::NoFunction, AVX3Types::BoundButtonFunction::NoFunction,
        AVX3Types::BoundButtonFunction::NoFunction, AVX3Types::BoundButtonFunction::NoFunction,
    };

    void BackupDemandController::HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference )
    {
        _systemNetwork0Reference = networkReference;
    }

    void BackupDemandController::HandleSystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference )
    {
        _systemNetwork1Reference = networkReference;
    }

    void BackupDemandController::HandleSystemModelUpdated()
    {
        // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
        _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults) );

        // Set everything back to initial conditions
        static_assert( ( BackupIndex::MaximumBackupControlSetCount == NUM_ELEMS( _lastSharedGearboxButtonState ) ) &&
                       ( BackupIndex::MaximumBackupControlSetCount == NUM_ELEMS( _rpmIncrementButtonState ) ) &&
                       ( BackupIndex::MaximumBackupControlSetCount == NUM_ELEMS( _rpmDecrementButtonState ) ),
                       "Bad assumption on array sizing." );
        for ( uint_fast8_t i = 0; i < BackupIndex::MaximumBackupControlSetCount; i++ )
        {
            _lastSharedGearboxButtonState[i] = ButtonState::IsUnknown;
            _rpmIncrementButtonState[i] = ButtonState::IsUnknown;
            _rpmDecrementButtonState[i] = ButtonState::IsUnknown;
        }
        _gearboxButton.Unlatch();
        _rpmIncButton.Unlatch();
        _rpmDecButton.Unlatch();
        _steeringIncButton.Unlatch();
        _steeringDecButton.Unlatch();
        _reverseIncButton.Unlatch();
        _reverseDecButton.Unlatch();
        _propulsionLineMode = AVX3Types::PropulsionLineMode::Initial;
        // PENDING: Force Gearbox demand state machine to a state?
        // For now check if a Gearbox is fitted for our Propulsion-Line
        bool shaftEngagementControlIsFitted = false;
        bool backflushIsAvailable = false;
        SystemModels::AVX3::SystemModel& systemModel = BackupModelManager::Instance().SystemModel();
        if ( systemModel.PropulsionLines().Count() == 1 )
        {
            SystemModels::AVX3::PropulsionLine& propulsionLine = systemModel.PropulsionLines().Item( 0 );
            shaftEngagementControlIsFitted = propulsionLine.ShaftEngagementControlIsFitted();
            backflushIsAvailable = propulsionLine.BackflushControlIsAvailableNow( PCUBackupControlParameters::PropulsionType() );
        }
        // PENDING: even if we set the GearboxIsFitted to false, if we receive a non-NotFitted gearbox state
        // feedback message, it we effectively set the GearboxIsFitted to true, so determining if it is fitted here
        // is a little redundant
        _controlPanel.SetShaftEngagementControlIsFitted( shaftEngagementControlIsFitted );
        _controlPanel.SetBackflushIsAvailable( backflushIsAvailable );
    }

    void BackupDemandController::HandleNewParametersLoaded()
    {
        _controlPanel.SetGearChangeWaitTime( PCUBackupControlParameters::GearChangeWaitTime() );
    }

    void BackupDemandController::HandleBackupIncDecInputsUpdated( SystemModels::AVX3::BackupControlSet &backupControlSet,
                                                                  const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only send the message if we are Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            // Do nothing
            return;
        }

        // Determine the events from the backup Control Set's sources
        // We need to use these LatchingButtonReceivers as we don't want the button ups from other BIUs to affect the button down
        // from the BIU currently being pressed
        // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
        const auto unitID = backupControlSet.BoundUnit()->DesignReference();

        ButtonState rpmIncrementButtonState = backupControlSet.RPMIncrement().Value( ButtonState::IsUnknown );
        ButtonEvent rpmPlusEvent = _rpmIncButton.Update( rpmIncrementButtonState, unitID );
        ButtonState rpmDecrementButtonState = backupControlSet.RPMDecrement().Value( ButtonState::IsUnknown );
        ButtonEvent rpmMinusEvent = _rpmDecButton.Update( rpmDecrementButtonState, unitID );
        // Only generate Events if we have a Steering Nozzle (either 'Normal' or 'Steering Boost' Role)
        ButtonEvent steeringPlusEvent = HJTypes::Utilities::RoleHasSteering( Context::JetRole() )
                                                    ? _steeringIncButton.Update( backupControlSet.SteeringIncrement().Value( ButtonState::IsUnknown ), unitID )
                                                    : ButtonEvent::None;
        ButtonEvent steeringMinusEvent = HJTypes::Utilities::RoleHasSteering( Context::JetRole() )
                                                    ? _steeringDecButton.Update( backupControlSet.SteeringDecrement().Value( ButtonState::IsUnknown ), unitID )
                                                    : ButtonEvent::None;
        // Only generate Events if we have a Reverse Duct ('Normal' Jets only)
        ButtonEvent reversePlusEvent = HJTypes::Utilities::RoleHasReverse( Context::JetRole() )
                                                    ? _reverseIncButton.Update( backupControlSet.ReverseIncrement().Value( ButtonState::IsUnknown ), unitID )
                                                    : ButtonEvent::None;
        ButtonEvent reverseMinusEvent = HJTypes::Utilities::RoleHasReverse( Context::JetRole() )
                                                    ? _reverseDecButton.Update( backupControlSet.ReverseDecrement().Value( ButtonState::IsUnknown ), unitID )
                                                    : ButtonEvent::None;

        HJTypes::AreaIndex areaIndex = backupControlSet.ParentControlStation()->ParentArea()->Index();
        HJTypes::ControlStationIndex controlStationIndex = backupControlSet.ParentControlStation()->Index();
        uint32_t index = BackupIndex::FindIndex( areaIndex, controlStationIndex );

        // Only let the buttons change the demand if they are available
        if ( !backupControlSet.InputAvailable() )
        {
            // Make sure unavailable inputs are discounted from the overall RPM button state
            _rpmIncrementButtonState[index] = ButtonState::IsUnknown;
            _rpmDecrementButtonState[index] = ButtonState::IsUnknown;
        }
        else
        {
            // Consider all available inputs for the overall RPM button state.
            _rpmIncrementButtonState[index] = rpmIncrementButtonState;
            _rpmDecrementButtonState[index] = rpmDecrementButtonState;

            bool throttleChanged = _controlPanel.HandleRPMButtonEvent( rpmPlusEvent, GetOverallRPMButtonState( _rpmIncrementButtonState ),
                                                                        rpmMinusEvent, GetOverallRPMButtonState( _rpmDecrementButtonState ) );
            bool steeringChanged = _controlPanel.HandleSteeringButtonEvent( steeringPlusEvent, steeringMinusEvent );
            bool reverseChanged = _controlPanel.HandleReverseButtonEvent( reversePlusEvent, reverseMinusEvent );
            if ( throttleChanged || steeringChanged || reverseChanged )
            {
                _backupDemandPending = true;
            }
        }
    }

    void BackupDemandController::HandleBackupGearboxInputUpdated( SystemModels::AVX3::BackupControlSet &backupControlSet,
                                                                  const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        const auto buttonState = backupControlSet.GearboxInput().Value( ButtonState::IsUnknown );
        const auto buttonID =  backupControlSet.BoundUnit()->DesignReference();
        // Determine the event from the backup Control Set's sources
        ButtonEvent gearboxEvent = _gearboxButton.Update( buttonState, buttonID );
        bool isButtonInactive = !(_gearboxButton.IsLatched());

        // Update gearbox input availability. Handle button event if input available.
        {
            SystemModels::AVX3::PropulsionLine& propulsionLine = BackupModelManager::Instance().SystemModel().PropulsionLines().Item( 0 );
            bool backupGearboxInputAvailable = ( backupControlSet.InputAvailable() &&
                                                 ( ( propulsionLine.Gearbox() != nullptr ) &&
                                                   ( propulsionLine.BackupGearboxControlAvailable().Value( false ) ) ) );
            _controlPanel.SetGearboxButtonIsAvailable( backupGearboxInputAvailable );

            if ( backupGearboxInputAvailable )
            {
                _controlPanel.HandleGearboxButtonEvent( gearboxEvent, isButtonInactive );
            }
        }

        if ( backupControlSet.GearboxButtonIsShared() )
        {
            SendSharedGearboxButtonInput( backupControlSet,
                                          BackupIndex::FindIndex( backupControlSet.ParentControlStation()->ParentArea()->Index(),
                                                                  backupControlSet.ParentControlStation()->Index() ) );
        }
    }

    void BackupDemandController::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                  const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        AVX3Types::PropulsionLineMode lastMode = _propulsionLineMode;
        _propulsionLineMode = propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown );

        if ( lastMode != _propulsionLineMode )
        {
            BackupIndicationController::SendGearboxIndication( true );

            bool backflushIsAvailable = false;
            const auto& systemModel = BackupModelManager::Instance().SystemModel();
            if ( systemModel.PropulsionLines().Count() == 1 )
            {
                backflushIsAvailable = systemModel.PropulsionLines().Item( 0 ).BackflushControlIsAvailableNow( PCUBackupControlParameters::PropulsionType() );
            }

            _controlPanel.SetBackflushIsAvailable( backflushIsAvailable );
        }

        // Also update this on every update to 'Mode'
        _controlPanel.HandleShaftEngagementOutput( propulsionLine.PropulsionOutputController()->ShaftEngagementOutput().Value( HJTypes::GearboxState::Unknown ),
                                                   propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown ),
                                                   AVX3Types::PropulsionLineMode::Backup );
    }

    void BackupDemandController::HandleControlShaftEngagementFeedbackUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        const auto shaftEngagementFeedback = propulsionLine.ControlShaftEngagementFeedback().Value( GearboxState::Unknown );
        const bool forcedNeutral = propulsionLine.ControlForcedNeutral().Value( false );

        AVX3Types::PropulsionLineMode propulsionLineMode = propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown );

        // If the Mode is Unknown, assume we're in control so that we don't accidentally force our Gearbox STM
        bool propulsionLineIsUnderBackupControl = ( ( propulsionLineMode == AVX3Types::PropulsionLineMode::Backup ) ||
                                                    ( propulsionLineMode == AVX3Types::PropulsionLineMode::Unknown ) );

        _controlPanel.HandleShaftEngagementFeedback( shaftEngagementFeedback, forcedNeutral, propulsionLineIsUnderBackupControl );
    }

    void BackupDemandController::HandlePowertrainOutputUpdated( const SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                                const SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only THIS Propulsion-Line is bound so this MUST be for us...

        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        _controlPanel.HandleShaftEngagementOutput( propulsionOutputController.ShaftEngagementOutput().Value( HJTypes::GearboxState::Unknown ),
                                                   propulsionOutputController.Parent()->Mode().Value( AVX3Types::PropulsionLineMode::Unknown ),
                                                   AVX3Types::PropulsionLineMode::Backup );
    }

    void BackupDemandController::HandleGearboxDemandStateSignal( HJTypes::PropulsionLineLocation location,
                                                                 AVX3::GearboxDemandSTM::Signal signal )
    {
        // We shouldn't have done anything that triggers a demand other than Neutral if we're not Operational
        _DEBUG_ASSERT_( ( OperatingConditionManager::IsOperational() ) || ( signal == GearboxDemandSTM::Signal::StartDemandingNeutral ) );

        // The state of the Gearbox Demand machine just changed
        _backupDemandPending = true;
    }

    void BackupDemandController::HandleBackupAvailabilitySTMStateChanged( uint8_t index,
                                                                          BackupAvailabilitySTM::State previous, BackupAvailabilitySTM::State current )
    {
        ( void )previous;
        ( void )current;
        ( void )index;
        if ( OperatingConditionManager::IsOperational() )
        {
            // Update on BackupAvailabilitySTM state changed
            _backupDemandPending = true;
        }
    }

    void BackupDemandController::Tick()
    {
        _controlPanel.Tick();

        for ( uint_fast8_t i = 0; i < BackupIndex::BackupControlSetCount(); i++ )
        {
            SystemModels::AVX3::BackupControlSet* pbackupControlSet = BackupIndex::GetBackupControlSet( i );
            if ( pbackupControlSet != nullptr && pbackupControlSet->GearboxButtonIsShared() )
            {
                SendSharedGearboxButtonInput( *pbackupControlSet, i );
            }
        }

        SendBackupDemand();
    }

    GearboxState BackupDemandController::GearboxDemand()
    {
        return _controlPanel.GearboxDemand();
    }

    void BackupDemandController::SendBackupDemand()
    {
        // Don't send anything if not Operational and an Active leader
        if ( !OperatingConditionManager::IsOperational() || ( LeadershipManager::IsLeading( AVX3Types::Group::Backup ) == false ) )
        {
            return;
        }

        bool changed = _backupDemandPending;
        Network::NetworkPortReference targetNetworks = ( _systemNetwork0Reference | _systemNetwork1Reference );
        bool inBackup = BackupIndicationController::PropulsionLineMode() == AVX3Types::PropulsionLineMode::Backup;

        if ( PCUBackupControl::NodeRecordExists() )
        {
            BackupPropulsionDemand backupPropulsionDemandMessage( PCUBackupControl::Context().Local.Location,
                                                                  BackupAvailabilityManager::RequestingBackup(),
                                                                  // No ramps
                                                                  false, false, false,
                                                                  _controlPanel.SteeringDemand(),
                                                                  _controlPanel.ReverseDemand(),
                                                                  _controlPanel.ThrottleDemand(),
                                                                  _controlPanel.GearboxDemand(),
                                                                  _controlPanel.ThrottleIncrement(),
                                                                  _controlPanel.ThrottleDecrement(),
                                                                  PercentageBipolarShortish::NotFitted,
                                                                  PercentageBipolarShortish::NotFitted,
                                                                  PercentageShortish::NotFitted );

            // Send immediately if the Control Panel wants to,
            // and at the 'changed' rate if there was a change or if we are in backup
            bool immediately = _controlPanel.DemandsShouldBeSentImmediately();
            bool fastRate = ( inBackup || _backupDemandPending );

            if ( _backupDemandSender.SendAsRequired( &backupPropulsionDemandMessage, immediately, fastRate, targetNetworks ) )
            {
                // PENDING: Count success
                _controlPanel.RegisterDemandsSent();
                _backupDemandPending = false;
            }
            else
            {
                // PENDING: Count failure
            }
        }
        if ( inBackup )
        {
            // Send the Indication of our demand to the BIU
            BackupIndicationController::SendGearboxIndication( changed );
        }
    }

    void BackupDemandController::SendSharedGearboxButtonInput( SystemModels::AVX3::BackupControlSet& backupControlSet, uint_fast8_t index )
    {
        _DEBUG_ASSERT_( index < NUM_ELEMS( _lastSharedGearboxButtonState ) );

        // Don't send anything if not Operational and an Active leader
        // OR the index is out-of-range
        if ( !OperatingConditionManager::IsOperational() ||
             ( LeadershipManager::IsLeading( AVX3Types::Group::Backup ) == false ) ||
             ( index >= NUM_ELEMS( _lastSharedGearboxButtonState ) ) )
        {
            return;
        }

        // NEVER pressed if we are not in Remote - but still needs to be sent
        // to avoid Redundancy Lost / Source Lost errors
        ButtonState sharedGearboxButtonState = ( _propulsionLineMode != AVX3Types::PropulsionLineMode::Remote ) ?
                                               ButtonState::IsUp :
                                               backupControlSet.GearboxInput().Value( ButtonState::IsUnknown );

        HJTypes::AreaIndex areaIndex = backupControlSet.ParentControlStation()->ParentArea()->Index();
        HJTypes::ControlStationIndex controlStationIndex = backupControlSet.ParentControlStation()->Index();

        bool changed = _lastSharedGearboxButtonState[index] != sharedGearboxButtonState;
        _lastSharedGearboxButtonState[index] = sharedGearboxButtonState;

        // Set just the field we need, leave the rest as they were initialised
        _fixedButtonState[Enum::Value( AVX3Types::PCUBackupButtonIndex::SharedGearbox )] = sharedGearboxButtonState;

        RemoteButtonInput toSend( areaIndex, controlStationIndex, _fixedButtonState, RemoteFixedButtonInputCount,
                                  _boundButtonState, RemoteBoundButtonInputCount, _boundButtonFunction, RemoteBoundButtonInputCount );

        Network::NetworkPortReference targetNetworks = ( _systemNetwork0Reference | _systemNetwork1Reference );

        if ( _sharedGearboxButtonInputSender[index].Send( &toSend, changed, targetNetworks ) )
        {
            // PENDING: Count success
        }
        else
        {
            // PENDING: Count failure
        }
    }

    ButtonState BackupDemandController::GetOverallRPMButtonState( ButtonState( &buttonState )[BackupIndex::MaximumBackupControlSetCount] )
    {
        ButtonState overallState = ButtonState::IsUnknown;
        for ( uint32_t i = 0; i < BackupIndex::MaximumBackupControlSetCount; i++ )
        {
            // Use a priority list when determining the overall state.
            // We want any button held to report IsHeld,
            // unless no buttons are Held,
            // in which case we want any button pressed to report IsPressed,
            // and so on down the list.
            bool isBetterOverallState = false;
            switch ( buttonState[i] )
            {
            case ButtonState::IsHeld:
                // IsHeld is the most important state
                return buttonState[i];
            case ButtonState::IsPressed:
                isBetterOverallState = ( overallState != ButtonState::IsHeld );
                break;
            case ButtonState::IsStuck:
                isBetterOverallState = ( ( overallState != ButtonState::IsHeld ) &&
                                         ( overallState != ButtonState::IsPressed ) );
                break;
            case ButtonState::IsUp:
                isBetterOverallState = ( ( overallState != ButtonState::IsHeld ) &&
                                         ( overallState != ButtonState::IsPressed ) &&
                                         ( overallState != ButtonState::IsStuck ) );
                break;
            case ButtonState::IsUnknown:
                isBetterOverallState = ( ( overallState != ButtonState::IsHeld ) &&
                                         ( overallState != ButtonState::IsPressed ) &&
                                         ( overallState != ButtonState::IsStuck ) &&
                                         ( overallState != ButtonState::IsUp ) );
                break;
            case ButtonState::IsNotFitted:
            default:
                // Leave NotFitted buttons out of contention.
                break;
            }

            if ( isBetterOverallState )
            {
                overallState = buttonState[i];
            }
        }
        return overallState;
    }

}
