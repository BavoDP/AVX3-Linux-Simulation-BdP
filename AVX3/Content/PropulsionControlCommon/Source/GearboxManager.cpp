/// GearboxManager.
///
/// Static class for controlling the Gearbox.
/// This class exists as we can not make the Gearbox and BaseGearboxSTM
/// classes static due to virtual functions.
/// This class creates an instance of a Gearbox and provides static
/// functions to control the Gearbox.
///

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJHAL/HAL.h"
#include "HJTypes/Utilities.h"
#include "HJNetworkComms/NetworkService.h"

#include "Context.h"
#include "EngineStateManager.h"
#include "GearboxManager.h"
#include "PowertrainOutput.h"
#include "InterlockOverrideMonitor.h"
#include "LeadershipManager.h"
#include "MuxManager.h"
#include "OperatingConditionManager.h"
#include "PropulsionControlParameters.h"
#include "PropulsionOutputController.h"
#include "ThrottleManager.h"
#include "ShaftBrakeManager.h"
#include "FFSController.h"
#include "Utilities.h"
#include "DIO.h"


using AVX3::GearboxManager;

using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
GearboxSTM GearboxManager::_gearbox;

GearboxManager::RPMGetter* GearboxManager::_pengineRPMGetter;
JetShaftRPM GearboxManager::_jetShaftRPM = JetShaftRPM{ RPM::NotFitted };
JetShaftRPMBipolar GearboxManager::_electricMachineRPM = JetShaftRPMBipolar{ RPMBipolar::NotFitted };

// Constant data

// Local Functions

// Class Implementation

void GearboxManager::Init( RPMGetter& engineRPMGetter )
{
    // RELEASE1: NCF: Not implementing:
    //   * Any RPM shift inhibit

    _pengineRPMGetter = &engineRPMGetter;

    // Reset the leaky buckets
    _gearboxFeedbackFault.Reset();

    // Reset the Auxiliary Clutch
    _auxiliaryClutch.Reset();

    _gearbox.Start();
}

const char* GearboxManager::ParametersAreSupported( const GearboxManagerParameterData& parameters,
                                                    const GearboxManagerConfigurationData& configuration )
{
    if ( IsInRange( parameters.RemoteDriveIdleThrottleJack ) &&
         IsInRange( parameters.ThrottleOutputDisengageLimit ) &&
         ( parameters.RemoteDriveIdleThrottleJack > parameters.ThrottleOutputDisengageLimit ) )
    {
        return "Gearbox Manager: Cannot have the 'Remote Drive Idle Throttle Jack' greater than the 'Throttle Output Disengage Limit'";
    }

    if ( configuration.InputShaftIsCoupledToElectricMachine )
    {
        // There is some Propulsion-Control code that already supports an Electric Machine coupled to the Jet Shaft via a Gearbox's main Input Shaft,
        // but there are some missing details here (this class assumes the Input Shaft RPM is always driven by the Throttle Manager's Throttle, i.e. a Diesel),
        // and this is not yet a supported configuration.
        return "Gearbox Manager: Electric Machine Coupling via Gearbox is unsupported in this Package.";
    }
    return nullptr;
}

void GearboxManager::HandleDIOConfigurationUpdated()
{
    // The V2 Gearbox Actuator depends on the DIO Configuration, while the V1 only depends on Parameters.
    // The V1 does still have DIO present, just not for Gearbox Outputs, so as the DIO Configuration
    // happens after HandleNewParametersLoaded, we can hook the update of the GearboxSTM to this handler.
    _gearbox.SetBackflushIsFitted( DIO::OutputIsFitted( OutputFunction::BackflushGearboxSolenoid ) );

    // Clear the High/Low Ratio Control back to "Not Fitted"
    _highRatioControl.Reset();
    _highRatioSelect = Discrete::NotFitted;
    _highRatioControlFaultIsPresent = false;
    _highRatioControlFaultTimer.Stop();
    // Now see if it is fitted...
    if ( DIO::OutputIsFitted( OutputFunction::HighRatioGearbox ) || DIO::OutputIsFitted( OutputFunction::LowRatioGearbox ) )
    {
        // Default to Low Ratio. This also indicates High/Low ratio select is fitted!
        _highRatioSelect = Discrete::Off;
        // Output stays as "NotFitted" until the first time we set it...
        // Feedback stays as "NotFitted" until the first time we read it...
    }
}

void GearboxManager::HandleElectricMachineFeedbackUpdated( SystemModels::AVX3::ElectricMachineInterface& owner,
                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( eventFlags.LatchedSourceUpdated )
    {
        _electricMachineRPM = JetShaftRPMBipolar{ owner.RPMFeedback().Value( RPMBipolar::Error ) };
    }
}

void GearboxManager::HandleJetControlSteeringFeedbackUpdated( SystemModels::AVX3::JetSteering& owner,
                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( eventFlags.LatchedSourceUpdated )
    {
        _jetShaftRPM = JetShaftRPM{ owner.ShaftSpeed().Value( RPM::Error ) };
    }
}

void GearboxManager::HandleControlGearboxFeedbackUpdated( SystemModels::AVX3::Gearbox& gearbox,
                                                          const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Synchronise the GearboxSTM with the Node that's Leading OR that actually has the Mux! (Mux should follow P-Line Leadership)
    // This way if we're in an unresolvable Active-Standdown situation the PCU/CCU without the Mux (and therefore without actual Gearbox control)
    // will synchronise itself.
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( gearbox.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }
    // Only interested in Updates (ignore Expiries)
    if ( eventFlags.LatchedSourceUpdated && PropulsionControlParameters::GearboxInterfaceIsFitted() &&
         ( !LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) || !MuxManager::HaveMux() ) )
    {
        Synchronise( gearbox.ControlGearboxFeedback().Value( GearboxState::Unknown ) );
    }
}

void GearboxManager::Tick()
{
    if ( _backflushKickOutTimer.IsExpired() )
    {
        _gearbox.WantNeutral();
        // This could be (and is) ShiftInhibited if necessary - which may result in us being in backflush
        // for longer that the KickOut time, but the shift inhibits take precedence.
        //
        // Let the HandleStateChanged function stop the timer so we keep wanting Neutral until it does, which
        // will be when the shift inhibit goes away
    }
}

void GearboxManager::HandlePowertrainOutputUpdated( const SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( propulsionOutputController.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }
    if ( PropulsionControlParameters::GearboxInterfaceIsFitted() )
    {
        bool gearboxControlAvailable = !EngineStateManager::EngineInLocal() ||
                                       ( PropulsionOutputController::Mode() == PropulsionLineMode::Remote &&
                                         PropulsionControlParameters::RemoteGearboxControlAvailableWhileEngineInLocal() ) ||
                                       ( PropulsionOutputController::Mode() == PropulsionLineMode::Backup &&
                                         PropulsionControlParameters::BackupGearboxControlAvailableWhileEngineInLocal() ) ||
                                       ( PropulsionOutputController::Mode() == PropulsionLineMode::Local &&
                                         PropulsionControlParameters::LocalGearboxControlAvailableWhileEngineInLocal() );
        if ( gearboxControlAvailable )
        {
            GearboxManager::UpdateStateMachine( propulsionOutputController.PhysicalGearboxOutput().Value( HJTypes::GearboxState::Unknown ) );

            // The Aux Clutch is subject to the same Engine In Local constraints as the main clutch.

            // Fail set on loss of Source (may also be told to fail set deliberately via Not Fitted).
            if ( auto newAuxiliaryOutput = propulsionOutputController.AuxiliaryClutchOutput().Value( HJTypes::Discrete::NotFitted );
                 newAuxiliaryOutput != _auxiliaryClutch.Output )
            {
                if ( !AuxiliaryShiftInhibited( newAuxiliaryOutput ) )
                {
                    // Auxiliary output has changed, and it isn't shift inhibited
                    _auxiliaryClutch.Output = newAuxiliaryOutput;
                    _auxiliaryClutch.AchievedOutput = false;
                }
                else
                {
                    _auxiliaryClutch.ShiftInhibitCount++;

                }
            }
        }
    }
}

void GearboxManager::HandleStateChanged( BaseGearboxSTM::State previous, BaseGearboxSTM::State current )
{
    // Do NOT call UpdateOutputs here, as one of the triggers for this function to be called is UpdateFeedback,
    // which is itself called in UpdateHardware. So we can just wait for the next UpdateHardware tick in the worst case,
    // or the very next function in the best case, rather than potentially running UpdateOutputs twice.
    // This is a performance issue as UpdateOutputs involves blocking writes to the GPIODriver over I2C.
    // http://hamctl/trac/ticket/7474

    if ( current == BaseGearboxSTM::State::Backflush )
    {
        _backflushErrorTimer.Start( _BackflushErrorTime );
        _backflushKickOutTimer.Start( _BackflushKickOutTime );
    }
    else
    {
        _backflushErrorTimer.Stop();
        _backflushKickOutTimer.Stop();
    }
}

void GearboxManager::UpdateStateMachine( GearboxState output )
{
    switch ( output )
    {
        case GearboxState::Backflush:
            _gearbox.WantBackflush();
            break;
        case GearboxState::AutoDrive:
        case GearboxState::Drive:
            // Cancel any Auto-modes if we're actively in Fi-Fi
            _isInAutomaticMode = !FFSController::IsActive() && ( output == GearboxState::AutoDrive );
            _autoShaftDisengageDelayTimer.Stop();
            _gearbox.WantDrive();
            break;
        case GearboxState::AutoNeutral:
        case GearboxState::Neutral:
            // Cancel any Auto-modes if we're actively in Fi-Fi
            _isInAutomaticMode = !FFSController::IsActive() && ( output == GearboxState::AutoNeutral );
            if ( !DelayBeforeNeutral() )
            {
                // Either there is no delay, or it has expired
                _gearbox.WantNeutral();
            }
            break;
        case GearboxState::Unknown:
        case GearboxState::NotFitted:
            // PENDING: NCF: This should create an Error() which in backflush
            //               should kick us to neutral and zero the throttles
        default:
            _autoShaftDisengageDelayTimer.Stop();
            break;
    }
}

bool GearboxManager::DelayBeforeNeutral()
{
    static_assert( TimeInterval::Scale == 1000,
                   "Assuming ms resolution for TimeInterval" );

    const auto currentGear = Gear();

    if ( ( PropulsionOutputController::Mode() != PropulsionLineMode::Remote ) ||
         ( ( currentGear != GearboxState::Drive ) && ( currentGear != GearboxState::AutoDrive ) ) )
    {
        // Not in Remote OR shaft not engaged in Drive - so no need to delay
        return false;
    }
    else
    {
        // We are in Remote; with shaft engaged in Drive; and we ALWAYS have an in-range delay - use it (NOTE that it may well be '0')
        _autoShaftDisengageDelayTimer.StartIfNotAlreadyRunning( static_cast<uint32_t>( PropulsionControlParameters::AutomaticShaftDisengagementDelay() ) );
        return !_autoShaftDisengageDelayTimer.IsExpired();
    }
}

void GearboxManager::UpdateHardware()
{
    // Only update Hardware if Operational or Non-Participating (for Jet-Setup)
    if ( ( OperatingConditionManager::IsOperational() ) ||
         ( OperatingConditionManager::OperatingCondition() == OperatingCondition::NonParticipating ) )
    {
        UpdateFeedback();

        UpdateOutputs();
    }
}

void GearboxManager::UpdateFeedback()
{
    const GearboxState priorFeedback = _gearbox.Feedback();

    const BaseGearboxSTM::State gearboxState = _gearbox.GetState();

    bool gearboxFeedbackFault = false;

    bool driveFeedbackIsFitted = false;
    bool driveFeedback = false;
    if ( const auto drive = DIO::ReadInput( InputFunction::DriveGearboxFeedback );
         IsFitted( drive ) )
    {
        driveFeedbackIsFitted = true;
        driveFeedback = ( drive == Discrete::On );
        gearboxFeedbackFault = gearboxFeedbackFault || IsError( drive );
    }

    bool neutralFeedbackIsFitted = false;
    bool neutralFeedback = false;
    if ( const auto neutral = DIO::ReadInput( InputFunction::NeutralGearboxFeedback );
         IsFitted( neutral ) )
    {
        neutralFeedbackIsFitted = true;
        neutralFeedback = ( neutral == Discrete::On );
        gearboxFeedbackFault = gearboxFeedbackFault || IsError( neutral );
    }

    bool backflushFeedbackIsFitted = false;
    bool backflushFeedback = false;
    if ( const auto backflush = DIO::ReadInput( InputFunction::BackflushGearboxFeedback );
         IsFitted( backflush ) )
    {
        backflushFeedbackIsFitted = true;
        backflushFeedback = ( backflush == Discrete::On );
        gearboxFeedbackFault = gearboxFeedbackFault || IsError( backflush );
    }

    // We detect uncommanded gear changes when the Gearbox STM has achieved a particular state,
    // but then the feedback is no longer consistent with that state.
    _feedbackDoesntMatchGearboxSTMState = false;

    _gearboxFeedbackFault.Update( gearboxFeedbackFault );

    if ( gearboxFeedbackFault )
    {
        // We have gearbox feedback fitted, but we couldn't read it
        // Just leave the gearbox state as is
        // PENDING - we could fall back to simulated feedback here, but that would mean
        //           requiring the Simulated Engage/Disengage parameters always to be set
    }
    else if ( ( !driveFeedbackIsFitted && !neutralFeedbackIsFitted && !backflushFeedbackIsFitted ) )
    {
        // No Feedback, OR we have feedback but it can't be read: we will simulate it
        if ( _gearbox.SimulatedFeedbackTimerExpired() )
        {
            switch ( _gearbox.GetState() )
            {
            case BaseGearboxSTM::State::EngagingBackflush:
            case BaseGearboxSTM::State::Backflush:
                _gearbox.SetFeedback( GearboxState::Backflush );
                break;
            case BaseGearboxSTM::State::EngagingDrive:
            case BaseGearboxSTM::State::Drive:
                _gearbox.SetFeedback( GearboxState::Drive );
                break;
            case BaseGearboxSTM::State::DisengagingBackflush:
            case BaseGearboxSTM::State::DisengagingDrive:
            case BaseGearboxSTM::State::CancellingDriveEngagement:
            case BaseGearboxSTM::State::CancellingBackflushEngagement:
            case BaseGearboxSTM::State::Neutral:
                _gearbox.SetFeedback( GearboxState::Neutral );
                break;
            case BaseGearboxSTM::State::Unknown:
                // Startup - transition from Unknown to Neutral, if !ShiftInhibited
                // This is shown on the MagicDraw diagram, but is not implemented by CodeGen, because it's not an event, so we do it here
                if ( !ShiftInhibited( GearboxState::Neutral ) )
                {
                    _gearbox.SetFeedback( GearboxState::Neutral );
                }
                break;
            default:
                // No other simulated events required for other states
                break;
            }
        }
    }
    else if ( driveFeedbackIsFitted && !neutralFeedbackIsFitted && !backflushFeedbackIsFitted )
    {
        // Drive Feedback Only:
        if ( driveFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Drive );

            if ( ( gearboxState == BaseGearboxSTM::State::Neutral ) || ( gearboxState == BaseGearboxSTM::State::Backflush ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else
        {
            switch ( gearboxState )
            {
            case BaseGearboxSTM::State::EngagingBackflush:
            case BaseGearboxSTM::State::Backflush:
                _gearbox.SetFeedback( GearboxState::Backflush );
                break;
            case BaseGearboxSTM::State::Drive:
                // Keep gearbox state as it is, but flag an uncommanded change
                _feedbackDoesntMatchGearboxSTMState = true;
                break;
            case BaseGearboxSTM::State::EngagingDrive:
                // Keep gearbox state as it is
                break;
            default:
                _gearbox.SetFeedback( GearboxState::Neutral );
                break;
            }
        }
    }
    else if ( !driveFeedbackIsFitted && neutralFeedbackIsFitted &&  !backflushFeedbackIsFitted )
    {
        // Neutral Feedback Only:
        if ( neutralFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Neutral );

            if ( ( gearboxState == BaseGearboxSTM::State::Drive ) || ( gearboxState == BaseGearboxSTM::State::Backflush ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else
        {
            switch ( gearboxState )
            {
                case BaseGearboxSTM::State::EngagingBackflush:
                case BaseGearboxSTM::State::Backflush:
                    _gearbox.SetFeedback( GearboxState::Backflush );
                    break;
                case BaseGearboxSTM::State::EngagingDrive:
                case BaseGearboxSTM::State::Drive:
                    _gearbox.SetFeedback( GearboxState::Drive );
                    break;
                case BaseGearboxSTM::State::Neutral:
                    // Keep gearbox state as it is, but flag an uncommanded change
                    _feedbackDoesntMatchGearboxSTMState = true;
                    break;
                default:
                    // Keep gearbox state as it is
                    break;
            }
        }
    }
    else if ( !driveFeedbackIsFitted && !neutralFeedbackIsFitted && backflushFeedbackIsFitted )
    {
        // Backflush Feedback Only:
        if ( backflushFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Backflush );

            if ( ( gearboxState == BaseGearboxSTM::State::Drive ) || ( gearboxState == BaseGearboxSTM::State::Neutral ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else
        {
            switch ( gearboxState )
            {
            case BaseGearboxSTM::State::Backflush:
                // Keep gearbox state as it is, but flag an uncommanded change
                _feedbackDoesntMatchGearboxSTMState = true;
                break;
            case BaseGearboxSTM::State::EngagingBackflush:
                // Keep gearbox state as it is
                break;
            case BaseGearboxSTM::State::EngagingDrive:
            case BaseGearboxSTM::State::Drive:
                _gearbox.SetFeedback( GearboxState::Drive );
                break;
            default:
                _gearbox.SetFeedback( GearboxState::Neutral );
                break;
            }
        }
    }
    else if ( driveFeedbackIsFitted && neutralFeedbackIsFitted && !backflushFeedbackIsFitted )
    {
        // Drive and Neutral Feedback:
        if ( neutralFeedback && driveFeedback )
        {
            // Something isn't right if both feedbacks are true
        }
        else if ( neutralFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Neutral );

            if ( ( gearboxState == BaseGearboxSTM::State::Drive ) || ( gearboxState == BaseGearboxSTM::State::Backflush ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else if ( driveFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Drive );

            if ( ( gearboxState == BaseGearboxSTM::State::Neutral ) || ( gearboxState == BaseGearboxSTM::State::Backflush ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else
        {
            switch ( gearboxState )
            {
            case BaseGearboxSTM::State::EngagingBackflush:
            case BaseGearboxSTM::State::Backflush:
                _gearbox.SetFeedback( GearboxState::Backflush );
                break;
            case BaseGearboxSTM::State::Neutral:
            case BaseGearboxSTM::State::Drive:
                // Keep gearbox state as it is, but flag an uncommanded change
                _feedbackDoesntMatchGearboxSTMState = true;
                break;
            default:
                // Keep gearbox state as it is
                break;
            }
        }
    }
    else if ( driveFeedbackIsFitted && !neutralFeedbackIsFitted && backflushFeedbackIsFitted )
    {
        // Drive and Backflush Feedback:
        if ( driveFeedback && backflushFeedback )
        {
            // Something isn't right if both feedbacks are true
        }
        else if ( driveFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Drive );

            if ( ( gearboxState == BaseGearboxSTM::State::Neutral ) || ( gearboxState == BaseGearboxSTM::State::Backflush ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else if ( backflushFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Backflush );

            if ( ( gearboxState == BaseGearboxSTM::State::Neutral ) || ( gearboxState == BaseGearboxSTM::State::Drive ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else
        {
            switch ( gearboxState )
            {
            case BaseGearboxSTM::State::Backflush:
            case BaseGearboxSTM::State::Drive:
                // Keep gearbox state as it is, but flag an uncommanded change
                _feedbackDoesntMatchGearboxSTMState = true;
                break;
            case BaseGearboxSTM::State::EngagingBackflush:
            case BaseGearboxSTM::State::EngagingDrive:
                // Keep gearbox state as it is
                break;
            default:
                _gearbox.SetFeedback( GearboxState::Neutral );
                break;
            }
        }
    }
    else if ( !driveFeedbackIsFitted && neutralFeedbackIsFitted && backflushFeedbackIsFitted )
    {
        // Neutral and Backflush Feedback:
        if ( neutralFeedback && backflushFeedback )
        {
            // Something isn't right if both feedbacks are true
        }
        else if ( neutralFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Neutral );

            if ( ( gearboxState == BaseGearboxSTM::State::Drive ) || ( gearboxState == BaseGearboxSTM::State::Backflush ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else if ( backflushFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Backflush );

            if ( ( gearboxState == BaseGearboxSTM::State::Drive ) || ( gearboxState == BaseGearboxSTM::State::Neutral ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else
        {
            switch ( gearboxState )
            {
            case BaseGearboxSTM::State::EngagingDrive:
            case BaseGearboxSTM::State::Drive:
                _gearbox.SetFeedback( GearboxState::Drive );
                break;
            case BaseGearboxSTM::State::Neutral:
            case BaseGearboxSTM::State::Backflush:
                // Keep gearbox state as it is, but flag an uncommanded change
                _feedbackDoesntMatchGearboxSTMState = true;
                break;
            default:
                // Keep gearbox state as it is
                break;
            }
        }
    }
    else
    {
        // Drive, Neutral and Backflush Feedback:
        if ( ( neutralFeedback && driveFeedback ) ||
                ( neutralFeedback && backflushFeedback ) ||
                ( driveFeedback && backflushFeedback ) )
        {
            // Something isn't right if two or more feedbacks are true
        }
        else if ( neutralFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Neutral );

            if ( ( gearboxState == BaseGearboxSTM::State::Drive ) || ( gearboxState == BaseGearboxSTM::State::Backflush ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else if ( driveFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Drive );

            if ( ( gearboxState == BaseGearboxSTM::State::Neutral ) || ( gearboxState == BaseGearboxSTM::State::Backflush ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else if ( backflushFeedback )
        {
            _gearbox.SetFeedback( GearboxState::Backflush );

            if ( ( gearboxState == BaseGearboxSTM::State::Neutral ) || ( gearboxState == BaseGearboxSTM::State::Drive ) )
            {
                _feedbackDoesntMatchGearboxSTMState = true;
            }
        }
        else
        {
            // do nothing
        }
    }

    {
        // Auxiliary clutch inhibit

        const HJTypes::TimeInterval auxClutchEngageInhibitAfterMain = PropulsionControlParameters::AuxiliaryClutchInhibitDurationAfterMainClutchEngagement();
        if ( IsInRange( auxClutchEngageInhibitAfterMain ) )
        {
            if ( ( _gearbox.Feedback() == GearboxState::Drive ) && ( priorFeedback != GearboxState::Drive ) ||
                 ( _gearbox.Feedback() == GearboxState::Backflush ) && ( priorFeedback != GearboxState::Backflush ) )
            {
                // The gearbox just engaged - start the aux clutch inhibit timer
                _auxiliaryEngageInhibitTimer.Start( Convert::ToInteger<uint32_t>( auxClutchEngageInhibitAfterMain, 1000 ) );
            }
            else if ( _gearbox.Feedback() == GearboxState::Neutral )
            {
                // Main clutch is disengaged - stop the timer
                _auxiliaryEngageInhibitTimer.Stop();
            }
        }
        else
        {
            _auxiliaryEngageInhibitTimer.Stop();
        }
    }

    {
        // Now that's sorted, Auxiliary Clutch Feedback:
        // Will be Error if we fail to read the Feedback (because of a HAL level failure or not having the Mux if Mux is required for reading)
        _auxiliaryClutch.Feedback = DIO::ReadInput( InputFunction::AuxiliaryClutchFeedback );

        if ( IsFitted( _auxiliaryClutch.Feedback ) )
        {
            if ( IsError( _auxiliaryClutch.Feedback ) )
            {
                _auxiliaryClutch.FeedbackFault.Increment();
            }
            else
            {
                _auxiliaryClutch.FeedbackFault.Decrement();
                bool feedbackMatchesOutput = ( _auxiliaryClutch.Feedback == _auxiliaryClutch.Output );
                if ( feedbackMatchesOutput )
                {
                    // AchievedOutput gets set to false when the Output changes
                    _auxiliaryClutch.AchievedOutput = true;
                    _auxiliaryClutch.UncommandedChangeFaultIsPresent = false;
                }
                else if ( _auxiliaryClutch.AchievedOutput )
                {
                    _auxiliaryClutch.UncommandedChangeFaultIsPresent = true;
                }
                else
                {
                    // The Feedback doesn't match the Output, and 'Achieved Output' is false.
                    // So we're still waiting - Don't update anything...
                }
            }
        }
    }

    if ( IsFitted( _highRatioSelect ) )
    {
        // And also... High/Low Ratio Feedback:
        // Will be Error if we fail to read the Feedback (because of a HAL level failure or not having the Mux if Mux is required for reading)
        // PENDING: FiFi: VERY similar to Aux Clutch - should we consolidate into the SecondaryControl class? Maybe when we get a third usage...
        _highRatioControl.Feedback = DIO::ReadInput( InputFunction::HighRatioGearboxFeedback );

        if ( IsFitted( _highRatioControl.Feedback ) )
        {
            if ( IsError( _highRatioControl.Feedback ) )
            {
                _highRatioControl.FeedbackFault.Increment();
            }
            else
            {
                _highRatioControl.FeedbackFault.Decrement();
                bool feedbackMatchesOutput = ( _highRatioControl.Feedback == _highRatioControl.Output );
                if ( feedbackMatchesOutput )
                {
                    // AchievedOutput gets set to false when the Output changes
                    _highRatioControl.AchievedOutput = true;
                    _highRatioControl.UncommandedChangeFaultIsPresent = false;
                    if ( _highRatioControlFaultIsPresent )
                    {
                        _highRatioControlFaultTimer.StartIfNotAlreadyRunning( _HighRatioControlFaultHealTime );
                        if ( _highRatioControlFaultTimer.IsExpired() )
                        {
                            _highRatioControlFaultIsPresent = false;
                            _highRatioControlFaultTimer.Stop();
                        }
                    }
                    else
                    {
                        _highRatioControlFaultTimer.Stop();
                    }
                }
                else
                {
                    if ( _highRatioControl.AchievedOutput )
                    {
                        _highRatioControl.UncommandedChangeFaultIsPresent = true;
                    }
                    if ( !_highRatioControlFaultIsPresent )
                    {
                        static_assert( HamJet::Types::HJTypes::TimeInterval::Scale == 1000, "Assuming ms resolution for TimeInterval" );
                        // GearChangeWaitTime should always be in range if Gearbox is fitted, but if it is not, set fault immediately!
                        _highRatioControlFaultTimer.StartIfNotAlreadyRunning( static_cast<uint32_t>( AVX3::Utilities::InRangeValueOrFallback( PropulsionControlParameters::GearChangeWaitTime(),
                                                                                                                                              { HamJet::Types::HJTypes::TimeInterval::Minimum } ) ) );
                        if ( _highRatioControlFaultTimer.IsExpired() )
                        {
                            _highRatioControlFaultIsPresent = true;
                            _highRatioControlFaultTimer.Stop();
                        }
                    }
                    else
                    {
                        _highRatioControlFaultTimer.Stop();
                    }
                }
                // Do the mirror...
                (void)DIO::WriteOutputDeferred( OutputFunction::HighRatioGearboxFeedbackMirror, _highRatioControl.Feedback == Discrete::On );
            }
        }
    }
}


/// Helper method for UpdateOutputs()
/// Sets the output (inputs to the 1 of 3 de-mux circuit), whilst avoiding glitches on the outputs during each transition
/// As the X and Y select lines are written in separate I2C transactions the write order can be important
/// Checks the Output Solenoids once it has been reported that it is "fully in gear" (by whatever feedback mechanism).
///
void GearboxManager::WriteOutput( GearboxState gearboxState, bool isFullyInGear )
{
    // Glitch removal was previously done with a 'Break-before-make' implementation - see Ticket #4852 (http://hamctl/trac/ticket/4852)
    // Simultaneous writes should also avoid causing glitches, and the V2 HW has been built with this in mind...
    // This is best effort, there is nothing we can do if this fails, and if a pin is not configured for one of these outputs
    // we just have to trust that that's a valid configuration.
    (void)DIO::WriteMultipleOutputsDeferred(
        {
            { OutputFunction::DriveGearboxSolenoid, ( gearboxState == GearboxState::Drive ) },
            { OutputFunction::NeutralGearboxSolenoid, ( gearboxState == GearboxState::Neutral ) },
            { OutputFunction::BackflushGearboxSolenoid, ( gearboxState == GearboxState::Backflush ) }
        } );


    // PENDING: Implement delay or check to ensure both are NEVER driven at the same time.
    // A safe and simple approach would be to actually read the Inactive Output(s) before setting the Active one(s).
    // Or on change from On to Off (and vice versa) introduce a stand-down period where both are set Inactive.
    // If Output is NotFitted, both Outputs will be set Off. This will cause the Auxiliary Clutch to fail-set
    // unless it has an automatic fallout, and will ensure any pulsed Outputs are primed ready for the next rising edge.
    (void)DIO::WriteMultipleOutputsDeferred(
        {
            { OutputFunction::AuxiliaryClutchEngage, _auxiliaryClutch.Output == Discrete::On, _auxiliaryClutch.ForceContinuousOutput },
            { OutputFunction::AuxiliaryClutchDisengage, _auxiliaryClutch.Output == Discrete::Off, _auxiliaryClutch.ForceContinuousOutput },
            // PENDING: FiFi: High Ratio 'ForceContinuousOutput' is not supported yet - do we even need it???
            { OutputFunction::HighRatioGearbox, _highRatioControl.Output == Discrete::On, _highRatioControl.ForceContinuousOutput },
            { OutputFunction::LowRatioGearbox, _highRatioControl.Output == Discrete::Off, _highRatioControl.ForceContinuousOutput }
        } );

    CheckOutputs( gearboxState, isFullyInGear );
}

void GearboxManager::UpdateOutputs()
{
    const BaseGearboxSTM::State gear = _gearbox.GetState();

    GearboxState outputState = GearboxState::NotFitted;
    bool isFullyInGear = false;

    const bool driveOutputIsFitted = DIO::OutputIsFitted( OutputFunction::DriveGearboxSolenoid );
    const bool neutralOutputIsFitted = DIO::OutputIsFitted( OutputFunction::NeutralGearboxSolenoid );
    const bool backflushOutputIsFitted = DIO::OutputIsFitted( OutputFunction::BackflushGearboxSolenoid );
    if ( !driveOutputIsFitted && !neutralOutputIsFitted && !backflushOutputIsFitted )
    {
        // GB NotFitted - All states should select 'None'
        // We should never check the Gearbox Outputs as we
        // are never really "in gear" in that sense.
        // Leave as NotFitted
        isFullyInGear = false;
    }
    else if ( ( gear == BaseGearboxSTM::State::Drive ||
                gear == BaseGearboxSTM::State::EngagingDrive ) )
    {
        outputState = GearboxState::Drive;
        isFullyInGear = ( gear == BaseGearboxSTM::State::Drive );
    }
    else if ( ( backflushOutputIsFitted ) &&
              ( gear == BaseGearboxSTM::State::Backflush ||
                gear == BaseGearboxSTM::State::EngagingBackflush ) )
    {
        outputState = GearboxState::Backflush;
        isFullyInGear = ( gear == BaseGearboxSTM::State::Backflush );
    }
    else if ( ( neutralOutputIsFitted ) &&
              ( gear == BaseGearboxSTM::State::Neutral ||
                gear == BaseGearboxSTM::State::DisengagingBackflush ||
                gear == BaseGearboxSTM::State::DisengagingDrive ||
                gear == BaseGearboxSTM::State::CancellingDriveEngagement ||
                gear == BaseGearboxSTM::State::CancellingBackflushEngagement ) )
    {
        outputState = GearboxState::Neutral;
        isFullyInGear = ( gear == BaseGearboxSTM::State::Neutral );
    }
    else
    {
        // Either being demanded an impossible gear given the output type,
        // is in "Unknown" state
        // or it's a 'Do Nothing = Neutral' gearbox.
        // Drive nothing but only consider Neutral as the criteria for being fully in gear
        // (and therefore checking that the outputs match).
        outputState = GearboxState::NotFitted;
        isFullyInGear = ( gear == BaseGearboxSTM::State::Neutral );
    }

    if ( IsFitted( _highRatioSelect ) )
    {
        const auto previous = _highRatioControl.Output;
        // Can't use 'GearIsDrive' as we must exclude "Not Fitted" here...
        _highRatioControl.Output = ( Discrete::On == _highRatioSelect ) &&
                                   ( ( GearboxState::Drive == outputState ) || ( GearboxState::AutoDrive == outputState ) ) ? Discrete::On
                                                                                                                            : Discrete::Off;
        if ( previous != _highRatioControl.Output )
        {
            // Clear this on change...
            _highRatioControl.AchievedOutput = false;
        }
    }

    WriteOutput( outputState, isFullyInGear );
}

void AVX3::GearboxManager::CheckOutputs( GearboxState gearboxState, bool isFullyInGear )
{
    if ( !MuxManager::HaveMux() || EngineStateManager::EngineInLocal() || ( gearboxState == GearboxState::NotFitted ) )
    {
        // We can't monitor the outputs without the mux, or when the Engine is in Local
        // If the Engine is in Local anything goes! We may have even been unplugged!
        OutputMonitorManager::ResetAndPause( OutputFunction::DriveGearboxSolenoid );
        OutputMonitorManager::ResetAndPause( OutputFunction::NeutralGearboxSolenoid );
        OutputMonitorManager::ResetAndPause( OutputFunction::BackflushGearboxSolenoid );
        OutputMonitorManager::ResetAndPause( OutputFunction::AuxiliaryClutchEngage );
        OutputMonitorManager::ResetAndPause( OutputFunction::AuxiliaryClutchDisengage );
    }
    else
    {
        const auto pauseIfNotFullyInGearOrPulsed = [isFullyInGear]( OutputFunction function )
        {
            // PENDING: The prior behaviour of non-pulsed Gearbox Outputs was to only monitor for faults when fully in the demanded gear.
            // This doesn't make sense for Auxiliary Clutch Output Functions (without also adding an isAuxiliaryFullyEngaged flag),
            // and renders Output Monitoring on pulsed Outputs nearly useless.
            // This decision is with Stefan but for now doing a complicated but No Functional Change For Existing Use Cases implementation
            // This means we pause the monitoring while not fully in gear, unless ANY of the output pins used for this function are configured as
            // pulsed. This does have the upshot that if you configure a pulsed and a non-pulsed output for the same function, the monitoring will
            // NOT be paused while not fully in gear.
            bool pauseMonitoring = !isFullyInGear && !DIO::OutputIsPulsed( function );
            OutputMonitorManager::SetIsPaused( function, pauseMonitoring );
        };
        pauseIfNotFullyInGearOrPulsed( OutputFunction::DriveGearboxSolenoid );
        pauseIfNotFullyInGearOrPulsed( OutputFunction::NeutralGearboxSolenoid );
        pauseIfNotFullyInGearOrPulsed( OutputFunction::BackflushGearboxSolenoid );
        pauseIfNotFullyInGearOrPulsed( OutputFunction::AuxiliaryClutchEngage );
        pauseIfNotFullyInGearOrPulsed( OutputFunction::AuxiliaryClutchDisengage );
    }
}

/// Returns the gearbox feedback
/// Note that even when gearbox feedback is fitted this may not always be the
/// actual measured gearbox state, as following an unexpected gear shift
/// the feedback will latch to the demand - see http://hamctl/trac/ticket/8182
///
HJTypes::GearboxState GearboxManager::Gear()
{
    if ( !DIO::OutputIsFitted( OutputFunction::DriveGearboxSolenoid ) &&
         !DIO::OutputIsFitted( OutputFunction::NeutralGearboxSolenoid ) &&
         !DIO::OutputIsFitted( OutputFunction::BackflushGearboxSolenoid ) )
    {
        return GearboxState::NotFitted;
    }
    else
    {
        if ( _gearbox.InInNeutral() )
        {
            return _isInAutomaticMode ? GearboxState::AutoNeutral : GearboxState::Neutral;
        }
        else if ( _gearbox.InInDrive() )
        {
            return _isInAutomaticMode ? GearboxState::AutoDrive : GearboxState::Drive;
        }
        else if ( _gearbox.InInBackflush() )
        {
            return GearboxState::Backflush;
        }
        else
        {
            // PENDING: Do nothing?
        }
    }

    return GearboxState::Unknown;
}

GearboxState GearboxManager::RawGearboxFeedback()
{
    /// Note: THIS FUNCTION SHOULD NOT BE USED WITHOUT PRIOR CONSULTATION WITH A PRINCIPAL/SENIOR SOFTWARE ENGINEER
    return _gearbox.Feedback();
}

LinearThrottle GearboxManager::MaximumSafeThrottle()
{
    // The logic here must align with CheckThrottleShiftInhibitOk: For any given Throttle
    // CheckShiftInhibitOk must not allow a gear change where the Disengaging/Engaging state's
    // maximum safe throttle will be lower than that given Throttle output.
    if ( !DIO::OutputIsFitted( OutputFunction::DriveGearboxSolenoid ) &&
         !DIO::OutputIsFitted( OutputFunction::NeutralGearboxSolenoid ) &&
         !DIO::OutputIsFitted( OutputFunction::BackflushGearboxSolenoid ) )
    {
        // CheckThrottleShiftInhibitOk returns false so we'll return Maximum.
        return LinearThrottle{ PercentageUnipolar::Maximum };
    }
    else if ( PowertrainOutput::Controller().AllowGearShiftAtSpeed() &&
              IsInRange( PropulsionControlParameters::HighSpeedEngageTolerance() ) )
    {
        // PENDING - FBA3 - During Electric <-> Diesel transitions need to
        // allow the throttle to be higher than the disengage limit, but it
        // must be within some percentage of the current Diesel Engine RPM (need the engine
        // calibration and gearbox ratio to determine this).
        // Using the jet shaft RPM + a tolerance here isn't very safe as there's nothing to stop it ramping to maximum over a few ticks!
        auto maximumSafeRPM = _jetShaftRPM + JetShaftRPM{ PropulsionControlParameters::HighSpeedEngageTolerance() };
        Trace::WriteLineIf( _Debug, "GearboxManager::MaximumSafeThrottle High-Speed Transition JetShaftRPM %f maxSafeRPM %f",
                            Convert::ToFloat(_jetShaftRPM.Value), Convert::ToFloat( maximumSafeRPM.Value ) );
        return JetMechanics::ToThrottleOutputDiesel( maximumSafeRPM );
    }
    else
    {
        PercentageUnipolar maximumSafeThrottle = Zero<PercentageUnipolar>;
        switch ( _gearbox.GetState() )
        {
            case BaseGearboxSTM::State::DisengagingBackflush:
            case BaseGearboxSTM::State::DisengagingDrive:
                // Currently disengaging the gearbox
                // CheckThrottleShiftInhibitOk checks for throttle < limit so the maximum safe throttle is limit - 1
                maximumSafeThrottle = ( IsInRange( PropulsionControlParameters::ThrottleOutputDisengageLimit() ) ) ?
                    PercentageUnipolar( PropulsionControlParameters::ThrottleOutputDisengageLimit().Value - 1 ) :
                    ( PercentageUnipolar::Maximum );
                break;
            case BaseGearboxSTM::State::EngagingBackflush:
            case BaseGearboxSTM::State::EngagingDrive:
                // Currently engaging a gear
                // CheckThrottleShiftInhibitOk checks for throttle < limit so the maximum safe throttle is limit - 1
                maximumSafeThrottle = ( IsInRange( PropulsionControlParameters::ThrottleOutputEngageLimit() ) ) ?
                    PercentageUnipolar( PropulsionControlParameters::ThrottleOutputEngageLimit().Value - 1 ) :
                    ( PercentageUnipolar::Maximum );
                break;
            case BaseGearboxSTM::State::Backflush:
                // Although we don't really want skippers to run Backflush at high throttle, we allow them
                // to. There is a Notification elsewhere. So here, we just return Maximum
            case BaseGearboxSTM::State::Neutral:
            case BaseGearboxSTM::State::Drive:
                // Currently in Gear, all outputs are safe.
                maximumSafeThrottle = PercentageUnipolar::Maximum;
                break;
            case BaseGearboxSTM::State::Unknown:
            case BaseGearboxSTM::State::Invalid:
                // Currently in an unknown state, CheckThrottleShiftInhibitOk returns false so we'll return Maximum.
                maximumSafeThrottle = PercentageUnipolar::Maximum;
                break;
            case BaseGearboxSTM::State::CancellingDriveEngagement:
            case BaseGearboxSTM::State::CancellingBackflushEngagement:
                // PENDING - What is the maximum safe throttle during these states?
                // Setting Zero as this was the previous behaviour, but I'm not sure if this is correct -
                // would the Engaged/Disengage limit be more appropriate?
                maximumSafeThrottle = Zero<PercentageUnipolar>;
                break;
            // No default as we want the compiler to complain (it actually does now!)
        }

        return LinearThrottle{ maximumSafeThrottle };
    }
}

JetShaftRPM GearboxManager::MaximumSafeRPM()
{
    return JetMechanics::ThrottleOutputToShaftRPMLinear( GearboxManager::MaximumSafeThrottle() );
}

bool GearboxManager::ShiftInhibited( GearboxState toState )
{
    bool shiftInhibited = false;

    if ( InterlockOverrideMonitor::IsInterlockOverrideActive() )
    {
        // Overridden means shift is uninhibited [SID-4-15010]
        // Leave it false
    }
    else if ( ( toState != GearboxState::Unknown ) &&
              ( toState == _gearbox.Feedback() ) )
    {
        // The Gearbox is already in the correct state.
        // You may think this is a strange thing to check for, but it will happen whenever a gear-shift is cancelled mid engagement.
        // Inhibiting now would mean would continue to drive the very pins that are supposed to be inhibited,
        // thinking that we can't go back, when in-fact we haven't gone anywhere! It would also use the wrong limits in some cases.
        // Leave it false
    }
    else if ( PowertrainOutput::Controller().GearboxShiftInhibit( toState ) )
    {
        // Inhibited by the Powertrain Output Controller
        shiftInhibited = true;
    }
    else if ( ShaftBrakeManager::GearShiftInhibit() )
    {
        // Inhibited by shaft brake
        shiftInhibited = true;
    }
    else if ( PowertrainOutput::Controller().AllowGearShiftAtSpeed() && ( toState != GearboxState::Unknown ) )
    {
        // EHX: The Powertrain Output Controller is indicating it is currently OK to shift even if the
        // throttle is currently high.
        // As a final safety backstop, we ensure that if we're engaging the shaft speeds are reasonably close
        // on either side of the clutch, and the rotation direction will match after engagement.
        bool hybridShiftInhibitOk = false;
        if ( Gear() != GearboxState::Neutral )
        {
            // Already engaged - don't need to apply a shaft-speed matched inhibit
            hybridShiftInhibitOk = true;
        }
        else
        {
            // N - > D transition - apply the shaft speed match inhibit
            // CheckShaftSpeedMatchShiftInhibitOk will apply false if the ShaftSpeed / EngineRPM / ElectricMachineRPM
            // feedback is lost for some reason, so as a fall-back we allow shifts if the throttle output
            // is below the standard shift inhibit
            hybridShiftInhibitOk = CheckShaftSpeedMatchShiftInhibitOk( toState ) || CheckThrottleShiftInhibitOk();
        }

        shiftInhibited = !( CheckExternalShiftInhibitsOk() && hybridShiftInhibitOk );
    }
    else if ( ShaftBrakeManager::GearShiftInhibit( ) )
    {
        // Inhibited by shaft brake
        shiftInhibited = true;
    }
    else
    {
        shiftInhibited = !( CheckExternalShiftInhibitsOk() && CheckThrottleShiftInhibitOk() );
    }

    return shiftInhibited;
}

bool GearboxManager::CheckExternalShiftInhibitsOk()
{
    // If a pin is not configured (ReadInput returns Discrete::NotFitted), it will be assumed to not inhibit
    // If a pin cannot be read (ReadInput returns Discrete::Error), consider that to also not inhibit
    const bool inhibit1 = ( DIO::ReadInput( InputFunction::GearboxShiftInhibit1 ) == Discrete::On );
    const bool inhibit2 = ( DIO::ReadInput( InputFunction::GearboxShiftInhibit2 ) == Discrete::On );

    // Return whether it is OK to shift (neither inhibit is active).
    return !( inhibit1 || inhibit2 );
}

bool GearboxManager::CheckThrottleShiftInhibitOk()
{
    GearboxState currentGear = Gear();

    // Use the Throttle Output rather than the Feedback.
    // If we're in a failure mode where the throttle appears to be out of our control and stuck high,
    // we will allow the shift just in case it's a bad reading on our part.
    // If Engine/Gearbox Shift Inhibits are fitted then they will still be able to protect the gearbox.
    // Have checked with Systems and this is fine.
    // We have to use the actual ThrottleManager::ThrottleOutput here as we still need to apply shift-inhibits
    // during setup, when the PropulsionOutputController is inactive, and the throttle may have been set high
    // by a command.
    // However, we need to convert the PhysicalThrottle output (which has calibration applied)
    // to a LinearThrottle because the shift-inhibit parameters are relative to the Diesel RPM span, which is
    // both more deterministic and ensures that this function remains in-line with the MaximumSafeThrottle/RPM
    // functions, which are applied in the Propulsion Output Controller rather than the Throttle Manager.
    const auto currentThrottle = JetMechanics::ToLinearThrottle( ThrottleManager::ThrottleOutput() );

    // Note that this logic is incorrect in the case where the inhibit is checked for the purposes of cancelling a shift.
    // This would inhibit a return to Neutral, from Engaging Drive, based on the Engage Limit.
    // This is protected against in the main ShiftInhibited function, by a check for ( toState == _gearbox.Feedback() ).
    // Be wary if using this function without such a check.
    LinearThrottle throttleLimit = ( currentGear == GearboxState::Neutral ) ?
                                    PropulsionControlParameters::ThrottleOutputEngageLimit() :
                                    PropulsionControlParameters::ThrottleOutputDisengageLimit();
    if ( !IsInRange( throttleLimit ) )
    {
        throttleLimit.Value = HJTypes::PercentageUnipolar::Maximum;
    }

    bool throttleOK = ( currentGear != GearboxState::NotFitted ) &&
                      IsInRange( currentThrottle ) &&
                      ( currentThrottle < throttleLimit );

    Debug::WriteLineIf( _Debug, "GearboxManager::CheckThrottleShiftInhibitOk - Current Gear = %s, Throttle = %u, Limit = %u | Throttle OK = %d",
                        ToString( currentGear ), currentThrottle,
                        throttleLimit, throttleOK );

    return throttleOK;
}

bool GearboxManager::CheckShaftSpeedMatchShiftInhibitOk( GearboxState toState )
{
    if ( toState == GearboxState::Neutral )
    {
        // Shaft-speed match inhibit not required for shifts to neutral
        return true;
    }
    if ( ( toState != GearboxState::Drive ) && ( toState != GearboxState::Backflush ) )
    {
        // Not a valid toState
        return false;
    }
    auto highSpeedEngageTolerance = PropulsionControlParameters::HighSpeedEngageTolerance();
    bool jetShaftInForward = ( _electricMachineRPM.Value >= Zero<RPM> );
    RatioHigh gearboxRatio = RatioHigh::Error;
    if ( jetShaftInForward )
    {
        // Use the FEEDBACK so we're certain we're using the correct ratio...
        gearboxRatio = ( _highRatioControl.Feedback == Discrete::On ) ? PropulsionControlParameters::GearboxDriveHighRatio()
                                                                      : PropulsionControlParameters::GearboxDriveRatio();
    }
    else
    {
        gearboxRatio = PropulsionControlParameters::GearboxBackflushRatio();
    }

    if ( _pengineRPMGetter == nullptr ||
         !IsInRange( highSpeedEngageTolerance ) ||
         !IsInRange( gearboxRatio  ) )
    {
        // Either missing system model or not set up to allow high-speed engagement
        Debug::WriteLineIf( _Debug, "GearboxManager::CheckShaftSpeedMatchShiftInhibitOk - Not configured to check shift inhibit" );
        return false;
    }


    JetShaftRPM engineRPMAtShaft = GearboxMechanics::JetShaftFromInputShaftRPM( EngineRPM{ ( *_pengineRPMGetter )( ) }, toState );

    bool shaftSpeedsMatch = false;
    if ( IsInRange( engineRPMAtShaft.Value ) && IsInRange( _jetShaftRPM.Value ) )
    {
        shaftSpeedsMatch = IsWithinTolerance( engineRPMAtShaft.Value, _jetShaftRPM.Value,
                                              highSpeedEngageTolerance.Value );
    }

    bool shaftDirectionsWillMatch = false;
    if ( IsInRange( _electricMachineRPM.Value ) )
    {
        shaftDirectionsWillMatch = ( jetShaftInForward ) ? ( toState == GearboxState::Drive || toState == GearboxState::Neutral ) :
                                                           ( toState == GearboxState::Backflush || toState == GearboxState::Neutral );
    }

    bool shiftInhibitOk = shaftSpeedsMatch && shaftDirectionsWillMatch;

    Debug::WriteLineIf( _Debug, "GearboxManager::CheckShaftSpeedMatchShiftInhibitOk - Shaft Speed = %u, Engine Speed @ Shaft = %u, Limit = %u, Directions Match = %d | Inhibit OK = %d",
                        _jetShaftRPM.Value, engineRPMAtShaft.Value,
                        highSpeedEngageTolerance, shaftDirectionsWillMatch, shiftInhibitOk );

    return shiftInhibitOk;
}

bool AVX3::GearboxManager::AuxiliaryShiftInhibited( Discrete toState )
{
    bool inhibit = false;

    if ( toState == Discrete::On )
    {
        const auto auxiliaryClutchEngageInhibit = DIO::ReadInput( HJTypes::InputFunction::AuxiliaryClutchEngageInhibit );
        if ( auxiliaryClutchEngageInhibit == Discrete::On )
        {
            // Shift to engaged, but the Auxiliary Clutch Engage Inhibit input is fitted and is set
            // Inhibit shift
            inhibit = true;
        }
        else if ( _auxiliaryEngageInhibitTimer.IsActive() )
        {
            // Too soon after main clutch engagement
            inhibit = true;
        }
    }
    // PENDING - Implement shaft-speed based inhibits

    return inhibit;
}

bool GearboxManager::InBackflushAndThrottleExceeded()
{
    const auto throttleOutput = JetMechanics::ToLinearThrottle( ThrottleManager::ThrottleOutput() );
    // PENDING - This will return true if in Backflush with an out-of-range throttle output
    //           This may not be the correct behaviour, but was what this method did before adding the IsInRange check,
    //           and at least it's explicit now.
    return ( Gear() == GearboxState::Backflush ) && ( !IsInRange( throttleOutput ) || ( throttleOutput > _MaxBackflushThrottle ) );
}

bool GearboxManager::AnyOutputHasFault()
{
    return DriveOutputHasFault() ||
           NeutralOutputHasFault() ||
           BackflushOutputHasFault() ||
           AuxiliaryClutchOutputHasFault();
}

bool GearboxManager::DriveOutputHasFault()
{
    return HJTypes::Utilities::IsOnOrError( OutputMonitorManager::HasFault( OutputFunction::DriveGearboxSolenoid ) );
}

bool GearboxManager::NeutralOutputHasFault()
{
    return HJTypes::Utilities::IsOnOrError( OutputMonitorManager::HasFault( OutputFunction::NeutralGearboxSolenoid ) );
}

bool GearboxManager::BackflushOutputHasFault()
{
    return HJTypes::Utilities::IsOnOrError( OutputMonitorManager::HasFault( OutputFunction::BackflushGearboxSolenoid ) );
}

bool GearboxManager::AuxiliaryClutchOutputHasFault()
{
    return HJTypes::Utilities::IsOnOrError( OutputMonitorManager::HasFault( OutputFunction::AuxiliaryClutchEngage ) ) ||
           HJTypes::Utilities::IsOnOrError( OutputMonitorManager::HasFault( OutputFunction::AuxiliaryClutchDisengage ) );
}

bool GearboxManager::InBackflushAndTimeExceeded()
{
    return ( Gear() == GearboxState::Backflush ) && _backflushErrorTimer.IsExpired();
}

bool GearboxManager::SetJetSetupGearState( GearboxState gear )
{
    if ( MuxManager::HaveMux() )
    {
        switch ( gear )
        {
        case GearboxState::Drive:
            // If we're in Jet Setup and automatic - cancel automatic mode
            // so we're in the normal Drive mode during Jet Setup
            _autoShaftDisengageDelayTimer.Stop();
            _isInAutomaticMode = false;

            _gearbox.WantDrive();
            return true;
        case GearboxState::Neutral:
            _gearbox.WantNeutral();
            return true;
        default:
            return false;
        }
    }
    else
    {
        return false;
    }
}

void GearboxManager::SetHighRatioSelect( bool selected )
{
    if ( IsFitted( _highRatioSelect ) )
    {
        _highRatioSelect = selected ? Discrete::On
                                    : Discrete::Off;
    }
}

void GearboxManager::Synchronise( GearboxState feedback )
{
    _isInAutomaticMode = ( ( feedback == GearboxState::AutoDrive ) || ( feedback == GearboxState::AutoNeutral ) );

    switch ( feedback )
    {
        case GearboxState::Backflush:
            _gearbox.ForceBackflush();
            break;
        case GearboxState::Drive:
        case GearboxState::AutoDrive:
            _gearbox.ForceDrive();
            break;
        case GearboxState::Neutral:
        case GearboxState::AutoNeutral:
            _gearbox.ForceNeutral();
            break;
        case GearboxState::Unknown:
        case GearboxState::NotFitted:
            // PENDING: NCF: This should create an Error() which in backflush
            //               should kick us to neutral and zero the throttles
        default:
            // Do nothing
            break;
    }
}
