/// Remote Backup Controller
///
/// Static class to control Remote Backup
///

// Includes
#include "RemoteBackupController.h"

#include "OperatingConditionManager.h"
#include "SystemModelManager.h"
#include "LeadershipManager.h"
#include "VesselControlAdjustments.h"
#include "VesselControlParameters.h"
#include "ControlSetProcessorData.h"
#include "Transfer.h"
#include "Synchronisation.h"
#include "Utilities.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Utilities.h"
#include "HamRTime/Math/Average.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Diagnostics/Debug.h"

using HamJet::RTE::Diagnostics::Debug;

using namespace AVX3;

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Comms::Network;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;


// Defines & Macros

// Global Data

// Local Data
bool RemoteBackupController::_isEnabled( false );
PropulsionLineSpecific<bool> RemoteBackupController::_isActive( false );

// ONE P-Line forcing Open-Loop will force ALL into Open-Loop
PropulsionLineSpecific<bool> RemoteBackupController::_forceOpenLoopSteering( false );
PropulsionLineSpecific<bool> RemoteBackupController::_forceOpenLoopReverse( false );
PropulsionLineSpecific<bool> RemoteBackupController::_steeringFeedbackIsInRange( true );
PropulsionLineSpecific<bool> RemoteBackupController::_reverseFeedbackIsInRange( true );

LatchingButtonStateReceiver<RemoteBackupController::ButtonID> RemoteBackupController::_buttons[RemoteBackupController::_TotalButtonCount];

// Initialised to step zero
RemoteBackupController::PercentageBipolarSteppable RemoteBackupController::_reverse;
RemoteBackupController::PercentageBipolarSteppable RemoteBackupController::_steering;
RemoteBackupController::PercentageUnipolarSteppable RemoteBackupController::_throttle;

// When we switch from open loop to close loop, we don't want any jet movements until we have
// a valid user input that changes the demand. Before then, we mark the starting point of
// next demand as pending.
PercentageBipolar RemoteBackupController::_pendingReverse( PercentageBipolar::NotFitted );
PercentageBipolar RemoteBackupController::_pendingSteering( PercentageBipolar::NotFitted );
RemoteBackupController::FeedbackTracker RemoteBackupController::_reverseFeedbackTracker( JetAxis::Reverse );
RemoteBackupController::FeedbackTracker RemoteBackupController::_steeringFeedbackTracker( JetAxis::Steering );

ControlPanel RemoteBackupController::_controlPanel;
PropulsionLineSpecific<RateLimitedSender> RemoteBackupController::_backupPropulsionDemandSender;

RateLimitedSender RemoteBackupController::_vesselControlStatusSender;



// Constant Data

// Local Functions

// Class Implementation

void RemoteBackupController::ResetTrackingToDefaults()
{
    // Reset to defaults
    _isActive.SetAll( false );
    // RST demands are always calculated on backup entry, no need to reset.

    _forceOpenLoopSteering.SetAll( false );
    _forceOpenLoopReverse.SetAll( false );
    _steeringFeedbackIsInRange.SetAll( true );
    _reverseFeedbackIsInRange.SetAll( true );
    _steeringFeedbackTracker.LastInRangeFeedback = SignalBipolar::NotFitted;
    _reverseFeedbackTracker.LastInRangeFeedback = SignalBipolar::NotFitted;
    _pendingReverse = PercentageBipolar::NotFitted;
    _pendingSteering = PercentageBipolar::NotFitted;
}

void RemoteBackupController::HandleSystemModelUpdated()
{
    // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
    _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                    ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                    ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

    _DEBUG_ASSERT_INFO_( !IsActiveOnAnyPropulsionLine(), "Not suppose to get here if we are active on any propulsion line!" );

    // We are able to control all propulsion lines
    _controlPanel.SetPropulsionLineCount( SystemModelManager::Instance().SystemModel().PropulsionLines().Count() );

    ResetTrackingToDefaults();
}

void RemoteBackupController::HandleNewParametersLoaded()
{
    _isEnabled = DEPRECATEDVesselControlParameters::SDUBackupIsFitted();
}

bool RemoteBackupController::IsSynchronised()
{
    bool isSynchronised = true;
    if ( SystemModelManager::Exists() )
    {
        SystemModelManager& modelManager = SystemModelManager::Instance();
        if ( RemoteController* ppeer = modelManager.PeerRemoteController();
             ppeer != nullptr )
        {
            if ( auto peerRemoteDemandController = ppeer->RemoteDemandController();
                 peerRemoteDemandController != nullptr )
            {
                for ( const auto& iterator : modelManager.SystemModel().PropulsionLines() )
                {
                    auto location = iterator.Item().BoundLocation();
                    isSynchronised &= (
                        // Is Active
                        Synchronisation::ValueIsAligned(
                            _isActive[location],
                            peerRemoteDemandController->RemoteBackupControllerIsActive( location ).Latched() )
                        );
                }

                // Check this only when we are active.
                if ( IsActiveOnAnyPropulsionLine() )
                {
                    isSynchronised &= (
                        // Steering Open Loop
                        Synchronisation::ValueIsAligned(
                            RemoteBackupSteeringInOpenLoop(),
                            peerRemoteDemandController->RemoteBackupSteeringInOpenLoop().Latched() ) &&
                        // Reverse Open Loop
                        Synchronisation::ValueIsAligned(
                            RemoteBackupReverseInOpenLoop(),
                            peerRemoteDemandController->RemoteBackupReverseInOpenLoop().Latched() )
                        );
                }
            }

            // Demands are checked in RemoteDemandController.
            // No need to check again here.
        }
        else
        {
            // We can't compare for Synchronisation
            // PENDING: What to do?
            // Currently returns 'true' as there is nothing to synchronise against, so we
            // should proceed as if all is well.
        }
    }
    return isSynchronised;
}

void RemoteBackupController::SendVesselControlStatus( bool changed /*=false*/ )
{
    if ( !LeadershipManager::IsLeading( Group::Vessel ) )
    {
        return;
    }

    if ( IsActiveOnAnyPropulsionLine() )
    {
        VesselControlStatus msg( RemoteBackupSteeringInOpenLoop(), RemoteBackupReverseInOpenLoop() );
        if ( _vesselControlStatusSender.Send( &msg, changed ) )
        {
            // Update ourselves in the System Model and Node Tracker (we only do local updates if we actually sent the message)
            static_assert( NetworkService::LoopbackIsSupported( msg.ParameterGroupNumber, msg.MaxEncodedSize ),
                           "Loopback not supported for BackupPropulsionDemand!" );
            (void) NetworkService::Loopback( msg );
        }
    }
}

void RemoteBackupController::UpdateAndSendBackupDemand( PropulsionLineLocation location, NetworkPortReference networkReference )
{
    if ( !LeadershipManager::IsLeading( Group::Vessel ) )
    {
        return;
    }

    // NOTE: 04/06/2021 This is in sync with ControlSync and RemotePropulsionDemand.
    BackupPropulsionDemand msg( location,
                                false,
                                //PENDING: BT: Merge: The next 3 booleans are SRT rampcontrols fields which was added in Bow Thruster branch.
                                false, false, false,
                                _controlPanel.SteeringDemand(),
                                _controlPanel.ReverseDemand(),
                                _controlPanel.ThrottleDemand(),
                                GearboxState::NotFitted,
                                _controlPanel.ThrottleIncrement(),
                                _controlPanel.ThrottleDecrement(),
                                //PENDING: BT: Merge: Last 3 fields was added in Bow Thruster branch.
                                PercentageBipolarShortish::NotFitted, PercentageBipolarShortish::NotFitted, PercentageShortish::NotFitted );

    if ( _backupPropulsionDemandSender[location].Send( &msg, _isActive[location], networkReference ) )
    {
        // Update ourselves in the System Model and Node Tracker (we only do local updates if we actually sent the message)
        static_assert( NetworkService::LoopbackIsSupported( msg.ParameterGroupNumber, msg.MaxEncodedSize ),
                       "Loopback not supported for BackupPropulsionDemand!" );
        (void) NetworkService::Loopback( msg );
    }

    // Always register demands sent regardless of the result of Send.
    // This makes sure we don't block further demands in the case of network glitch/fault/failure.
    _controlPanel.RegisterDemandsSent();

}

bool RemoteBackupController::UpdateDemandMessageFromRemoteBackup( RemotePropulsionDemand& message, const PropulsionLine& propulsionLine )
{
    // Assume that the caller has already checked IsActive() for this location

    // NOTE: Boost Jet support has been added - even tho' I know it's out of scope for Phase 1 and the RemoteBackupController is all
    // going to change for Bow Thrusters (with the switch to Vectored 3-Axis control).
    // I figured it's better that this was in now so that when Bow Thruster code gets merged the design intention is already here
    // and can be preserved through the merge.

    // Report NotFitted if in open loop OR any kind of Boost Jet
    message.Reverse = RemoteBackupReverseInOpenLoop() || HJTypes::Utilities::IsBoostRole ( propulsionLine.Role() )
                            ? PercentageBipolar::NotFitted
                            // Adjustments still stand in Remote Backup. NotFitted value is preserved and sent.
                            : Utilities::AdjustBipolarDemand( _reverse.Value(),
                                                              VesselControlAdjustments::ZeroSpeedAdjustment() );
    // Report NotFitted if in open loop OR a non-steerable Boost Jet
    message.Steering = RemoteBackupSteeringInOpenLoop() || ( propulsionLine.Role() == HJTypes::JetRole::Boost )
                            ? PercentageBipolar::NotFitted
                            // Adjustments still stand in Remote Backup. NotFitted value is preserved and sent.
                            : Utilities::AdjustBipolarDemand( _steering.Value(),
                                                              VesselControlAdjustments::DeadAheadAdjustment() );

    // Systems / Adam : For all control set type in control, use the idle adjust like a standard control set.
    message.MinimumThrottle = Convert::TypeTo<PercentageLowShorter>( ControlSetProcessorData::DetermineIdleThrottle() );

    // NotFitted value is preserve and sent.
    message.Throttle = Convert::ScaleToReducedRange( static_cast<PercentageUnipolar>( _throttle.Value() ),
                                                     Convert::TypeTo<PercentageUnipolar>( message.MinimumThrottle ),
                                                     Convert::ConstantTo<PercentageUnipolar>( 100 ) );
    // ALWAYS succeeds - wot could possiblie go wrung?
    return true;
}

void RemoteBackupController::HandleRemoteBackupInputsUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags )
{
    if ( !_isEnabled )
    {
        return;
    }

    if ( !LeadershipManager::IsLeading( Group::Vessel ) )
    {
        // Nothing to do if not leading.
        return;
    }

    auto* pcontrolSetInControl = Transfer::ControlSetInControl();
    if ( ( pcontrolSetInControl == nullptr ) ||
         ( pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->AreaIndex() != operatorHMI.ParentArea()->Index() ) ||
         ( pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->Index() != operatorHMI.ParentOperatingPosition()->ParentControlStation()->Index() ) ||
         ( pcontrolSetInControl->ParentOperatingPosition()->Index() != operatorHMI.ParentOperatingPosition()->Index() ) )
    {
        // Only listen to the in control operating position's operatorHMI.
        return;
    }

    if ( eventFlags.LatchedSourceExpired )
    {
        // Kick us out of backup and reset the tracking.
        ResetTrackingToDefaults();
    }

    ButtonEvent events[_TotalButtonCount];
    for ( uint_fast8_t i = 0; i < _TotalButtonCount; i++ )
    {
        // Track inputs and create button events!
        Button button = static_cast<Button>( i );
        switch ( button )
        {
            case Button::OnOffPortOuter:
                events[i] = _buttons[i].Update( operatorHMI.OnOffPort().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::OnOffStarboardOuter:
                events[i] = _buttons[i].Update( operatorHMI.OnOffStarboard().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::OnOffAll:
                events[i] = _buttons[i].Update( operatorHMI.OnOffAll().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::ZeroSpeed:
                events[i] = _buttons[i].Update( operatorHMI.ZeroSpeed().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::Idle:
                events[i] = _buttons[i].Update( operatorHMI.Idle().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::ReverseIncrement:
                events[i] = _buttons[i].Update( operatorHMI.ReverseIncrement().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::ReverseDecrement:
                events[i] = _buttons[i].Update( operatorHMI.ReverseDecrement().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::SteeringIncrement:
                events[i] = _buttons[i].Update( operatorHMI.SteeringIncrement().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::SteeringDecrement:
                events[i] = _buttons[i].Update( operatorHMI.SteeringDecrement().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::ThrottleIncrement:
                events[i] = _buttons[i].Update( operatorHMI.RPMIncrement().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            case Button::ThrottleDecrement:
                events[i] = _buttons[i].Update( operatorHMI.RPMDecrement().Value( ButtonState::IsUnknown ), operatorHMI.GlobalIndex() );
                break;
            default:
                _DEBUG_ASSERT_INFO_( false, "Unknown button!" );
                break;
        }
    }

    // Handle on/off events
    {
        bool hasOnOffEvent = false;
        for ( uint_fast8_t i = 0; i <= (uint_fast8_t)Button::OnOffAll; i++ )
        {
            if ( ( events[i] == ButtonEvent::ShortPress ) || ( events[i] == ButtonEvent::LongPress ) )
            {
                hasOnOffEvent = true;
                Debug::WriteLineIf( _Trace, "%s: button %u pressed!", __FUNCTION__, i );
                switch ( static_cast<Button>( i ) )
                {
                    case Button::OnOffPortOuter:
                        _isActive[PropulsionLineLocation::PortOuter] = !_isActive[PropulsionLineLocation::PortOuter];
                        break;
                    case Button::OnOffStarboardOuter:
                        _isActive[PropulsionLineLocation::StarboardOuter] = !_isActive[PropulsionLineLocation::StarboardOuter];
                        break;
                    case Button::OnOffAll:
                        _isActive.SetAll( !IsActiveOnAnyPropulsionLine() );
                        break;
                    default:
                        // Not an On/Off event
                        break;
                }
            }
        }

        if ( hasOnOffEvent )
        {
            if ( IsActiveOnAnyPropulsionLine() )
            {
                // #7970 - Clear pending values to handle a scenario when this was set to some value before entering RemoteBackup.
                _pendingReverse = PercentageBipolar::NotFitted;
                _pendingSteering = PercentageBipolar::NotFitted;

                // Entering backup!
                //
                // Set the entry demands to the average of all propulsion lines that are controlled by us.
                Average<PercentageBipolar, PercentageBipolar::BaseT, SystemConstraints::MaximumPropulsionLines, int32_t> averageReverse;
                Average<PercentageBipolar, PercentageBipolar::BaseT, SystemConstraints::MaximumPropulsionLines, int32_t> averageSteering;
                Average<PercentageUnipolar, PercentageUnipolar::BaseT, SystemConstraints::MaximumPropulsionLines, uint32_t> averageThrottle;


                SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
                auto& propulsionLines = systemModel.PropulsionLines();

                for ( const auto& iterator : propulsionLines )
                {
                    PropulsionLine& propulsionLine = iterator.Item();
                    if ( auto location = propulsionLine.BoundLocation();
                         _isActive[location] )
                    {
                        // Average all valid values. Will use the Indication feedback for S/R (Ticket #8330 - http://hamctl/trac/ticket/8330)
                        averageReverse.Add( Convert::TypeTo<PercentageBipolar>( propulsionLine.IndicationReverseFeedback().Value( PercentageBipolar::Error ) ) );
                        averageSteering.Add( Convert::TypeTo<PercentageBipolar>( propulsionLine.IndicationSteeringFeedback().Value( PercentageBipolar::Error ) ) );
                        averageThrottle.Add( Convert::TypeTo<PercentageUnipolar>( propulsionLine.ControlThrottleFeedback().Value( Signal::Error ) ) );
                    }
                 }

                // Now snap to step for initial values.
                _reverse.Set( averageReverse.Value() );
                _steering.Set( averageSteering.Value() );
                _throttle.Set( DEPRECATEDVesselControlParameters::ForceEngineIdleOnEntryToRemoteBackup() ?
                               ControlSetProcessorData::DetermineIdleThrottle() :
                               averageThrottle.Value() );
            }
            else
            {
                // Exiting backup!
                //
                // Better reset the tracking now
                ResetTrackingToDefaults();
            }
        }
    }

    // Handle control button events
    if ( IsActiveOnAnyPropulsionLine() )
    {
        bool reverseInOpenLoop = RemoteBackupReverseInOpenLoop();
        bool steeringInOpenLoop = RemoteBackupSteeringInOpenLoop();

        for ( uint_fast8_t i = (uint_fast8_t)Button::OnOffAll + 1; i < _TotalButtonCount; i++ )
        {
            // Step demands
            if ( ( events[i] == ButtonEvent::ShortPress ) || ( events[i] == ButtonEvent::LongPress ) )
            {
                Debug::WriteLineIf( _Trace, "%s: button %u pressed!", __FUNCTION__, i );
                switch ( static_cast<Button>( i ) )
                {
                    case Button::ZeroSpeed:
                        _reverse.Reset();
                        _pendingReverse = PercentageBipolar::NotFitted;
                        break;
                    case Button::Idle:
                        _throttle.Reset();
                        break;
                    case Button::ReverseIncrement:
                    case Button::ReverseDecrement:
                        if ( IsInRange( _pendingReverse ) )
                        {
                            if ( !reverseInOpenLoop )
                            {
                                AdjustToPendingDemand( _reverse, _pendingReverse );
                                if ( static_cast< Button >( i ) == Button::ReverseIncrement )
                                {
                                    _reverse.Increment();
                                }
                                else
                                {
                                    _reverse.Decrement();
                                }

                                //This button press has been handled here. Clearing the event so we don't double handle it in the control panel below.
                                events[i] = ButtonEvent::None;
                            }
                        }
                        else
                        {
                            _reverse.Set( PercentageBipolar::NotFitted );
                        }
                        break;
                    case Button::SteeringIncrement:
                    case Button::SteeringDecrement:
                        if ( IsInRange( _pendingSteering ) )
                        {
                            if ( !steeringInOpenLoop )
                            {
                                AdjustToPendingDemand( _steering, _pendingSteering );
                                if ( static_cast< Button >( i ) == Button::SteeringIncrement )
                                {
                                    _steering.Increment();
                                }
                                else
                                {
                                    _steering.Decrement();
                                }

                                //This button press has been handled here. Clearing the event so we don't double handle it in the control panel below.
                                events[i] = ButtonEvent::None;
                            }
                        }
                        else
                        {
                            _steering.Set( PercentageBipolar::NotFitted );
                        }
                        break;
                    case Button::ThrottleIncrement:
                    case Button::ThrottleDecrement:
                        _throttle.Set( PercentageUnipolar::NotFitted );
                        break;
                    default:
                        _DEBUG_ASSERT_INFO_( false, "Unknown button!" );
                        break;
                }
            }
        }

        _controlPanel.HandleReverseButtonEvent( events[(uint32_t) Button::ReverseIncrement],
                                                events[(uint32_t) Button::ReverseDecrement] );

        _controlPanel.HandleSteeringButtonEvent( events[(uint32_t) Button::SteeringIncrement],
                                                 events[(uint32_t) Button::SteeringDecrement] );

        _controlPanel.HandleRPMButtonEvent( events[(uint32_t) Button::ThrottleIncrement],
                                            operatorHMI.RPMIncrement().Value( ButtonState::IsUnknown ),
                                            events[(uint32_t) Button::ThrottleDecrement],
                                            operatorHMI.RPMDecrement().Value( ButtonState::IsUnknown ) );
    }
}

void RemoteBackupController::HandleRemoteBackupControlUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    // Sync with our Leader if not leading
    if ( !LeadershipManager::IsLeading( Group::Vessel ) )
    {
        for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
        {
            auto location = iterator.Item().BoundLocation();
            _isActive[ location ] = remoteDemandController.RemoteBackupControllerIsActive( location ).Value( false );
        }
    }
}

void RemoteBackupController::HandleRemotePropulsionDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    // Sync with our Leader if not leading
    if ( !LeadershipManager::IsLeading( Group::Vessel ) && IsActiveOnAnyPropulsionLine() )
    {
        for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
        {
            // Pick a propulsion line in remote backup control, anyone would be OK.
            if ( auto location = iterator.Item().BoundLocation();
                 _isActive[location] )
            {
                // Snap to zero point if value is not in range
                _reverse.Set( remoteDemandController.RemoteReverseDemand( location ).Value( PercentageBipolar::Error ) );
                _steering.Set( remoteDemandController.RemoteSteeringDemand( location ).Value( PercentageBipolar::Error ) );
                _throttle.Set( remoteDemandController.RemoteThrottleDemand( location ).Value( PercentageUnipolar::Error ) );
                break;
            }
        }
    }
}

void RemoteBackupController::HandlePowertrainOutputUpdated( PropulsionOutputController& propulsionOutputController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    if ( !_isEnabled )
    {
        // Do not track anything if we are not using Remote Backup
        return;
    }

    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();
    for ( const auto& iterator : propulsionLines )
    {
        if ( auto* poutputController = iterator.Item().PropulsionOutputController();
             poutputController != nullptr )
        {
            // NOTE: If something goes wrong with these Sources, then we default to OPEN-Loop
            _forceOpenLoopSteering[iterator.Item().BoundLocation()] = poutputController->ForceOpenLoopSteeringInBackup().Value( true );
            _forceOpenLoopReverse[iterator.Item().BoundLocation()] = poutputController->ForceOpenLoopReverseInBackup().Value( true );
        }
    }

    static ChangeDetector<bool> steeringIsOpenLoop( false );
    static ChangeDetector<bool> reverseIsOpenLoop( false );

    bool steeringChanged = false;
    // If one propulsion line says yes, then all propulsion lines in remote backup should say yes.
    steeringIsOpenLoop.DetectChange( steeringChanged, _forceOpenLoopSteering.Any( [] ( const bool& forceOpenLoop ) { return forceOpenLoop; } ) );
    if ( steeringChanged && !steeringIsOpenLoop )
    {
        // We are going to Closed-Loop Steering!
        // Set the pending demand to provide a starting point before next button press.
        _pendingSteering = _steeringFeedbackTracker.GetTrustedFeedback( propulsionLines );
    }

    bool reverseChanged = false;
    reverseIsOpenLoop.DetectChange( reverseChanged, _forceOpenLoopReverse.Any( [] ( const bool& forceOpenLoop ) { return forceOpenLoop; } ) );
    if ( reverseChanged && !reverseIsOpenLoop )
    {
        // We now have in range reverse feedback!
        // Set the pending demand to provide a starting point before next button press.
        _pendingReverse = _reverseFeedbackTracker.GetTrustedFeedback( propulsionLines );
    }

    if ( steeringChanged || reverseChanged )
    {
        // Something has changed. Update now!
        SendVesselControlStatus( true );
    }
}

void RemoteBackupController::HandleDirectSurfaceControlFeedbackUpdated( const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    if ( !_isEnabled )
    {
        // Do not track anything if we are not using Remote Backup
        return;
    }

    // Update from system model, not just from the one that triggered this handler
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    auto& propulsionLines = systemModel.PropulsionLines();

    for ( const auto& iterator : propulsionLines )
    {
        PropulsionLine& propulsionLine = iterator.Item();
        if ( auto location = propulsionLine.BoundLocation();
             _isActive[location] )
        {
            _steeringFeedbackIsInRange[location] = IsInRange( propulsionLine.ControlSteeringFeedback().Value( PercentageBipolar::Error ) );
            _reverseFeedbackIsInRange[location] = IsInRange( propulsionLine.ControlReverseFeedback().Value( PercentageBipolar::Error ) );
        }
        else
        {
            // Set to default for the ones not in remote backup
            _steeringFeedbackIsInRange[location] = true;
            _reverseFeedbackIsInRange[location] = true;
        }
    }

    // Anything changed?
    static ChangeDetector<bool> steeringFeedbackAreInRange( true );
    static ChangeDetector<bool> reverseFeedbackAreInRange( true );
    bool changed = false;

    steeringFeedbackAreInRange.DetectChange( changed, _steeringFeedbackIsInRange.All( [] ( const bool& isInRange ) { return isInRange; } ) );
    reverseFeedbackAreInRange.DetectChange( changed, _reverseFeedbackIsInRange.All( [] ( const bool& isInRange ) { return isInRange; } ) );

    if ( !steeringFeedbackAreInRange )
    {
        // At least one of the steering feedback is not in range.
        // Track the first in range one that's in remote backup.
        for ( const auto& iterator : propulsionLines )
        {
            auto& propulsionLine = iterator.Item();
            if ( _isActive[propulsionLine.BoundLocation()] &&
                 IsInRange( propulsionLine.ControlSteeringFeedback().Value( PercentageBipolar::Error ) ) )
            {
                // PENDING: This works for <= 2 jet AVXExpress systems ONLY.
                _steeringFeedbackTracker.LastInRangeFeedback = propulsionLine.ControlSteeringFeedback().Value( PercentageBipolar::Error );
                break;
            }
        }
    }

    if ( !reverseFeedbackAreInRange )
    {
        // At least one of the reverse feedback is not in range.
        // Track the first in range one that's in remote backup.
        for ( const auto& iterator : propulsionLines )
        {
            auto& propulsionLine = iterator.Item();
            if ( _isActive[propulsionLine.BoundLocation()] &&
                 IsInRange( propulsionLine.ControlReverseFeedback().Value( PercentageBipolar::Error ) ) )
            {
                // PENDING: This works for <= 2 jet AVXExpress systems ONLY.
                _reverseFeedbackTracker.LastInRangeFeedback = propulsionLine.ControlReverseFeedback().Value( PercentageBipolar::Error );
                break;
            }
        }
    }

    if ( changed )
    {
        if ( steeringFeedbackAreInRange )
        {
            // We now have in range steering feedback!
            // Set the pending demand to provide a starting point before next button press.
            _pendingSteering = _steeringFeedbackTracker.GetTrustedFeedback( propulsionLines );
        }

        if ( reverseFeedbackAreInRange )
        {
            // We now have in range reverse feedback!
            // Set the pending demand to provide a starting point before next button press.
            _pendingReverse = _reverseFeedbackTracker.GetTrustedFeedback( propulsionLines );
        }
    }
}

bool RemoteBackupController::RemoteBackupSteeringInOpenLoop()
{
    // Any Propulsion-Lines indicating 'Use Open-Loop for Backup Steering'
    return _forceOpenLoopSteering.Any( [] ( const bool& forceOpenLoop ) { return forceOpenLoop; } );
}

bool RemoteBackupController::RemoteBackupReverseInOpenLoop()
{
    // Any Propulsion-Lines indicating 'Use Open-Loop for Backup Reverse'
    return _forceOpenLoopReverse.Any( [] ( const bool& forceOpenLoop ) { return forceOpenLoop; } );
}

void RemoteBackupController::AdjustToPendingDemand( PercentageBipolarSteppable& demand, PercentageBipolar& pendingDemand )
{
    if ( IsInRange( pendingDemand ) )
    {
        demand.Set( pendingDemand );
        pendingDemand = PercentageBipolar::NotFitted;
    }
}

PercentageBipolar RemoteBackupController::FeedbackTracker::GetTrustedFeedback( SystemModel::PropulsionLineVector& propulsionLines )
{
    PercentageBipolar trustedFeedback = PercentageBipolar::Error;
    if ( IsInRange( LastInRangeFeedback ) )
    {
        // Get the in range value from last check if available.
        trustedFeedback = LastInRangeFeedback;
    }
    else
    {
        // We don't have an InRange feedback from last check.
        // Fall back to the average of what we have.
        Average<PercentageBipolar, PercentageBipolar::BaseT, SystemConstraints::MaximumPropulsionLines, int32_t> averageAxisFeedback;
        for ( const auto& iterator : propulsionLines )
        {
            auto& propulsionLine = iterator.Item();
            if ( _isActive[propulsionLine.BoundLocation()] )
            {
                if ( JetAxis == JetAxis::Reverse )
                {
                    averageAxisFeedback.Add( propulsionLine.ControlReverseFeedback().Value( PercentageBipolar::Error ) );
                }
                else
                {
                    averageAxisFeedback.Add( propulsionLine.ControlSteeringFeedback().Value( PercentageBipolar::Error ) );
                }
            }
        }
        trustedFeedback = averageAxisFeedback.Value();
    }
    return trustedFeedback;
}
