// Manages the Demand State-Machines for ALL of the Propulsion-Lines in the Vessel whilst providing a generic control interface
//

#include "GearboxSTMManager.h"
#include "SystemModelManager.h"
#include "Transfer.h"
#include "VesselControlParameters.h"
#include "HJTypes/Utilities.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Protocols::NMEA2000Protocol;
using namespace HamJet::Models;
using namespace HamJet::Models::SystemModels::AVX3;


namespace
{
    // PENDING: can be replaced by HamJet::Data::Utilities::SubtractWithClamp if/when we have one
    template<typename HJT>
    HJT LowThreshold( HJT baseValue )
    {
        static constexpr HJT Hysteresis{ HJT::FromConstant( 2.5 ) };
        if ( baseValue < ( HJT::Minimum + Hysteresis ) )
        {
            return HJT::Minimum;
        }
        return baseValue - Hysteresis;
    }

}
// Anonymous namespace


namespace AVX3
{
    void GearboxSTMManager::HandleNewParametersLoaded()
    {
        static_assert( TimeInterval::Scale == 1000,
                       "Assuming ms resolution for TimeInterval" );

        // We only need ONE of these to be in-range to support Auto-Engagement
        _parametersAllowAutoEngagement = IsInRange( DEPRECATEDVesselControlParameters::AutoDriveReverseDuctThreshold() ) ||
                                         IsInRange( DEPRECATEDVesselControlParameters::AutoDriveThrottleThreshold() );
    }

    void GearboxSTMManager::ClearSTMs()
    {
        // Clear all existing STMs
        for ( auto& stateMachine : _gearboxDemandStateMachines )
        {
            stateMachine.Destroy();
        }
        _hasAutomaticShaftEngagement = false;
    }

    GenericGearboxDemandSTM* GearboxSTMManager::CreateSTM( PropulsionLineLocation location, bool shaftEngagementIsAutomatic )
    {
        if ( shaftEngagementIsAutomatic )
        {
            _gearboxDemandStateMachines[location].Make<AutomaticGearboxDemandSTM>();
            // We have at least ONE - make sure we handle it properly (no shortcuts for us!)...
            _hasAutomaticShaftEngagement = true;
            HamJet::RTE::Diagnostics::Debug::WriteLineIf( !_parametersAllowAutoEngagement, "GearboxSTMManager Parameters do NOT allow Automatic Gearboxes!");
        }
        else
        {
            _gearboxDemandStateMachines[location].Make<GearboxDemandSTM>();
        }
        auto* presult = STMAt( location );
        if ( nullptr != presult )
        {
            // Apply the same "Gear-Change Wait" and "Disengage Delay" times apply to *ALL* P-lines, however only those with
            // Automatic Gearbox Demand control will actually use the "Disengage Delay"...
            // NOTE also that individual P-Lines can have the Gear-Change Wait Time re-configured on-the-fly (e.g. when required
            // for Electric Shaft Engagement/Disengagement).
            presult->SetLocation( location );
            presult->SetGearChangeWaitTime( DEPRECATEDVesselControlParameters::GearChangeWaitTime() );
            presult->SetDisengageDelayTime( DEPRECATEDVesselControlParameters::AutomaticShaftDisengagementDelay() );
        }
        return presult;
    }

    GenericGearboxDemandSTM* GearboxSTMManager::STMAt( PropulsionLineLocation location )
    {
        return _gearboxDemandStateMachines[location].Exists() ? &_gearboxDemandStateMachines[location].Get() : nullptr;
    }

    void GearboxSTMManager::CheckExpiry()
    {
        // Check for expiries and update the GearboxDemandSTM, no matter what the
        // Operating Condition to prevent weirdness like being stuck in Requesting Back-flush.
        for ( auto& stateMachine : _gearboxDemandStateMachines )
        {
            if ( stateMachine.Exists() )
            {
                stateMachine.Get().CheckExpiry();
            }
        }
    }


    void GearboxSTMManager::Update( PropulsionLineLocation location, GearboxState gearboxFeedbackState,
                                    bool forceNeutral, bool allowForceUnknown )
    {
        if ( _gearboxDemandStateMachines[location].Exists() )
        {
            _gearboxDemandStateMachines[location].Get().Update( gearboxFeedbackState, forceNeutral, allowForceUnknown );
        }
    }

    void GearboxSTMManager::Update( PropulsionLineLocation location, GearboxState gearboxOutputState,
                                    bool propulsionLineNotUnderControl )
    {
        if ( _gearboxDemandStateMachines[location].Exists() )
        {
            _gearboxDemandStateMachines[location].Get().Update( gearboxOutputState, propulsionLineNotUnderControl );
        }
    }

    void GearboxSTMManager::Update( PropulsionLineLocation location, GearboxState gearboxDemandState )
    {
        if ( _gearboxDemandStateMachines[location].Exists() )
        {
            _gearboxDemandStateMachines[location].Get().Update( gearboxDemandState );
        }
    }

    bool GearboxSTMManager::AutomaticShaftEngagementEnabled()
    {
        if ( !_hasAutomaticShaftEngagement )
        {
            return false;
        }

        return _gearboxDemandStateMachines.Any( [] (const GearboxDemandSTMBuilder& builder) { return builder.Exists() && builder.Get().AutoEngageEnabled(); } );
    }

    void GearboxSTMManager::UpdateAutomaticEngagement()
    {
        // If *NONE* of the Gearbox Demand STMs are Automatic ones then we can skip this bit altogether - go home early!
        if ( !_hasAutomaticShaftEngagement )
        {
            return;
        }

        // Note: If pcontrolSetInControl or ParentOperatingPosition() is nullptr
        //       then we default to disable Auto-Engagement and forcing Neutral.
        const auto* pcontrolSetInControl = Transfer::ControlSetInControl();
        const bool controlSetIsStandardForwardFacing = ( ( pcontrolSetInControl != nullptr ) &&
                                                         ( pcontrolSetInControl->Type() == HJTypes::ControlSetType::Standard ) &&
                                                         ( pcontrolSetInControl->ParentOperatingPosition() != nullptr ) &&
                                                         ( !pcontrolSetInControl->ParentOperatingPosition()->IsAftFacing() ) );

        // To enable Auto Engagement:
        //  - Parameters must support it (thresholds are in range), AND
        //  - Must be In-Control at a forward facing standard control set, AND
        //  - No P-Line in FiFi Activated, AND
        //  - At least ONE P-Line has full-control for thrust: Normal JetRole, in Remote, Not in Engine Local, Hydraulic Power Is Present and In Drive.
        bool disableAutoEngagement = ( !_parametersAllowAutoEngagement || !controlSetIsStandardForwardFacing );

        // To trigger auto engage, the full control available p-line's throttle output must be at or above the Threshold(s) for the required time.
        // If autoEngage is 'true' we will trigger auto-engage - if it is 'false' we will trigger auto-DISengage.
        // NOTE that disable auto engagement will trigger auto-disengage.
        bool autoEngage = !disableAutoEngagement;
        if ( !disableAutoEngagement )
        {
            // Not disabled by the parameter or the control set. Keep looking.

            System::PropulsionLineSpecific<bool> propulsionLineHasFullControl( false );
            bool fifiIsActivated = false;
            for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
            {
                const auto& propulsionLine = iterator.Item();
                if ( ( propulsionLine.FFSController() != nullptr ) &&
                     HJTypes::Utilities::JETfighterIsActivated( propulsionLine.FFSController()->State().Value( JETfighterState::Unknown ) ) )
                {
                    // If any P-Line is in FiFi Activated, disable auto engagement. Look no further.
                    fifiIsActivated = true;
                    break;
                }

                const auto location = propulsionLine.BoundLocation();
                auto* ppropulsionController = propulsionLine.PropulsionOutputController();
                const auto* pengine = propulsionLine.Engine();

                // Note we want both shaft engagement Output and Feedback to be in Drive to consider a p-line 'In Drive' -
                // to engage only when feedback indicates fully in Drive, and disengage as soon as the output is not Drive.
                if ( autoEngage && IsValid( location ) )
                {
                    auto& hasFullControl = propulsionLineHasFullControl[location];
                    hasFullControl = ( propulsionLine.Role() == JetRole::Normal ) &&
                                     propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Remote ) &&
                                     ( ppropulsionController != nullptr ) &&
                                     ppropulsionController->ShaftEngagementOutput().Equals( GearboxState::Drive ) &&
                                     propulsionLine.ControlShaftEngagementFeedback().Equals( GearboxState::Drive ) &&
                                     ppropulsionController->HydraulicPowerIsPresent().Equals( true ) &&
                                     // Engine is not in local if fitted
                                     ( ( pengine == nullptr ) || pengine->InLocal().Equals( false ) );

                    if ( hasFullControl )
                    {
                        // NOTE: This and the Reverse Duct check could be reduced to a template which wouldn't save any code size, but would aid readability.
                        // It needs a template rather than a function as they use different HJTypes...
                        // Check throttle threshold (if enabled)
                        if ( const auto threshold = DEPRECATEDVesselControlParameters::AutoDriveThrottleThreshold();
                             IsInRange( threshold ) )
                        {
                            if ( const auto throttle = ppropulsionController->ControlResponseLinearThrottleOutput().Value( PercentageShortFine::Error );
                                 !IsInRange( throttle ) || ( throttle < LowThreshold( threshold ) ) )
                            {
                                // Below the LOW Threshold - ALWAYS results in disengagement
                                autoEngage = false;
                            }
                            else if ( ( throttle < threshold ) && !_autoEngagementTimer.IsExpired() )
                            {
                                // Between HIGH and LOW Thresholds AND the Timer has NOT expired (i.e. we are NOT engaged) - Results in disengagement
                                autoEngage = false;
                            }
                            else
                            {
                                // Do nothing - we're either at or above the HIGH Threshold OR we're above the LOW Threshold and already engaged
                                // - leave autoEngage defaulted to true
                            }
                        }

                        // Check reverse duct threshold if not already set to false from above
                        if ( autoEngage )
                        {
                            if ( const auto threshold = DEPRECATEDVesselControlParameters::AutoDriveReverseDuctThreshold();
                                 IsInRange( threshold ) )
                            {
                                if ( const auto reverse = ppropulsionController->ControlResponseReverseOutput().Value( PercentageBipolarShortish::Error );
                                     !IsInRange( reverse ) || ( reverse < LowThreshold( threshold ) ) )
                                {
                                    // Below the LOW Threshold - ALWAYS results in disengagement
                                    autoEngage = false;
                                }
                                else if ( ( reverse < threshold ) && !_autoEngagementTimer.IsExpired() )
                                {
                                    // Between HIGH and LOW Thresholds AND the Timer has NOT expired (i.e. we are NOT engaged) - Results in disengagement
                                    autoEngage = false;
                                }
                                else
                                {
                                    // Do nothing - we're either at or above the HIGH Threshold OR we're above the LOW Threshold and already engaged
                                    // - leave autoEngage defaulted to true
                                }
                            }
                            else
                            {
                                // Threshold is 'Not Fitted' (the *CODE* default - Parameter allowable range is 85-100% at time of writing
                                // with NO allowed Enums).
                                // Theoretically this will never happen - but we'll make the effect obvious...
                                autoEngage = false;
                            }
                        }
                    }
                }
            }

            disableAutoEngagement = fifiIsActivated || propulsionLineHasFullControl.All( []( const bool& hasFullControl ){ return !hasFullControl; } );
            autoEngage = !disableAutoEngagement && autoEngage;
        }

        if ( autoEngage )
        {
            // If the timeout is not usable or 'NotFitted', starting with zero will auto-engage immediately
            _autoEngagementTimer.StartIfNotAlreadyRunning( IsInRange( DEPRECATEDVesselControlParameters::AutomaticShaftEngagementTimeout() )
                                                                ? static_cast<uint32_t>( DEPRECATEDVesselControlParameters::AutomaticShaftEngagementTimeout() )
                                                                : 0uL );
            // Use the bool value just to completely rule out the Timer expiring while we're looping through the state machines...
            autoEngage = _autoEngagementTimer.IsExpired();
        }
        else
        {
            if ( !_autoEngagementTimer.IsExpired() )
            {
                // Only stop the Timer if we haven't yet reached the auto-disengagement threshold.
                // Once it's expired we actually leave it there until ONE of the Boost Jets has gone to N or Nauto.
                // That way if the Levers get dropped and then put back up again quickly we don't need to wait
                // for the Timer to re-expire. See http://hamctl/trac/ticket/9205#comment:6.
                _autoEngagementTimer.Stop();
            }
        }

        for ( auto& stateMachine : _gearboxDemandStateMachines )
        {
            if ( stateMachine.Exists() )
            {
                // If autoEngage is 'true' we will trigger auto-engagement - if it is 'false' we will trigger auto-DISengagement.
                // If disableAutoEngagement is 'true', automatic gearboxes will be forced Neutral
                stateMachine.Get().SetAutoEngage( autoEngage, disableAutoEngagement );
            }
        }
    }


    void GearboxSTMManager::Command( PropulsionLineLocation location,
                                     GearboxState gearboxCommandState,
                                     AcknowledgeGroupFunction& ack )
    {
        if ( _gearboxDemandStateMachines[location].Exists() )
        {
            _gearboxDemandStateMachines[location].Get().Command( gearboxCommandState, ack );
        }
    }

    void GearboxSTMManager::HandleStateChanged( BaseAutomaticGearboxDemandSTM::State previous, BaseAutomaticGearboxDemandSTM::State current )
    {
        // Stop the Auto-engagement Timer if:
        // we have entered "Demand Neutral" (which ALWAYS goes through `RequestingNeutral`) OR
        // if we've achieved Neutral-Auto from Drive-Auto.
        // That way if the Levers get dropped and then put back up again quickly we don't need to wait
        // for the Timer to re-expire. See http://hamctl/trac/ticket/9205#comment:6.
        // AND
        // There is not a current manual gearbox transition active

        bool enteredNeutralSubstate = ( ( BaseAutomaticGearboxDemandSTM::State::RequestingNeutral == current ) ||
                                        ( ( BaseAutomaticGearboxDemandSTM::State::RequestingNeutralAutoFromDriveAuto == previous ) &&
                                          ( BaseAutomaticGearboxDemandSTM::State::AchievedNeutralAuto == current ) ) );

        // An automatic gearbox has started transitioning from DriveAuto to Neutral
        bool disengagementInProgress = ( ( BaseAutomaticGearboxDemandSTM::State::RequestingNeutral == current ) &&
                                         ( ( BaseAutomaticGearboxDemandSTM::State::AchievedDriveAuto == previous ) ||
                                           ( BaseAutomaticGearboxDemandSTM::State::RequestingDriveAuto == previous ) ) );

        // An automatic gearbox has started transitioning to Requesting Neutral Auto back from Neutral
        disengagementInProgress = disengagementInProgress ||
                                  ( ( BaseAutomaticGearboxDemandSTM::State::RequestingNeutralAuto == current ) &&
                                    ( BaseAutomaticGearboxDemandSTM::State::RequestingNeutral == previous ) );

        if ( enteredNeutralSubstate && !disengagementInProgress )
        {
            _autoEngagementTimer.Stop();
        }
    }

}
// namespace AVX3
