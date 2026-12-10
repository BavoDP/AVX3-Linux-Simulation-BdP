/// A static class that provides helper functions for managing the attached DP Interface equipment and
/// sends the DP Control Feedback message.
///

// Includes
#include "DPInterface.h"
#include "Context.h"
#include "EmergencyDisengageMonitor.h"
#include "EngineStateManager.h"
#include "FeedbackManager.h"
#include "GearboxManager.h"
#include "LeadershipManager.h"
#include "OperatingConditionManager.h"
#include "PowertrainOutput.h"
#include "PropulsionOutputController.h"
#include "PropulsionControlAdjustments.h"
#include "RateLimitedSender.h"
#include "SystemModelManager.h"
#include "Utilities.h"

#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Utilities.h"
#include "HamRTime/Utilities/ChangeDetection.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Utilities;


DPPriorityFlags DPInterface::_fittedDPs;
DPPriorityFlags DPInterface::_allowedDPs;
AngleDegreesBipolar DPInterface::_azimuthFeedback;
Signal DPInterface::_magnitudeFeedback;


void DPInterface::Init()
{
    // PENDING: DP: ???
}

bool DPInterface::DPIsAvailable()
{
    // Is *THIS* P-Line Available for DP as far as the Propulsion Controller is concerned?
    // See the PoO Doc - this is everything *EXCEPT* for 'Allowed' and 'Overruled' and whether or not the inputs are in-range (that is for the
    // DPIU to determine WRT its LEDs + 'Available' O/P, and the Propulsion Controller checks it on activation).
    return // Disengage system is inactive
           !EmergencyDisengageMonitor::IsEmergencyDisengageActive() &&
           // Engine is not in Local
           !EngineStateManager::EngineInLocal() &&
           // Gearbox demand and feedback is Drive
           HJTypes::Utilities::GearIsDrive( GearboxManager::Gear() ) &&
           HJTypes::Utilities::GearIsDrive( PowertrainOutput::Controller().PhysicalGearboxOutput() ) &&
           // No gearbox control fault (after redundancies) - NOTE that we don't care about Backflush...
           !GearboxManager::DriveOutputHasFault() &&
           !GearboxManager::NeutralOutputHasFault() &&
           !GearboxManager::GearboxFeedbackHasFault() &&
           // No engine control fault (after redundancies) - NOTE that Electric-Only vessels don't require throttle control...
           !ThrottleManager::ThrottleControlFaultIsPresent() &&
           // No waterjet control fault (after redundancies)
           PropulsionOutputController::HaveJetControl() &&
           JetModelManager::ThrustVectorControlMethodIsAvailable();
           // No direct propulsion interface fault (after redundancies)
           // - This one isn't checked here - it is checked by the DPIU itself for determining its LED state and the 'Available' O/P; and
           // the Propulsion Controller checks it on activation in PropulsionLineModeSTM::Direct1/2/3IsAllowed().
           // - NOTE that ALL we care about for this condition is that we have VALID INPUT DEMANDS from the DPI - NOTHING ELSE!
}

bool DPInterface::DPIsOverridden()
{
    // Is *THIS* P-Line overriding *ALL* of its DPs?
    // See the PoO Doc - this is all of 'Overruled' *EXCEPT* for being overruled by a higher-priority DP (that is for the
    // DPIU to determine WRT its LEDs, and the Propulsion Controller checks it on activation).
    const auto mode = PropulsionOutputController::Mode();
    return (mode == PropulsionLineMode::Local) ||
           (mode == PropulsionLineMode::Backup) ||
           (mode == PropulsionLineMode::Initial) ||
           (PropulsionControlAdjustments::DPOverride() == Discrete::On);
}


void DPInterface::Tick()
{
    if ( !_fittedDPs.IsEmpty() &&
         OperatingConditionManager::IsOperational() &&
         LeadershipManager::IsLeading( Group::PropulsionLine ) )
    {
        static RateLimitedSender sender;
        DirectPropulsionControlFeedback messageToSend;

        // Is *THIS* P-Line Available for DP as far as the Propulsion Controller is concerned?
        // See the PoO Doc - this is everything *EXCEPT* for 'Allowed' and 'Overruled' and whether or not the inputs are in-range (that is for the
        // DPIU to determine WRT its LEDs, and the Propulsion Controller checks it on activation).
        messageToSend.DPIsAvailable = DPIsAvailable();

        // Is *THIS* P-Line overriding *ALL* of its DPs?
        // See the PoO Doc - this is all of 'Overruled' *EXCEPT* for being overruled by a higher-priority DP (that is for the
        // DPIU to determine WRT its LEDs, and the Propulsion Controller checks it on activation).
        messageToSend.DPIsOverridden = DPIsOverridden();

        // Which DPs is the Remote System allowing? This applies across *ALL* P-Lines.
        // See the PoO doc - 'DPx Allowed' Flags come direct from the Remote System - determined by Station In-Control and Autopilot...
        const DPPriorityFlags allowedFlags = _fittedDPs & _allowedDPs;
        messageToSend.DPxIsAllowedFlags = allowedFlags.Value();

        JetModelManager::SRTToPolar( FeedbackManager::ControlSteeringFeedback(), FeedbackManager::ControlReverseFeedback(),
                                     FeedbackManager::ControlJetShaftSpeedFeedback(),
                                     _azimuthFeedback, _magnitudeFeedback, PropulsionControlParameters::DPIMagnitudeLimit() );

        // Feedback the demanded Azimuth when the feedback Magnitude is below the threshold
        if ( IsBelowOrEqual( _magnitudeFeedback, PropulsionControlParameters::DPIMagnitudeThresholdToFeedbackDemandedAzimuth() ) )
        {
            if ( const auto* pdpInterface = PropulsionOutputController::ActiveDPInterface();
                 pdpInterface != nullptr )
            {
                if ( auto azimuthDemand = pdpInterface->AzimuthDemand().Value( AngleDegreesBipolar::Error );
                     IsInRange( azimuthDemand ) )
                {
                    _azimuthFeedback = azimuthDemand;
                }
            }
        }

        messageToSend.Azimuth = _azimuthFeedback;
        messageToSend.Magnitude = _magnitudeFeedback;

        // Detect any changes and send the message...
        {
            static ChangeDetector3<bool, bool, uint8_t> changeDetector;
            static ChangeDetectorWithTolerance<AngleDegreesBipolar> azimuthChanged( AngleDegreesBipolar::NotFitted,
                                                                                    AngleDegreesBipolar::FromConstant( 1 ), IsInRange );
            static ChangeDetectorWithTolerance<Signal> magnitudeChanged( Signal::NotFitted,
                                                                         Signal::FromConstant( 1 ), IsInRange );
            // ALWAYS treat as 'changed' and send at the fast rate if we're in Direct Mode...
            bool changed = ( PropulsionOutputController::Mode() == PropulsionLineMode::Direct );

            changeDetector.DetectChange( changed, messageToSend.DPIsAvailable, messageToSend.DPIsOverridden, messageToSend.DPxIsAllowedFlags );
            azimuthChanged.DetectChange( changed, messageToSend.Azimuth );
            magnitudeChanged.DetectChange( changed, messageToSend.Magnitude );

            if ( sender.Send( &messageToSend, changed ) )
            {
                azimuthChanged.ForceUpdate( messageToSend.Azimuth );
                magnitudeChanged.ForceUpdate( messageToSend.Magnitude );
            }
        }
    }
}

void DPInterface::TickStatus()
{
    if ( !_fittedDPs.IsEmpty() &&
         OperatingConditionManager::IsOperational() &&
         LeadershipManager::IsLeading( Group::PropulsionLine ) )
    {
        static RateLimitedSender inputStatusSender( true );
        static RateLimitedSender outputStatusSender( true );

        static DirectPropulsionControlInputStatus inputStatus;
        static DirectPropulsionControlOutputStatus outputStatus;

        if ( const auto* pthisPLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
             pthisPLine != nullptr )
        {
            bool inputChanged = false;
            bool outputChanged = false;

            inputStatus.Location = Context::PropulsionLineLocation();
            outputStatus.Location = Context::PropulsionLineLocation();

            uint_fast8_t index = 0;
            for ( auto priority : { DirectPropulsionControlPriority::One, DirectPropulsionControlPriority::Two, DirectPropulsionControlPriority::Three } )
            {
                if ( const auto* pdp = pthisPLine->DirectPropulsionController( priority );
                     pdp != nullptr )
                {
                    DetectChange<Discrete>( inputChanged, inputStatus.EnableInput[index], pdp->Enable().Value( Discrete::Error ) );
                    DetectChange<AngleDegreesBipolarShortisher>( inputChanged, inputStatus.AzimuthDemand[index],
                                            Convert::TypeTo<AngleDegreesBipolarShortisher>( pdp->AzimuthDemand().Value( AngleDegreesBipolar::Error ) ),
                                            AngleDegreesBipolarShortisher::FromConstant( 0.5f ), IsInRange );
                    DetectChange<PercentageShortFine>( inputChanged, inputStatus.MagnitudeDemand[index],
                                            Convert::TypeTo<PercentageShortFine>( pdp->MagnitudeDemand().Value( PercentageUnipolar::Error ) ),
                                            PercentageShortFine::FromConstant( 0.5f ), IsInRange );

                    DetectChange<Discrete>( outputChanged, outputStatus.AvailableOutput[index],
                                                pdp->AvailableOutputIsOn().IsDysfunctional() ? Discrete::Error
                                                                                             : pdp->AvailableOutputIsOn().Value( false ) ? Discrete::On
                                                                                                                                         : Discrete::Off );
                    DetectChange<Discrete>( outputChanged, outputStatus.ReadyOutput[index],
                                                pdp->ReadyOutputIsOn().IsDysfunctional() ? Discrete::Error
                                                                                         : pdp->ReadyOutputIsOn().Value( false ) ? Discrete::On
                                                                                                                                 : Discrete::Off );
                    DetectChange<Discrete>( outputChanged, outputStatus.AllowedOutput[index],
                                                pdp->AllowedOutputIsOn().IsDysfunctional() ? Discrete::Error
                                                                                           : pdp->AllowedOutputIsOn().Value( false ) ? Discrete::On
                                                                                                                                     : Discrete::Off );
                }
                else
                {
                    DetectChange<Discrete>( inputChanged, inputStatus.EnableInput[index], Discrete::NotFitted );
                    DetectChange<AngleDegreesBipolarShortisher>( inputChanged, inputStatus.AzimuthDemand[index], AngleDegreesBipolarShortisher::NotFitted );
                    DetectChange<PercentageShortFine>( inputChanged, inputStatus.MagnitudeDemand[index], PercentageShortFine::NotFitted );

                    DetectChange<Discrete>( outputChanged, outputStatus.AvailableOutput[index], Discrete::NotFitted );
                    DetectChange<Discrete>( outputChanged, outputStatus.ReadyOutput[index], Discrete::NotFitted );
                    DetectChange<Discrete>( outputChanged, outputStatus.AllowedOutput[index], Discrete::NotFitted );
                }
                index++;
            }

            DetectChange<AngleDegreesBipolarShortisher>( outputChanged, outputStatus.AzimuthFeedback,
                                                                        Convert::TypeTo<AngleDegreesBipolarShortisher>( _azimuthFeedback ),
                                                                        AngleDegreesBipolarShortisher::FromConstant( 0.5f ), IsInRange );
            DetectChange<PercentageShortFine>( outputChanged, outputStatus.MagnitudeFeedback,
                                                              Convert::TypeTo<PercentageShortFine>( _magnitudeFeedback ),
                                                              PercentageShortFine::FromConstant( 1 ), IsInRange );

            inputStatusSender.Send( &inputStatus, inputChanged );
            outputStatusSender.Send( &outputStatus, outputChanged );
        }
    }
}

void DPInterface::HandleSystemModelUpdated()
{
    // Update the local list of Fitted DPs for this P-Line...
    _fittedDPs.Clear();
    if ( const auto* pthisPLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
         pthisPLine != nullptr )
    {
        if ( pthisPLine->DirectPropulsionController( DirectPropulsionControlPriority::One ) != nullptr )
        {
            _fittedDPs.Add( DirectPropulsionControlPriority::One );
            if ( pthisPLine->DirectPropulsionController( DirectPropulsionControlPriority::Two ) != nullptr )
            {
                _fittedDPs.Add( DirectPropulsionControlPriority::Two );
                if ( pthisPLine->DirectPropulsionController( DirectPropulsionControlPriority::Three ) != nullptr )
                {
                    _fittedDPs.Add( DirectPropulsionControlPriority::Three );
                }
            }
        }
    }
    _allowedDPs.Clear();
}

void DPInterface::HandleDPxIsAllowedFlagsUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // NOTE that for PCU Updates this will always come from our Remote Leader (thanks to the "Pull Trigger" conditioning in PropulsionLineSourceManager).
    // CCU is a bit murkier...

    // If the Source is bung OR expired - allow ALL Fitted DPs...
    // Expiry basically means we have lost our Remote System altogether and we want to be as permissive as possible with DP.
    _allowedDPs = DPPriorityFlags{ remoteController.DPxIsAllowedFlags().Value( _fittedDPs.Value() ) };
}
