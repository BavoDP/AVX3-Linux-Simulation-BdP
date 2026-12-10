/// Remote Demand Controller
///
/// Static class to generate RemotePropulsionDemand messages based on input from various RemoteControlSets or RemoteBackupController (and Shared
/// Backup Gearbox buttons if any are enabled in the Binding Data); *OR* RemotePropulsionVectorDemand messages based on input from an Advanced
/// Controller.
///
/// Sends RemotePropulsionDemand *OR* RemotePropulsionVectorDemand messages in response to 'Demand' Control-Syncs.
///

// Includes
#include "RemoteDemandController.h"

#include "StandardControlSetProcessor.h"
#include "ThreeAxisControlSetProcessor.h"
#include "TargetedControlSetProcessor.h"
#include "AdvancedControlProcessor.h"
#include "ControlModeManager.h"
#include "RemoteActionMonitor.h"
#include "Transfer.h"
#include "AutopilotController.h"
#include "RemoteBackupController.h"
#include "FiFiDemandController.h"
#include "VesselControlParameters.h"
#include "VesselControlAdjustments.h"

#include "OperatingConditionManager.h"
#include "SystemModelManager.h"
#include "MembershipManager.h"
#include "Synchronisation.h"
#include "Utilities.h"

#include "AVX3SystemModel/Caster.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HJTypes/Utilities.h"

#include "GearboxSTMManager.h"

using namespace HamJet::RTE::Diagnostics;

using namespace AVX3;

using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::NMEA2000Protocol;
using namespace HamJet::RTE::Math;
using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using HamJet::Models::System::PropulsionLineMap;
using HamJet::Models::System::PropulsionLineSpecific;


// Defines & Macros

// Global Data

// Local Data
Network::NetworkPortReference RemoteDemandController::_systemNetwork0Reference( Network::NoNetwork );
Network::NetworkPortReference RemoteDemandController::_systemNetwork1Reference( Network::NoNetwork );

SystemModels::AVX3::RemoteControlSet* RemoteDemandController::_plastInControlSet = nullptr;
SystemModels::AVX3::AdvancedController* RemoteDemandController::_pactiveAdvancedController = nullptr;
bool RemoteDemandController::_autopilotEngaged = false;

bool RemoteDemandController::_isSingleJetSystem = false;
SignalBipolar RemoteDemandController::_remoteSteeringInput( SignalBipolar::NotFitted );

ControlSetProcessorData::ThreeAxisControlSet RemoteDemandController::_threeAxisSetupControlInput;

HamJet::RTE::Timing::ExpiryTimer RemoteDemandController::_threeAxisControlSetupInputExpiry;


// Constant Data

// Local Functions

// Class Implementation

void RemoteDemandController::HandleSystemNetwork0Established( NetworkPortReference networkReference )
{
    _systemNetwork0Reference = networkReference;
}

void RemoteDemandController::HandleSystemNetwork1Established( NetworkPortReference networkReference )
{
    _systemNetwork1Reference = networkReference;
}

bool RemoteDemandController::IsSynchronised()
{
    bool isSynchronised = true;
    if ( SystemModelManager::Exists() )
    {
        SystemModelManager* pmodelManager = SystemModelManager::GetInstance();
        SystemModels::AVX3::RemoteController* plocal = pmodelManager->LocalRemoteController();
        SystemModels::AVX3::RemoteController* ppeer = pmodelManager->PeerRemoteController();
        if ( ( plocal != nullptr ) &&
             ( plocal->RemoteDemandController() != nullptr ) &&
             ( ppeer != nullptr ) &&
             ( ppeer->RemoteDemandController() != nullptr ) )
        {
            // Propulsion-Lines
            // Check all PropulsionLines
            auto& propulsionLines = pmodelManager->SystemModel().PropulsionLines();
            for ( uint_fast8_t i = 0; ( i < propulsionLines.Count() ) && isSynchronised; i++ )
            {
                PropulsionLineLocation location = propulsionLines.Item( i ).BoundLocation();

                // We store what we calculated last time in the local RemoteDemandController.
                // This is to check weather we agree to what our peer is demanding to make sure
                // there is no big jump in demand when recovering from a split system.
                //
                // If we are not leading, we won't have any latched values and we treat them
                // as aligned.
                isSynchronised &= (
                    // Reverse
                    Synchronisation::ValueIsAligned(
                        plocal->RemoteDemandController()->RemoteReverseDemand( location ).Latched(),
                        ppeer->RemoteDemandController()->RemoteReverseDemand( location ).Latched(),
                        Synchronisation::ReverseAlignmentThresholdPercent ) &&
                    // Throttle
                    Synchronisation::ValueIsAligned(
                        plocal->RemoteDemandController()->RemoteThrottleDemand( location ).Latched(),
                        ppeer->RemoteDemandController()->RemoteThrottleDemand( location ).Latched(),
                        Synchronisation::ThrottleAlignmentThresholdPercent ) &&
                    // Steering
                    Synchronisation::ValueIsAligned(
                        plocal->RemoteDemandController()->RemoteSteeringDemand( location ).Latched(),
                        ppeer->RemoteDemandController()->RemoteSteeringDemand( location ).Latched(),
                        Synchronisation::SteeringAlignmentThresholdPercent ) &&
                    // Remote X Demand
                    Synchronisation::ValueIsAligned(
                        plocal->RemoteDemandController()->RemoteXDemand( location ).Latched(),
                        ppeer->RemoteDemandController()->RemoteXDemand( location ).Latched(),
                        Synchronisation::RemoteXDemandAlignmentThresholdPercent ) &&
                    // Remote Y Demand
                    Synchronisation::ValueIsAligned(
                        plocal->RemoteDemandController()->RemoteYDemand( location ).Latched(),
                        ppeer->RemoteDemandController()->RemoteYDemand( location ).Latched(),
                        Synchronisation::RemoteYDemandAlignmentThresholdPercent ) &&
                    // FiFi Throttle Demand if fitted
                    ( !DEPRECATEDVesselControlParameters::FFSIsFitted() ||
                      ( Synchronisation::ValueIsAligned(
                          plocal->RemoteDemandController()->FiFiControlSetThrottleDemand( location ).Latched(),
                          ppeer->RemoteDemandController()->FiFiControlSetThrottleDemand( location ).Latched(),
                          // This is much smaller than the above thresholds. Unlike the demands above where they are
                          // calculated from independent inputs, this demand is sync across the Vessel Controllers and they should match.
                          PercentageShorter::FromConstant( 1 ) ) )
                    )
                    );
            }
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

void RemoteDemandController::HandleSystemModelUpdated()
{
    // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
    _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) ||
                        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults) );

    // Clear everything out and start from scratch:
    _propulsionLines.SetAll( {} );
    _remoteBackupControllerIsActive.SetAll( false );

    _plastInControlSet = nullptr;

    // We're going to rebuild the required GearboxDemandSTMs - clear any existing STMs first
    GearboxSTMManager::ClearSTMs();

    // Initialise from the new System Model
    SetUpPropulsionLines();

    // PENDING: Do we need to do anything else?
}

void RemoteDemandController::SetUpPropulsionLines()
{
    SystemModels::AVX3::SystemModel& systemModel = SystemModelManager::Instance().SystemModel();

    // Build up the arrays from the System Model
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();
        const auto location = propulsionLine.BoundLocation();
        if ( IsValid( location ) )
        {
            auto& propulsionLineData = _propulsionLines[location];
            propulsionLineData.pModel = &propulsionLine;
            propulsionLineData.DemandUpdateExpiry.Stop();

            // PENDING BstJ: BK - temporary way of discerning Automatic or Manual
            const bool shaftEngagementIsAutomatic = ( propulsionLine.Role() != JetRole::Normal );
            if ( auto* pgearboxSTM = GearboxSTMManager::CreateSTM( location, shaftEngagementIsAutomatic );
                 pgearboxSTM != nullptr )
            {
            if ( !propulsionLine.ShaftEngagementControlIsFitted() )
            {
                // No shaft-engagement control on this Propulsion-Line
                    pgearboxSTM->ForceNotFitted();
                    pgearboxSTM->SetBackflushAvailable( false );
            }
            else
            {
                // We have shaft-engagement control on this Propulsion-Line (either via a gearbox or because an Electric or Series Hybrid vessel)
                    pgearboxSTM->GearboxFitted();
                const bool backflushAvailable = propulsionLine.BackflushControlIsAvailableNow( DEPRECATEDVesselControlParameters::PropulsionType() );
                    pgearboxSTM->SetBackflushAvailable( backflushAvailable );
            }
        }
    }
}
}

void RemoteDemandController::ClearAndStopLastThreeAxisControlSetupCommand()
{
    _threeAxisSetupControlInput.Surge = Convert::IntegerTo<PercentageBipolar>( 0 );
    _threeAxisSetupControlInput.Sway = Convert::IntegerTo<PercentageBipolar>( 0 );
    _threeAxisSetupControlInput.Yaw = Convert::IntegerTo<PercentageBipolar>( 0 );

    _threeAxisControlSetupInputExpiry.Stop();
}

/// Has ATattribute Handler(DemandSync, Function)
///
/// We need to update all our Control variables and, if we are
/// 'Active', send a message with the Demand based on the latest data.
///
void RemoteDemandController::HandleDemandSync( SystemModels::AVX3::RemoteController& remoteController )
{
    // We assume that SourceManager checks the OperatingCondition is Operational before updating
    // Sources and triggering this Trigger.
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

    if ( LeadershipManager::IsLeading( Group::Vessel ) &&
         ( &remoteController == SystemModelManager::Instance().LocalRemoteController() ) )
    {
        SystemModels::AVX3::SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        // Find the 'In-Control' Control Set
        SystemModels::AVX3::RemoteControlSet* pinControlSet = Transfer::ControlSetInControl();

        if ( DEPRECATEDVesselControlParameters::SDUBackupIsFitted() )
        {
            auto& propulsionLines = systemModel.PropulsionLines();
            for ( const auto& iterator : propulsionLines )
            {
                PropulsionLineLocation location = iterator.Item().BoundLocation();
                if ( IsValid( location ) )
                {
                    RemoteBackupController::UpdateAndSendBackupDemand( location, _systemNetwork0Reference | _systemNetwork1Reference );
                }
            }
        }

        if ( ControlModeManager::ControlMethod() == ControlMethod::ThrustVector )
        {
            SendRemotePropulsionVectorDemands( systemModel );
        }
        else
        {
            SendRemotePropulsionDemands( systemModel, pinControlSet );
        }
        // Record the last 'In-Control Set', autopilot and RemoteBackup state so we can start Ramps
        // when Control is transferred or when autopilot is engaged or disengaged
        _plastInControlSet = pinControlSet;
        _autopilotEngaged = AutopilotController::IsEngaged();
        _remoteBackupControllerIsActive = RemoteBackupController::IsActive();
    }
}

/// Has ATattribute Handler(FeedbackSync, Function)
///
/// We need to, if we are 'Active', send any feedback messages
///
void RemoteDemandController::HandleFeedbackSync( SystemModels::AVX3::RemoteController& remoteController )
{
    // We assume that SourceManager checks the OperatingCondition is Operational before updating
    // Sources and triggering this Trigger.
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );


    // Currently nothing to do!!!
}

void AVX3::RemoteDemandController::SendRemotePropulsionVectorDemands( SystemModels::AVX3::SystemModel& systemModel )
{
    // Default message fields to Remote Backup Controller Is NOT Active, Unknown Demands and Gearbox States.
    static_assert( SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines == 6, "Incorrect assumption about size of array during initialization" );
    // PENDING:(WLF:)#7911: This should get the same treatment as `SendRemotePropulsionDemands()`.
    // I.e. - Make the messages `static` (and use `PropulsionLineSpecific`); with '0' defaults; and revert to defaults on !`updatedOK` and Demand Expiry...
    RemotePropulsionVectorDemand demandMessages[SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines] =
    {
        { PropulsionLineLocation::Unknown, GearboxState::Unknown, false, false, PercentageShortishisher::Error, PercentageShortishisher::Error, PercentageBipolar::Unknown, PercentageShorter::Unknown },
        { PropulsionLineLocation::Unknown, GearboxState::Unknown, false, false, PercentageShortishisher::Error, PercentageShortishisher::Error, PercentageBipolar::Unknown, PercentageShorter::Unknown },
        { PropulsionLineLocation::Unknown, GearboxState::Unknown, false, false, PercentageShortishisher::Error, PercentageShortishisher::Error, PercentageBipolar::Unknown, PercentageShorter::Unknown },
        { PropulsionLineLocation::Unknown, GearboxState::Unknown, false, false, PercentageShortishisher::Error, PercentageShortishisher::Error, PercentageBipolar::Unknown, PercentageShorter::Unknown },
        { PropulsionLineLocation::Unknown, GearboxState::Unknown, false, false, PercentageShortishisher::Error, PercentageShortishisher::Error, PercentageBipolar::Unknown, PercentageShorter::Unknown },
        { PropulsionLineLocation::Unknown, GearboxState::Unknown, false, false, PercentageShortishisher::Error, PercentageShortishisher::Error, PercentageBipolar::Unknown, PercentageShorter::Unknown },
    };
    GearboxState gearboxDemands[SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines] =
    {
        GearboxState::Unknown, GearboxState::Unknown, GearboxState::Unknown, GearboxState::Unknown, GearboxState::Unknown, GearboxState::Unknown
    };
    // No Steering Input when sending Vector Demands
    _remoteSteeringInput = SignalBipolar::NotFitted;

    auto& propulsionLines = systemModel.PropulsionLines();

    for ( const auto& iterator : propulsionLines )
    {
        uint32_t i = iterator.Index();
        PropulsionLineLocation location = iterator.Item().BoundLocation();
        if ( IsValid( location ) )
        {
            if ( auto* pgearboxSTM = GearboxSTMManager::STMAt( location );
                 pgearboxSTM != nullptr )
            {
                gearboxDemands[i] = pgearboxSTM->GearboxDemand();
        }
        }
        // Fill this in now...
        demandMessages[i].Location = location;
    }

    if ( _pactiveAdvancedController != nullptr )
    {
        // PENDING BstJ:(WLF:) There is no need for special Boost Jet handling AFAICT - they should always be marked
        // as "Non-Utilized" for Vectored Control...
        (void)AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( demandMessages, gearboxDemands, propulsionLines.Count(),
                                                                                    *_pactiveAdvancedController, propulsionLines );
    }
    else
    {
        // No active AdvancedController. Can't figure out the demands...
    }

    // Vector Demands cannot ramp Steering or Reverse, cancel.
    // Throttle ramp can be turned on only if it is in FiFi.
    _propulsionLines.ForAll( []( auto& propulsionLine ) -> void { propulsionLine.RampController.Steering.Cancel();
                                                                  propulsionLine.RampController.Reverse.Cancel();
                                                                } );

    // Loop over propulsion lines
    for ( const auto& iterator : propulsionLines )
    {
        uint32_t i = iterator.Index();

        // FiFi throttle override
        {
            auto& msg = demandMessages[i];
            auto location = msg.Location;
            auto& throttleRamp = _propulsionLines[location].RampController.Throttle;

            if ( !FiFiOverrideThrottleIfApplicable( iterator.Item(), throttleRamp,
                                                    msg.MinimumThrottle, Convert::TypeTo<PercentageUnipolar>( msg.MinimumThrottle ) ) )
        {
                throttleRamp.Cancel();
        }

            if ( throttleRamp.IsRamping() )
            {
                // Compare new throttle demand to feedback and cancel ramp if it's moved enough
                auto feedback = Convert::TypeTo<PercentageUnipolar>( iterator.Item().ControlThrottleFeedback().Value( Signal::Error ) );
                throttleRamp.Update( feedback, Convert::TypeTo<PercentageUnipolar>( msg.MinimumThrottle) );
            }
            msg.ApplyRamp = throttleRamp.IsRamping();
        }

        // Update our local RemoteDemandController then send the demand message out
        if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            // We only need to update ourselves if we're currently Leading, as the only use case is to check Synchronisation.
            static_assert( Network::NetworkService::LoopbackIsSupported( PGNRemotePropulsionVectorDemand,
                                                                         RemotePropulsionVectorDemand::MaxEncodedSize ),
                           "Loop-back not supported for RemotePropulsionVectorDemand!" );
            (void)NetworkService::Loopback( demandMessages[i] );

            // Send a RemoteDemand message to the System Networks.
            // Not using a rate limited sender here as the VCU ALWAYS sends on the Sync message, unless
            // it is Inactive in which case it doesn't send at all
            NetworkService::Send( &(demandMessages[i]), _systemNetwork0Reference | _systemNetwork1Reference );
        }

    }
    // End Loop over propulsion lines

    // Send the VesselVectorControlCapability message
    if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        VesselVectorControlCapability capabilityMessage;
        AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( capabilityMessage );
        NetworkService::Send( &capabilityMessage, _systemNetwork0Reference | _systemNetwork1Reference );
    }

}

void AVX3::RemoteDemandController::SendRemotePropulsionDemands( SystemModels::AVX3::SystemModel& systemModel,
                                                                SystemModels::AVX3::RemoteControlSet *pinControlSet )
{
    // Loop over all Jet Positions - updating our Ramp data and sending a Remote Propulsion
    // Demand message for each one (if we're 'Active')...
    // Process the Sync whether this is from the Local or Peer RemoteDemandController: if we're getting this then it's from an Active one.
    // When we're in Standby we need to still process so that we handle InControlSet, Autopilot and Ramping changes properly.
    // The messages should only actually be sent if we're Leading.
    auto& propulsionLines = systemModel.PropulsionLines();
    // Prepare the ControlSetProcessorData outside of the loop so we're not recalculating the same thing for each Propulsion-Line.
    // NOTE that only the Control Set Type that matches *pinControlSet will get populated and have "In Control" set
    // NOTE ALSO that these constructors MUST therefore be able to deal with `nullptr` for the argument.
    ControlSetProcessorData::StandardControlSet standardControlSetData( pinControlSet );
    ControlSetProcessorData::ThreeAxisControlSet threeAxisControlSetData( pinControlSet );
    ControlSetProcessorData::TargetedControlSet targetedControlSetData( pinControlSet );
    ControlSetProcessorData::PropulsionLineSummary propulsionLineSummaryData( propulsionLines );

    // PENDING:(WLF:) This logic means that if the Autopilot is engaged, BUT we have a bung Steering Input from it, then we will revert
    // to the Input from the Control Set - is that correct???
    if ( const auto autopilotSteeringInput = AutopilotController::SteeringInput();
         autopilotSteeringInput.has_value() && AutopilotController::IsEngaged() )
    {
        // Autopilot is engaged so use this steering instead
        standardControlSetData.OverrideSteeringInput( autopilotSteeringInput.value() );
        targetedControlSetData.OverrideSteeringInput( autopilotSteeringInput.value() );
    }

    if ( standardControlSetData.IsInControl )
    {
        _remoteSteeringInput = standardControlSetData.SteeringInput;
    }
    else if ( targetedControlSetData.IsInControl )
    {
        _remoteSteeringInput = targetedControlSetData.SteeringInput;
    }
    else
    {
        _remoteSteeringInput = SignalBipolar::NotFitted;
    }

    // Create messages and set to default.
    // Will send messages with '0' Demands, all Ramps ON, and Remote Backup Controller Is Active = false.
    // These are `static` so we have the option of remaining at the last valid values...
    static PropulsionLineSpecific<RemotePropulsionDemand> demandMessages
    {
        // Location,    Remote Backup Controller Is Active, Apply Str/Rev/Thr Ramp,  Minimum Throttle,              Gearbox
        PropulsionLineLocation::Unknown,          false,  true, true, true,        PercentageLowShorter::Unknown, GearboxState::Unknown,
        // Steering, Reverse, Throttle,                                                                                    Control Input At Zero Speed Position
        PercentageBipolar::FromConstant( 0 ), PercentageBipolar::FromConstant( 0 ), PercentageUnipolar::FromConstant( 0 ), false
    };

    // Loop over propulsion lines
    for ( const auto& iterator : propulsionLines )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();
        const auto location = propulsionLine.BoundLocation();
        // Ensure the propulsion line location is valid (i.e. is not 'Unknown') and translate it into an array index.
        // PropulsionLineMap::Index should always be valid here as we got Location from our internal system model - but just in case...
        if ( !IsValid( location ) )
        {
            _DEBUG_ASSERT_( false );
            // Don't send a message
            continue;
        }
        auto& msg = demandMessages[location];
        auto& propulsionLineData = _propulsionLines[location];
        bool updatedSuccessfully = false;

        msg.Location = location;

        // From the RemoteDemandController PoV, a Boost Jet is "non-utilized" if EITHER the Gearbox Feedback OR the Output is not "Auto-Drive".
        // This covers all cases of being disengaged; engaging / disengaging; in Backflush; and being in Backup/Local.
        const bool isNonUtilizedBoostJet = HJTypes::Utilities::IsBoostRole( propulsionLine.Role() ) &&
                                           ( !propulsionLine.ControlShaftEngagementFeedback().Equals( GearboxState::AutoDrive ) ||
                                             !propulsionLine.PropulsionOutputController()->ShaftEngagementOutput().Equals( GearboxState::AutoDrive ) );

        const bool isFiFiActive = ( propulsionLine.FFSController() != nullptr ) &&
                                  ( HJTypes::Utilities::JETfighterIsActive( propulsionLine.FFSController()->State().Value( HJTypes::JETfighterState::Unknown ) ) );

        msg.RemoteBackupControllerIsActive = RemoteBackupController::IsActive( location );
        if ( msg.RemoteBackupControllerIsActive )
        {
            updatedSuccessfully = RemoteBackupController::UpdateDemandMessageFromRemoteBackup( msg, propulsionLine );
        }
        else if ( isNonUtilizedBoostJet )
        {
            // This is a Boost Jet and it is NOT being Utilized. Drop to Idle / Dead-Ahead (no ramps)!
            // No Reverse Duct - ALWAYS Not Fitted
            msg.Reverse = PercentageBipolar::NotFitted;
            // Steering will either be Not Fitted (if we don't have a Steering Nozzle) OR
            // dead-ahead ('cos we're a Boost Jet that's non-utilized)
            msg.Steering = ( propulsionLine.Role() == JetRole::SteeringBoost ) ? Utilities::AdjustBipolarDemand( PercentageBipolar::FromConstant( 0 ),
                                                                                                                 VesselControlAdjustments::DeadAheadAdjustment() )
                                                                               : PercentageBipolar::NotFitted;

            // Throttle for non utilised Boost Jet is kept at the unadjusted minimum unless FiFi is Active
            msg.Throttle = isFiFiActive ? Convert::TypeTo<PercentageUnipolar>( ControlSetProcessorData::DetermineIdleThrottle() )
                                        : Zero<PercentageUnipolar>;
            msg.MinimumThrottle = Convert::TypeTo<PercentageLowShorter>( msg.Throttle );
            msg.ControlInputAtZeroSpeedPosition = true;

            updatedSuccessfully = true;
        }
        else
        {
            updatedSuccessfully = UpdateDemandMessageFromControlSetProcessorData( msg, propulsionLine,
                                                                                  standardControlSetData,
                                                                                  threeAxisControlSetData,
                                                                                  targetedControlSetData,
                                                                                  propulsionLineSummaryData );
        }

        if ( !updatedSuccessfully )
        {
            if ( propulsionLineData.DemandUpdateExpiry.IsExpired() )
            {
                // Unsupported or null Control Set, or bung Control Set
                // Revert to '0' Demands and Turn ON all the Ramps for this Propulsion-Line NOW!
                // NOTE that this used to prevent sending any message at all!!! But we're pretty sure that was a bug...
                Trace::WriteLineIf( _Trace && ( !propulsionLineData.RampController.Steering.IsRamping() ||
                                                !propulsionLineData.RampController.Reverse.IsRamping() ||
                                                !propulsionLineData.RampController.Throttle.IsRamping() ),
                    "%s: ALL Ramps ON (1) for %s Demand", __FUNCTION__, ToString( location ) );
                propulsionLineData.RampController.Steering.StartRamp( msg.Steering );
                propulsionLineData.RampController.Reverse.StartRamp( msg.Reverse );
                propulsionLineData.RampController.Throttle.StartRamp( msg.Throttle );
                msg.Steering = PercentageBipolar::FromConstant( 0 );
                msg.Reverse = PercentageBipolar::FromConstant( 0 );
                msg.Throttle = PercentageUnipolar::FromConstant( 0 );

                // NOTE that this leaves `msg.Gearbox` UNCHANGED! It will stay at the last sent value... FOREVER!
                // NOTE ALSO that these Ramps stay 'ON' FOREVER! We never check the Feedback and cancel them...

                propulsionLineData.DemandUpdateExpiry.Stop();
            }
            // else - do nothing for now - we will send the last data in the message until we expire / recover...
        }
        else
        {
            // Note: This uses PercentageShortishisher because we want the same FiFi throttle being set
            //       when switching between Direct and Vector control method.
            PercentageShortishisher fifiOverridingThrottle;
            bool throttleOverriddenByFiFi = FiFiOverrideThrottleIfApplicable( propulsionLine, propulsionLineData.RampController.Throttle,
                                                                              fifiOverridingThrottle, Convert::TypeTo<PercentageUnipolar>( msg.MinimumThrottle ) );
            if ( throttleOverriddenByFiFi )
            {
                msg.Throttle = Convert::TypeTo<PercentageUnipolar>( fifiOverridingThrottle );
            }

            propulsionLineData.DemandUpdateExpiry.Start( PropulsionLineData::DemandUpdateExpiryTime );

            // Determine the Gearbox Demand
            // 'location' has been checked for validity above - it's safe to use...
            if ( auto* pgearboxSTM = GearboxSTMManager::STMAt( location );
                 pgearboxSTM != nullptr )
            {
                msg.Gearbox = pgearboxSTM->GearboxDemand();
            }

            // Determine what Ramps to start, and whether to unlatch gearbox buttons
            if ( isNonUtilizedBoostJet )
            {
                // This is a Boost Jet and it is NOT being Utilized. Drop to Idle / Dead-Ahead (no ramps)!
                propulsionLineData.RampController.Steering.Cancel();
                propulsionLineData.RampController.Reverse.Cancel();

                if ( !throttleOverriddenByFiFi )
                {
                    // Only cancel the ramp if throttle is not controlled by FiFi
                    propulsionLineData.RampController.Throttle.Cancel();
                }
                else if ( !propulsionLineData.IsFiFiActive && isFiFiActive )
                {
                    // Turn throttle ramp on for the non utilised boost jet because
                    // FiFi has just become Active - idle adjustment is now applied.
                    propulsionLineData.RampController.Throttle.StartRamp( msg.Throttle );
                }
                else
                {
                    // DON'T touch the throttle ramp
                }
            }
            else if ( ( !propulsionLine.Mode().Equals( PropulsionLineMode::Remote ) ) ||
                      ( _plastInControlSet != pinControlSet ) ||
                      ( _remoteBackupControllerIsActive[location] != RemoteBackupController::IsActive( location ) ) ||
                      ( propulsionLineData.IsNonUtilizedBoostJet && !isNonUtilizedBoostJet ) )
            {
                // Either:
                //  - We don't know the Mode, or not under Remote control, OR
                //  - In-Control Set has changed, OR
                //  - Remote has either entered or exited 'Remote Backup' OR
                //  - This is a Boost Jet and it just started being Utilized (or stopped being a Boost... very unlikely)
                // Turn ON all the Ramps for this Propulsion-Line NOW!
                Trace::WriteLineIf( _Trace && ( !propulsionLineData.RampController.Steering.IsRamping() ||
                                                !propulsionLineData.RampController.Reverse.IsRamping() ||
                                                !propulsionLineData.RampController.Throttle.IsRamping() ),
                    "%s: ALL Ramps ON (2) for %s Demand", __FUNCTION__, ToString( location ) );
                propulsionLineData.RampController.Steering.StartRamp( msg.Steering );
                propulsionLineData.RampController.Reverse.StartRamp( msg.Reverse );
                propulsionLineData.RampController.Throttle.StartRamp( msg.Throttle );

                // Unlatch the gearbox button for this propulsion line
                // PENDING BstJ:(WLF:) This didn't used to get called for the last case (entered or exited 'Remote Backup')
                // - but I'm pretty sure it's OK... Even if we do ever support SDU-based Backup in full AVX...
                propulsionLineData.GearboxButton.Unlatch();
            }
            else if ( _autopilotEngaged != AutopilotController::IsEngaged() )
            {
                // Turn steering ramp on as autopilot has either been engaged or disengaged
                propulsionLineData.RampController.Steering.StartRamp( msg.Steering );
            }
            else
            {
                // Don't start no new Ramps
            }

            // Update any Ramp Controls in progress - which may well be Ramps we just started! But that's exactly what we want...
            if ( propulsionLineData.RampController.Steering.IsRamping() )
            {
                // Compare msg.Steering to start point and cancel ramp if it's moved enough
                auto feedback = propulsionLine.ControlSteeringFeedback().Value( PercentageBipolar::Error );
                propulsionLineData.RampController.Steering.Update( feedback, msg.Steering );
            }
            if ( propulsionLineData.RampController.Reverse.IsRamping() )
            {
                // Compare msg.Reverse to last time and cancel ramp if it's moved enough
                auto feedback = propulsionLine.ControlReverseFeedback().Value( PercentageBipolar::Error );
                propulsionLineData.RampController.Reverse.Update( feedback, msg.Reverse );
            }
            if ( propulsionLineData.RampController.Throttle.IsRamping() )
            {
                // Compare msg.Throttle to last time and cancel ramp if it's moved enough
                PercentageUnipolar feedback = Convert::TypeTo<PercentageUnipolar>( propulsionLine.ControlThrottleFeedback().Value( Signal::Error ) );
                propulsionLineData.RampController.Throttle.Update( feedback, msg.Throttle );
            }
        }
        msg.ApplySteeringRamp = propulsionLineData.RampController.Steering.IsRamping();
        msg.ApplyReverseRamp = propulsionLineData.RampController.Reverse.IsRamping();
        msg.ApplyThrottleRamp = propulsionLineData.RampController.Throttle.IsRamping();

        // Update our local RemoteDemandController then send it out
        if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            // We only need to update ourselves if we're currently Leading, as the only use case is to check Synchronisation.
            static_assert( Network::NetworkService::LoopbackIsSupported( PGNRemotePropulsionDemand,
                                                                            RemotePropulsionDemand::MaxEncodedSize ),
                            "Loop-back not supported for RemotePropulsionDemand!" );
            (void)NetworkService::Loopback( msg );
            /// Send a RemoteDemand message to the System Networks.
            // Not using a rate limited sender here as the VCU ALWAYS sends on the Sync message, unless
            // it is Inactive in which case it doesn't send at all
            NetworkService::Send( &msg, _systemNetwork0Reference | _systemNetwork1Reference );
        }

        propulsionLineData.IsNonUtilizedBoostJet = isNonUtilizedBoostJet;
        propulsionLineData.IsFiFiActive = isFiFiActive;
    }
    // End loop over PropulsionLines
}

bool RemoteDemandController::FiFiOverrideThrottleIfApplicable( const SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                               RampControl<PercentageUnipolar>& throttleRamp,
                                                               PercentageShortishisher& throttle, PercentageUnipolar idleThrottle )
{
    bool overrideThrottle = false;
    auto location = propulsionLine.BoundLocation();

    // Calculate the Throttle demand that applies to Fi-Fi
    auto& fifiThrottle = _propulsionLines[location].FiFiThrottle;
    // Only use the FFCU if we're actually 'Active' (i.e. not in Priming, Pump Station Mode, or Throttle Shutdown) - otherwise
    // reset the Fi-Fi Demand to Idle
    const auto fifiThrottleChange = FiFiDemandController::ActiveFiFiThrottleControlInput( location );
    if ( fifiThrottleChange.has_value() )
    {
        const auto fifiMaxThrottle = DEPRECATEDVesselControlParameters::FFSThrottleMaximum( location );
        if ( IsInRange( fifiThrottleChange.value() ) && IsInRange( fifiMaxThrottle ) &&
             ( idleThrottle < fifiMaxThrottle ) )
        {
            if ( throttleRamp.IsRamping() &&
                ( fifiThrottleChange.value() < Zero<PercentageBipolar> ) )
            {
                // Throttle down and is ramping (from previous throttle up). Cancel ramp then start from the last feedback.
                // This doesn't start from the ramp target! We want to throttle down immediately from the current level.
                throttleRamp.Cancel();
                // Feedback is % from idle to max throttle. Scale it back to 0-100%.
                // Error value is preserved.
                fifiThrottle = Convert::ScaleToNominalRange( Convert::TypeTo<PercentageUnipolar>( propulsionLine.ControlThrottleFeedback().Value( Signal::Error ) ),
                                                             idleThrottle, fifiMaxThrottle );
            }

            // Adjust throttle
            // We have to be at idle to enter Fi-Fi.
            // So msg.Throttle must be idle to start with.
            fifiThrottle = Utilities::AddWithClamp( fifiThrottle, fifiThrottleChange.value() );

            // fifiThrottle is the percentage over the usable throttle range (idle(0%) - maximum)
            throttle = Convert::TypeTo<PercentageShortishisher>( Convert::ScaleToReducedRange( fifiThrottle, idleThrottle, fifiMaxThrottle ) );
            // AFTER we have the final throttle value, turn on ramp if throttle up
            if ( fifiThrottleChange.value() > Zero<PercentageBipolar> )
            {
                throttleRamp.StartRamp( Convert::TypeTo<PercentageUnipolar>( throttle ) );
            }
        }
        else
        {
            // Throttle can't be determined. Fall back to idle (ready for next time / recover!)
            fifiThrottle = PercentageUnipolar::Minimum;
            throttle = Convert::TypeTo<PercentageShortishisher>( idleThrottle );
        }

        overrideThrottle = true;
    }
    else
    {
        // No active Fi-Fi Throttle Control - revert to 'Idle' (ready for next time!)
        // fifiThrottle is the percentage over the usable throttle range (idle(0%) - maximum)
        fifiThrottle = PercentageUnipolar::Minimum;
    }

    // Lastly, record the pre-scale throttle demand. This is for voyage data recorder.
    // If not using fifiThrottle or FiFi not fitted, this is 0% and it is what we want.
    FiFiDemandController::UpdateFiFiControlSetThrottleDemand( location, Convert::TypeToWithSpecialValues<PercentageShorter>( fifiThrottle ) );

    return overrideThrottle;
}

void RemoteDemandController::HandleFiFiDemandUpdated( SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                      const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // We only care about Updates
    if ( eventFlags.LatchedSourceUpdated )
    {
        // Synchronise with the Active Leader if we're "Not Leading the Vessel" (i.e. Standby or Reserve).
        if ( !LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
            {
                const auto location = iterator.Item().BoundLocation();
                if ( const auto peerFiFiThrottleDemand = remoteDemandController.FiFiControlSetThrottleDemand( location ).Latched();
                     peerFiFiThrottleDemand.has_value() )
                {
                    _propulsionLines[location].FiFiThrottle = Convert::TypeTo<PercentageUnipolar>( peerFiFiThrottleDemand.value() );
                }
            }
        }
    }
}

void RemoteDemandController::HandleSharedGearboxInputUpdated( SystemModels::AVX3::SharedGearboxInput& sharedGearboxInput,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Always handle expiries, no matter what the Operating Condition
    // Updates will only come to us if we're Operational (see RemoteSourceManager::HandleRemoteButtonInputMessage())

    SystemModels::AVX3::RemoteControlSet* pinControlSet = Transfer::ControlSetInControl();
    if ( pinControlSet == nullptr )
    {
        // No one is in control - do nothing
        // PENDING - This shouldn't happen once the InControl system is implemented properly
        // add a DEBUG_ASSERT
        return;
    }

    // Only let the buttons change the gearbox state machine if the Control-Set In-control is
    // associated with the same control station as the button
    if ( sharedGearboxInput.ParentControlStation() != pinControlSet->ParentOperatingPosition()->ParentControlStation() )
    {
        // Not in control - do nothing
        // Don't need to tell the gearbox demand state machine to "GearboxButtonNotAvailable"
        // - a different BIU button or the SDU button might still be available
    }
    else
    {
        // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
        // Determine the INDEX from the Propulsion-Line LOCATION
        const auto location = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit>
            (sharedGearboxInput.BoundUnit())->ReportedLocation();

        if ( IsValid( location ) && ( _propulsionLines[location].pModel != nullptr ) )
        {
            auto& propulsionLineData = _propulsionLines[location];
            // Don't accept inputs when not in Remote, or when we've lost comms with this Propulsion Line
            if ( propulsionLineData.pModel->Mode().Equals( PropulsionLineMode::Remote ) )
            {
                // Determine the event from the button state and ID
                ButtonState buttonState = sharedGearboxInput.GearboxInput().Value( ButtonState::IsUnknown );
                const auto buttonID = sharedGearboxInput.BoundUnit()->DesignReference();
                ButtonEvent gearboxEvent = propulsionLineData.GearboxButton.Update( buttonState, buttonID );
                bool isButtonInactive = !( propulsionLineData.GearboxButton.IsLatched() );

                // Update gearbox button availability.
                bool gearboxButtonAvailable = ( OperatingConditionManager::IsOperational() &&
                                                ( propulsionLineData.pModel->RemoteGearboxControlStatus().Equals( GearboxControlStatus::Available ) ) );

                if ( auto* pgearboxSTM = GearboxSTMManager::STMAt( location );
                     pgearboxSTM != nullptr )
                {
                    pgearboxSTM->SetGearboxButtonAvailable( gearboxButtonAvailable );

                // Handle the button event whatever the Operating Condition as it could be an expiry.
                // We assume that if the gearbox input source is Functional this function will only get called.
                // when Operational (the DEBUG_ASSERT above helps us test this).
                    pgearboxSTM->HandleGearboxButtonEvent( gearboxEvent, isButtonInactive );
            }
        }
    }
}
}

void RemoteDemandController::HandleRemoteGearboxInputUpdated( SystemModels::AVX3::OperatorHMI &operatorHMI,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Always handle expiries, no matter what the Operating Condition
    // Updates will only come to us if we're Operational (see RemoteSourceManager::HandleRemoteButtonInputMessage())

    SystemModels::AVX3::RemoteControlSet* pinControlSet = Transfer::ControlSetInControl();
    if ( pinControlSet == nullptr )
    {
        // No one is in control - do nothing
        // PENDING - This shouldn't happen once the InControl system is implemented properly
        // add a DEBUG_ASSERT
        return;
    }

    // Determine the event from the Control Set's sources
    // Only let the buttons change the gearbox state machine if the Control-Set In-control is
    // associated with the same control station as the button
    if ( operatorHMI.ParentOperatingPosition() != pinControlSet->ParentOperatingPosition() )
    {
        // Not in control - do nothing
        // Don't need to tell the gearbox demand state machine to "GearboxButtonNotAvailable" - a BIU button could be available
    }
    else
    {
        // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
        for ( uint_fast8_t i = 0; i < SystemModels::AVX3::OperatorHMI::MaximumGearboxInputs; i++ )
        {
            SystemModels::AVX3::LocationTargetedButtonSource* pgearboxInput = operatorHMI.GearboxInput( i );
            if ( pgearboxInput != nullptr )
            {
                PropulsionLineLocation target = pgearboxInput->Target();
                if ( !IsValid( target ) )
                {
                    // Bad target somehow...
                }
                else
                {
                    if ( _propulsionLines[target].pModel != nullptr )
                    {
                        auto& propulsionLineData = _propulsionLines[target];
                        // Don't accept inputs when not in Remote, or when we've lost comms with this Propulsion Line
                        if ( propulsionLineData.pModel->Mode().Equals( PropulsionLineMode::Remote ) )
                        {
                            ButtonState buttonState = ButtonState::IsUnknown;
                            // Need to check the Operating Condition. This is necessary because this function
                            // could be called following an expiry in any OC, and it is possible (but unlikely) that
                            // some of the gearbox inputs have expired and not others.
                            // PENDING: Really? Most other code isn't quite so defensive...
                            if ( OperatingConditionManager::IsOperational() )
                            {
                                buttonState = pgearboxInput->Value( ButtonState::IsUnknown );
                            }
                            const auto buttonID = operatorHMI.BoundUnit()->DesignReference();
                            ButtonEvent gearboxEvent = propulsionLineData.GearboxButton.Update( buttonState, buttonID );
                            bool isButtonInactive = !( propulsionLineData.GearboxButton.IsLatched() );

                            // Update gearbox button availability.
                            bool gearboxButtonAvailable = ( OperatingConditionManager::IsOperational() &&
                                                            ( propulsionLineData.pModel->RemoteGearboxControlStatus().Equals( GearboxControlStatus::Available ) ) );

                            if ( auto* pgearboxSTM = GearboxSTMManager::STMAt( target );
                                 pgearboxSTM != nullptr )
                            {
                                pgearboxSTM->SetGearboxButtonAvailable( gearboxButtonAvailable );
                                pgearboxSTM->HandleGearboxButtonEvent( gearboxEvent, isButtonInactive );
                        }
                    }
                }
            }
        }
    }
}
}

void RemoteDemandController::HandleControlShaftEngagementFeedbackUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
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

    const auto location = propulsionLine.BoundLocation();

    if ( IsValid( location ) )
    {
        // Use the shaft-engagement feedback. This is the same for standard AVX
        // as the physical gearbox feedback, and in EHX we control and display
        // shaft-engagement not physical gearbox.
        const auto gearboxState = propulsionLine.ControlShaftEngagementFeedback().Value( GearboxState::Unknown );
        // Update the relevant gearbox STM with the state of the gearbox

      // If the PropulsionLine is currently forcing the Gearbox to Neutral, reflect that change here no matter what
        bool forceNeutral = propulsionLine.ControlForcedNeutral().Equals( true );

        // Allow ForceUnknown with the same criteria as the other "Force" functions, but based on Feedback instead of Output
        bool allowUnknown = propulsionLine.Mode().NotEquals( PropulsionLineMode::Remote );
        GearboxSTMManager::Update( location, gearboxState, forceNeutral, allowUnknown );
        }
    }

void RemoteDemandController::HandlePowertrainOutputUpdated( const SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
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

    HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine = *(propulsionOutputController.Parent());
    const auto location = propulsionLine.BoundLocation();

    if ( IsValid( location ) )
    {
        // Use the shaft-engagement output. This is the same for standard AVX
        // as the physical gearbox output, and in EHX we control and display
        // shaft-engagement not physical gearbox.
        const auto gearboxOutput = propulsionOutputController.ShaftEngagementOutput().Latched();

        // Update the relevant gearbox STM with the state of the gearbox.
        GearboxState gearboxOutputState = gearboxOutput.value_or( GearboxState::Unknown );

        bool pLineNotInRemote = propulsionLine.Mode().NotEquals( PropulsionLineMode::Remote );
        GearboxSTMManager::Update( location, gearboxOutputState, pLineNotInRemote );
            }
        }

void RemoteDemandController::HandleRemoteGearboxDemandUpdated( SystemModels::AVX3::RemoteDemandController& remoteDemandController,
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

    // Trying the best to synchronise with the Active Leader if we're "Not Leading the Vessel" (i.e. Standby or Reserve).
    if ( !LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        // NOTE: This is a little bit bollocks as we end up updating *ALL* GearboxSTMs each time *ONE* of them changes.
        // This is one of those good arguments for having Demand as an attribute of the P-Line in the Model instead
        // of the Remote Demand Controller...
        for ( auto& propulsionLineData : _propulsionLines )
        {
            if ( const auto* ppropulsionLine = propulsionLineData.pModel;
                 ( ppropulsionLine != nullptr ) )
            {
                const auto location = ppropulsionLine->BoundLocation();
                if ( SystemModels::AVX3::RemoteDemandController::LocationIsValid( location ) )
                {
                    SystemModels::AVX3::Source<GearboxState>& gearboxState = remoteDemandController.RemoteGearboxDemand( location );
                    // Careful: We can get this update without ALL Propulsion-Line Sources being Functional.
                    GearboxSTMManager::Update( location, gearboxState.Value( GearboxState::NotFitted ) );
                    }
                }
            }
        }
    }

void RemoteDemandController::HandleAdvancedControlsInputUpdated( SystemModels::AVX3::AdvancedController& advancedController,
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

    // PENDING - TEMPORARY CODE - Listen to whichever AdvancedController updated last!
    // Need a mechanism for deciding which one to listen to, and to handle "transfers" between AdvancedControllers.
    _pactiveAdvancedController = &advancedController;
}

void RemoteDemandController::HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    const auto location = propulsionLine.BoundLocation();
    if ( IsValid( location ) )
    {
        const auto powerMode = propulsionLine.PowerMode().Value( PropulsionLinePowerMode::Invalid );

        if ( auto* pgearboxSTM = GearboxSTMManager::STMAt( location );
             pgearboxSTM != nullptr )
        {
        // Set the Gear Change Wait Time
        if ( Utilities::PropulsionPowerModeControlIsFitted( DEPRECATEDVesselControlParameters::PropulsionType() ) &&
             ( powerMode == PropulsionLinePowerMode::Electric ||
               powerMode == PropulsionLinePowerMode::EngagingElectric ) )
        {
            // For Parallel and External Hybrid vessels, when in Electric mode we need to use the ElectricShaftEngagementWaitTime,
            // not the normal GearChangeWaitTime.
                pgearboxSTM->SetGearChangeWaitTime( DEPRECATEDVesselControlParameters::ElectricShaftEngagementWaitTime() );
        }
        else
        {
            // For all other vessels, including Electric-Only and Series Hybrid vessels, use the normal GearChangeWaitTime.
                pgearboxSTM->SetGearChangeWaitTime( DEPRECATEDVesselControlParameters::GearChangeWaitTime() );
        }

        // Set Backflush availability
            pgearboxSTM->SetBackflushAvailable( propulsionLine.BackflushControlIsAvailableNow( DEPRECATEDVesselControlParameters::PropulsionType() ) );
    }
}
}

void RemoteDemandController::Tick()
{
    // Check for expiries and update the GearboxDemandSTMs, no matter what the
    // Operating Condition to prevent weirdness like being stuck in Requesting Back-flush.
    GearboxSTMManager::CheckExpiry();

    // The Manager itself will know if it is interested in automatic shaft engagement...
    GearboxSTMManager::UpdateAutomaticEngagement();
}

bool RemoteDemandController::UpdateDemandMessageFromControlSetProcessorData( RemotePropulsionDemand& message,
                                                                             const SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                             ControlSetProcessorData::StandardControlSet& standardControlSet,
                                                                             ControlSetProcessorData::ThreeAxisControlSet& threeAxisControlSet,
                                                                             ControlSetProcessorData::TargetedControlSet& targetedControlSet,
                                                                             ControlSetProcessorData::PropulsionLineSummary& propulsionLineSummary )
{
    if ( standardControlSet.IsInControl )
    {
        return StandardControlSetProcessor::UpdateDemandMessage( message, propulsionLine, standardControlSet,
                                                                 propulsionLineSummary );
    }
    else if ( threeAxisControlSet.IsInControl )
    {
        bool inThreeAxisExternal = ( ControlModeManager::ControlMode() == ControlMode::ThreeAxisExternal );
        auto& controlSetInUse = inThreeAxisExternal ? _threeAxisSetupControlInput
                                                    : threeAxisControlSet;

        return ThreeAxisControlSetProcessor::UpdateDemandMessage( message, propulsionLine, controlSetInUse,
                                                                  propulsionLineSummary.NetReverseMoment, _isSingleJetSystem );
    }
    else if ( targetedControlSet.IsInControl )
    {
        return TargetedControlSetProcessor::UpdateDemandMessage( message, propulsionLine, targetedControlSet );
    }
    else
    {
        // Couldn't populate the message
        // No recognised Control Set In Control
        return false;
    }
}

/// Manually control the Remote Demand. Currently only the Gearbox Demand can be controlled.
/// Only obeyed by the VCUControl when 'Overridden'.
/// Only commands to set the Gearbox state to Neutral or Drive are permitted (not Back-flush).
/// The commanded state is passed to the Gearbox Demand State Machine as normal,
/// so commands requiring a disallowed or inhibited transition will not be effected.
///
bool AVX3::RemoteDemandController::HandleRemotePropulsionDemandCommand( const RemotePropulsionDemandParameterPairs& fields,
                                                                        AcknowledgeGroupFunction& ack )
{
    // Only handle the command if we are Overridden but NOT Stopped (while Stopped the PCU should be commanded directly)
    if ( !MembershipManager::IsOverridden() || MembershipManager::IsStopped() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( ( !fields.Location.IsRelevant() ) && ( !fields.Gearbox.IsRelevant() ) )
    {
        // Only handle commands for the Gearbox - location MUST be set
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        const auto location = fields.Location.GetValue();
        if ( IsValid( location ) )
        {
            GearboxState gearboxCommandState = fields.Gearbox.GetValue();

            GearboxSTMManager::Command( location, gearboxCommandState, ack );
            }
        else
        {
            // Invalid Location
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}

void RemoteDemandController::CheckThreeAxisControlSetupCommandState()
{
    bool inThreeAxisExternal = ( ControlModeManager::ControlMode() == ControlMode::ThreeAxisExternal );

    if ( ( inThreeAxisExternal && _threeAxisControlSetupInputExpiry.IsExpired() ) ||
         ( !inThreeAxisExternal && _threeAxisControlSetupInputExpiry.IsRunning() ) )
    {
        ClearAndStopLastThreeAxisControlSetupCommand();
    }
}

bool RemoteDemandController::HandleThreeAxisControlSetupControlInputCommand( const ThreeAxisControlSetupControlInputParameterPairs& fields,
                                                                              AcknowledgeGroupFunction & ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( ControlModeManager::ControlMode() != ControlMode::ThreeAxisExternal )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !IsInRange( fields.Surge.GetValue() ) ||
              !IsInRange( fields.Sway.GetValue() ) ||
              !IsInRange( fields.Yaw.GetValue() ) ||
              !IsInRange( fields.Time.GetValue() ) ||
              ( fields.Time.GetValue() > _ThreeAxisControlSetupInputMaxExpiryTime ) )
    {
        // Not a valid Input or Time too big to be taken seriously.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;

        // Stop and fall back to zero input on invalid value
        ClearAndStopLastThreeAxisControlSetupCommand();
    }
    else
    {
        // Everything is awesome.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        _threeAxisSetupControlInput.Surge = Convert::TypeTo<HJTypes::PercentageBipolar>(fields.Surge.GetValue());
        _threeAxisSetupControlInput.Sway = Convert::TypeTo<HJTypes::PercentageBipolar>(fields.Sway.GetValue());
        _threeAxisSetupControlInput.Yaw = Convert::TypeTo<HJTypes::PercentageBipolar>(fields.Yaw.GetValue());

        // Start command timer.
        static_assert( HJTypes::TimeInterval::Scale == 1000, "Invalid assumption that 'Time, Interval' is effectively in ms" );
        _threeAxisControlSetupInputExpiry.Start( fields.Time.GetValue() );
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

void RemoteDemandController::HandleControlModeSTMStateChanged( ControlModeSTM::State previous, ControlModeSTM::State current )
{
    if ( !ControlModeManager::IsSubstateOfThreeAxisExternal( previous ) &&
         ControlModeManager::IsSubstateOfThreeAxisExternal( current ) )
    {
        // Entered Thrust External Mode.
        // Initialise the commanded inputs and timer
        _threeAxisSetupControlInput.Surge = Convert::IntegerTo<PercentageBipolar>( 0 );
        _threeAxisSetupControlInput.Sway = Convert::IntegerTo<PercentageBipolar>( 0 );
        _threeAxisSetupControlInput.Yaw = Convert::IntegerTo<PercentageBipolar>( 0 );
        _threeAxisControlSetupInputExpiry.Stop();
    }
}

void RemoteDemandController::HandleFiFiThrottleIdleRequested( HamJet::Types::HJTypes::PropulsionLineLocation location )
{
    if ( IsValid( location ) )
    {
        _propulsionLines[location].FiFiThrottle = PercentageUnipolar::Minimum;
    }
}
