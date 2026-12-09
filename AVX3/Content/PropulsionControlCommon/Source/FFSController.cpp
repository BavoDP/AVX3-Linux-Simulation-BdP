/// Class that controls the external Fire-Fighting System (FFS) for a Propulsion-Line.
///

// Includes
#include "FFSController.h"
#include "PropulsionControlParameters.h"
#include "EngineStateManager.h"
#include "PropulsionOutputController.h"
#include "EmergencyDisengageMonitor.h"

#include <algorithm>
#include "Utilities.h"
#include "AIO.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "SystemModelManager.h"
#include "RateLimitedSender.h"
#include "Context.h"
#include "Synchronisation.h"

#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Utilities/LeakyBucket.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Models;
using OutputID = AVX3::FFSOutputController::OutputID;

// Local data
FFSInterfaceSTM FFSController::_ffs;

DIO::OutputState FFSOutputController::_ffsOutputs[] = { { OutputFunction::FiFiActive, false },
                                                        { OutputFunction::FiFiAvailable, false },
                                                        { OutputFunction::FiFiPriming, false },
                                                        { OutputFunction::FiFiPumpStationActive, false },
                                                        { OutputFunction::FFSPumpClutchInterlock, false },
                                                        { OutputFunction::FiFiActivated, false },
                                                        { OutputFunction::FFSPumpClutchAlarm, false }
                                                      };


// Constant data

// Class Implementation

std::optional<PercentageUnipolar> FFSController::ThrottleDemandOverride( bool& applyThrottleRamp, PercentageUnipolar lastThrottle, PercentageUnipolar idleThrottle )
{
    std::optional<PercentageUnipolar> result = std::nullopt;

    if ( _ffs.IsRunning() )
    {
        // If idle throttle is required for the calculation but not in range, nullptr is returned.
        bool idleThrottleIsInRange = IsInRange( idleThrottle );
        // Check Pump Station Mode FIRST...
        if ( _ffs.InPumpStationMode() && idleThrottleIsInRange )
        {
            // Yes, we checked the Parameter before we entered Pump Station Mode, but this is a bit of CAP anticipation...
            if ( PumpStationThrottleDemandIsValid() && IsInRange( PropulsionControlParameters::FFSPumpStationThrottleMaximum() ) )
            {
                _ffs.PumpStationThrottleDemandIsValid();
                // Check we're still in Pump Station Mode - we may have just left it if the demand has gone invalid -> valid...
                if ( _ffs.InPumpStationMode() )
                {
                    // Be specific about "clamp-to-range" - that matters here as we
                    // are going from a Signal to a Percentage...
                    const auto demand = Convert::TypeTo<PercentageUnipolar>( _pumpStationThrottleDemand, true );
                    // Demand is % over (idle ~ PSM Max) range
                    result = Convert::ScaleToReducedRange( demand, idleThrottle, PropulsionControlParameters::FFSPumpStationThrottleMaximum() );

                    // Throttle up. Turn on ramp
                    if ( result.value() > lastThrottle )
                    {
                        applyThrottleRamp = true;
                    }
                }
                // else - we've just left Pump Station Mode - So no override - leave result as 'nullopt'
            }
            else
            {
                _ffs.PumpStationThrottleDemandIsInvalid();
                // Override to 'Idle'
                result = idleThrottle;
            }
        }
        // Now check for Fixed Throttle (no FFCU) Mode...
        // NOTE that a value of 'Not Fitted' for the Fixed Throttle will result in returning `nullopt`...
        else if ( _ffs.InActive() &&
                  ( DIO::ReadInput( InputFunction::FiFiRequest ) == Discrete::On ) &&
                  IsInRange( PropulsionControlParameters::FFSFixedThrottle() ) )
        {
            result = PropulsionControlParameters::FFSFixedThrottle();
            // Always ramp to fixed throttle
            applyThrottleRamp = true;
        }
        else if ( idleThrottleIsInRange && ( ( _ffs.GetState() == FFSInterfaceSTM::State::Priming ) || _ffs.InPumpDisengage() ) )
        {
            // Override to 'Idle'
            result = idleThrottle;
        }
        else
        {
            // No override - leave result as 'nullopt'
        }
    }
    return result;
}

std::optional<PercentageUnipolar> FFSController::PumpClutchThrottleLimit()
{
    std::optional<PercentageUnipolar> result = std::nullopt;
    // Systems decision: If fail to read, default to OFF
    if ( DIO::ReadInput( InputFunction::FFSPumpClutchEngaged ) == Discrete::On )
    {
        // Throttle limit in Pump Station Mode is handled in ThrottleDemandOverride above.
        // We can't be asking for more than FFSPumpStationThrottleMaximum so it is not limited here.
        if ( !_ffs.InPumpStationMode() )
        {
            // Here we want to limit the throttle to protect the FFS pump when the clutch is
            // engaged while FiFi is not active (demand is not limited by the FiFi Max).
            if ( IsInRange( PropulsionControlParameters::FiFiControlSetThrottleMaximum() )  )
            {
                result = PropulsionControlParameters::FiFiControlSetThrottleMaximum();
            }
            else if ( IsInRange( PropulsionControlParameters::FFSFixedThrottle() ) )
            {
                result = PropulsionControlParameters::FFSFixedThrottle();
            }
            else
            {
                // default to nullopt
            }
        }
    }

    return result;
}

void FFSController::HandleNewParametersLoaded()
{
    _ffs.Stop();
    FFSOutputController::ResetAll();
    FFSOutputController::UpdateAll();
    // Pump Station Mode must only be triggered on a RISING edge - so we look explicitly for 'Off' -> 'On'...
    _lastPumpStationRequest = Discrete::NotFitted;

    if ( PropulsionControlParameters::FFSIsFitted() )
    {
        _ffs.Start();
    }
}

// Mandatory O/P's:                                     Mandatory I/P's:
// ----------------                                     ----------------
// FiFi Available or FiFi Activated                     FFS System Ready
// FFS Pump Clutch Interlock or FFS Pump Clutch Alarm   FFS Pump Clutch Engaged
//
// Optional O/P's:                                      Optional I/P's:
// ---------------                                      ---------------
// FiFi Available                                       FiFi Request
// FiFi Activated                                       FiFi Pump Station Request
// FiFi Active                                          FFS System Fault
// Pump Station Active
// FiFi Priming
// FFS Pump Clutch Interlock
// FFS PumpClutch Alarm
//
// High Ratio Gearbox                                   High Ratio Gearbox Feedback
// Low Ratio Gearbox
// High Ratio Gearbox Feedback Mirror
//
// NOTE that High / Low Ratio Gearbox Control is all handled internally by GearboxManager - not by the FFSController
//
const char* FFSController::ParametersAreSupported( Span<const OutputFunction*> digitalOutputs, Span<const InputFunction*> digitalInputs,
                                                   Span<const AnalogInputFunction*> analogInputs )
{
    if ( std::none_of( std::begin( digitalOutputs ), std::end( digitalOutputs ), [] ( OutputFunction value ) { return ( value == OutputFunction::FiFiAvailable ) ||
                                                                                                                      ( value == OutputFunction::FiFiActivated ); } ) )
    {
        return "Unsupported: Must configure FiFiAvailable or FiFiActivated output";
    }
    else if ( std::none_of( std::begin( digitalOutputs ), std::end( digitalOutputs ), [] ( OutputFunction value ) { return ( value == OutputFunction::FFSPumpClutchInterlock ) ||
                                                                                                                           ( value == OutputFunction::FFSPumpClutchAlarm ); } ) )
    {
        return "Unsupported: Must configure FFSPumpClutchInterlock or FFSPumpClutchAlarm output";
    }
    else if ( std::none_of( std::begin( digitalInputs ), std::end( digitalInputs ), Utilities::IsEqual( InputFunction::FFSSystemReady ) ) )
    {
        return "Unsupported: Must configure FFSSystemReady input";
    }
    else if ( std::none_of( std::begin( digitalInputs ), std::end( digitalInputs ), Utilities::IsEqual( InputFunction::FFSPumpClutchEngaged ) ) )
    {
        return "Unsupported: Must configure FFSPumpClutchEngaged input";
    }
    else if ( std::any_of( std::begin( digitalInputs ), std::end( digitalInputs ), Utilities::IsEqual( InputFunction::FiFiPumpStationRequest ) ) &&
              std::none_of( std::begin( analogInputs ), std::end( analogInputs ), Utilities::IsEqual( AnalogInputFunction::PumpStationThrottleDemand ) ) )
    {
        return "Unsupported: Must configure PumpStationThrottleDemand analog input";
    }
    else
    {
        return nullptr;
    }

}

void FFSController::Tick()
{
    if ( !_ffs.IsRunning() )
    {
        return;
    }

    // Firstly, do all the State Machine bits and bobs...
    const auto currentMode = PropulsionOutputController::Mode();
    if ( currentMode != PropulsionLineMode::ThrottleShutdown )
    {
        _ffs.NotInThrottleShutdown();
    }

    auto denialReason = JETfighterRequestDeniedReason::None;
    const bool idleThrottle = PropulsionOutputController::EngineThrottleIsIdle();

    const Discrete ffsSystemFault = DIO::ReadInput( InputFunction::FFSSystemFault );
    const Discrete ffsSystemReadySignal = DIO::ReadInput( InputFunction::FFSSystemReady );
    const Discrete ffsPumpClutchEngagedSignal = DIO::ReadInput( InputFunction::FFSPumpClutchEngaged );
    const Discrete ffsIsAllowed = DIO::ReadInput( InputFunction::FFSSystemAllowed );

    // Returns True if FiFi should be deactivated
    auto deactivateFiFiLambda = [&] () -> bool
    {
               // Must be allowed and not have relevant errors
        return !_fifiIsAllowed || _hasRelevantPropulsionLineError ||
               // Must be in 'Remote' (not Backup, Local, or Throttle Shutdown) and NOT in Engine Local
               ( ( currentMode != PropulsionLineMode::Remote ) || EngineStateManager::EngineInLocal() ) ||
               // Must not be in Emergency Disengage
               EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() ||
               // Must be able to read FFSSystem and not faulty when input is fitted
               ( ffsSystemFault == Discrete::Error ) || ( ffsSystemFault == Discrete::On ) ||
               // "Is Allowed" signal from external FFS must be 'On' or 'NotFitted'
               ( ffsIsAllowed == Discrete::Error ) || ( ffsIsAllowed == Discrete::Off ) ||
               // Must be able to read FFS System Ready and FFS Pump Clutch Engaged inputs
               ( ffsSystemReadySignal == Discrete::Error ) || ( ffsPumpClutchEngagedSignal == Discrete::Error );
    };

    // Determine if Fi-Fi is Available.
    // NOTE that what is considered "Fi-Fi Available" differs depending on what state we are currently in!
    // For example, to activate we must have Idle Throttle, but once we're activated the Throttle can change...
    // NOTE 2: If moving this off a tick, you will need to make sure the PropulsionOutputController handles
    //         the propulsion line mode change BEFORE we act from the new mode. The current FiFi mode is checked in there.
    // NOTE 3: Denied Reason has priority. From highest to lowest:
    //         GearboxEngaged -> ThrottleTooHigh -> OtherCriteriaNotMet
    //
    if ( PropulsionOutputController::GearboxIsInNeutral() )
    {
        // If we're not in 'Activated', then we must have Idle Throttle
        if ( _ffs.InActivated() || idleThrottle )
        {
            // Check deactivation rules
            if ( deactivateFiFiLambda() )
            {
                denialReason = JETfighterRequestDeniedReason::OtherCriteriaNotMet;
            }
            // else, ALL good! Default denied reason = None
        }
        else
        {
            denialReason = JETfighterRequestDeniedReason::ThrottleTooHigh;
        }
    }
    else
    {
        _ffs.GearboxIsNotInNeutral();
        // The gearbox is engaged. Determine if it needs to set GearboxEnagaged denial reason.
        if ( _ffs.GetState() == FFSInterfaceSTM::State::SharedEngineMode )
        {
            // Can be in gear if FiFi'ing in Shared Engine Mode.
            // But still need to check deactivation rules.
            if ( deactivateFiFiLambda() )
            {
                denialReason = JETfighterRequestDeniedReason::OtherCriteriaNotMet;
            }
            // else, default denied reason = None
        }
        else
        {
            // Either FiFi is not in an Active state OR we're active in a Non-Shared mode.
            // 'Non-Shared' Active states such as Pumping, ThrottleFault and NonSharedEngine should still set
            // denied reason when gear is engaged. However, this is unlikely to happen as any attempt to engage
            // D is denied further up the chain.
            denialReason = JETfighterRequestDeniedReason::GearboxEngaged;
        }
    }

    if ( denialReason == JETfighterRequestDeniedReason::None )
    {
        _ffs.FiFiIsAvailable();
    }
    else
    {
        _ffs.FiFiIsUnavailable();
    }

    if ( _requestingFiFi )
    {
        _ffs.FiFiActivated();
    }
    else
    {
        _ffs.FiFiDeactivated();
    }

    const bool isReady = ( ffsSystemReadySignal == Discrete::On );
    const bool isEngaged = ( ffsPumpClutchEngagedSignal == Discrete::On );
    if ( !isReady )
    {
        _ffs.FFSIsNotReady();
    }
    if ( !isEngaged )
    {
        _ffs.FFSIsDisengaged();
    }
    else
    {
        if ( isReady )
        {
            _ffs.FFSIsReadyAndEngaged();
        }
    }

    {
        // The external pump station throttle demand too high/low threshold is +/- 2%
        // For Pump Station throttle demand input with MIN = 4.0mA and MAX = 20.0mA
        //    - Too LOW if the input current is 2% ( of full range ) below the MIN which is 3.68mA = 4 - ( ( 2 / 100 ) * ( 20 - 4 ) )
        //    - Too HIGH if the input current is 2% (of full range) above the MAX which is 20.32mA = 20 + ( ( 2 / 100 ) * ( 20 - 4 ) )
        //
        static constexpr Signal ThresholdToThrottleLow = Signal::FromConstant( -2 );
        static constexpr Signal ThresholdToThrottleHigh = Signal::FromConstant( 102 );

        static_assert( FFSController::PollIntervalInMs == 50, "Leaky bucket here assumes 50 ms poll time." );
        // 3.15s fault, 3.15s heal
        static SimpleLeakyBucket oorTracker( 4, 4 );
        static SimpleLeakyBucket tooLowTracker( 4, 4 );
        static SimpleLeakyBucket tooHighTracker( 4, 4 );
        // NOTE: This is the SINGLE point where FFSController gets the pump station throttle demand.
        // This value is used for
        //   - checking for too high/low and OOR
        //   - overriding throttle when in pump station mode
        //   - reporting the input in FFSStatus
        _pumpStationThrottleDemand = AIO::ReadInput( AnalogInputFunction::PumpStationThrottleDemand );

        const bool pumpStationThrottleDemandIsInRange = IsInRange( _pumpStationThrottleDemand );
        _externalThrottleDemandIsOOR = oorTracker.Update( !pumpStationThrottleDemandIsInRange );
        _externalThrottleDemandTooLow = tooLowTracker.Update( ( _pumpStationThrottleDemand == Signal::OutOfRangeLow ) ||
                                                              ( pumpStationThrottleDemandIsInRange && ( _pumpStationThrottleDemand < ThresholdToThrottleLow ) ) );
        _externalThrottleDemandTooHigh = tooHighTracker.Update( ( _pumpStationThrottleDemand == Signal::OutOfRangeHigh ) ||
                                                                ( pumpStationThrottleDemandIsInRange && ( _pumpStationThrottleDemand > ThresholdToThrottleHigh ) ) );
    }

    const auto pumpStationRequest = DIO::ReadInput( InputFunction::FiFiPumpStationRequest );
    // Only allow entry to Pump Station Mode if the Throttle Maximum has been set; and if it hasn't - forcibly exit the Mode
    // This is a bit of CAP anticipation...
    const bool requestingPumpStaionMode = ( pumpStationRequest == Discrete::On );
    if ( requestingPumpStaionMode && IsInRange( PropulsionControlParameters::FFSPumpStationThrottleMaximum() ) )
    {
        if ( Discrete::Off == _lastPumpStationRequest )
        {
            // Only activate when going 'Off' -> 'On'!!!
            // Otherwise we might get into a loop if we exit for any other reason...
            _ffs.PumpStationActivated();
        }
    }
    else
    {
        _ffs.PumpStationDeactivated();
    }
    _lastPumpStationRequest = pumpStationRequest;

    // Secondly, Set-up all the DIO then make it so...
    const auto currentState = _ffs.GetState();
    FFSOutputController::SetOutput( OutputID::FiFiAvailable, ( currentState == FFSInterfaceSTM::State::Available ) ||
                                                             _ffs.SubstateOfActivated( currentState ) );
    FFSOutputController::SetOutput( OutputID::FiFiPriming, currentState == FFSInterfaceSTM::State::Priming );
    FFSOutputController::SetOutput( OutputID::FiFiActive, _ffs.SubstateOfActive( currentState ) );
    FFSOutputController::SetOutput( OutputID::FiFiActivated, _ffs.SubstateOfActivated( currentState ) );
    FFSOutputController::SetOutput( OutputID::FiFiPumpStationActive, _ffs.SubstateOfPumpStationMode( currentState ) );
    FFSOutputController::SetOutput( OutputID::FFSPumpClutchAlarm, _pumpClutchErrorIsPresent );
    // NOTE: OutputID::PumpClutchInterlock is handled by the FFSInterfaceSTM itself - it's not exactly state-based like these ones
    // and is a bit complicated. It's much cleaner done in the State Machine...

    // Write ALL of the Outputs!!!
    FFSOutputController::UpdateAll();

    // Finally, Send out the Status message if appropriate...
    if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) && OperatingConditionManager::IsOperational() )
    {
        static RateLimitedSender statusSender;
        static HamJet::RTE::Utilities::ChangeDetector5<
                    bool, bool, bool, JETfighterRequestDeniedReason, JETfighterState> keyValues( false, false, false,
                                                                                                 JETfighterRequestDeniedReason::None,
                                                                                                 JETfighterState::NotFitted );
        static HamJet::RTE::Utilities::ChangeDetectorWithTolerance<Signal> demandValue( Signal::NotFitted,
                                                                                        Signal::FromConstant( 1 ),
                                                                                        IsInRange );
        FFSStatus message( Context::PropulsionLineLocation(),
                           isEngaged,
                           _ffs.FiFiState(),
                           _pumpStationThrottleDemand,
                           // Send state of FiFiRequest Input.
                           ( IsInRange( PropulsionControlParameters::FFSFixedThrottle() ) && ( DIO::ReadInput( InputFunction::FiFiRequest ) == Discrete::On ) ),
                           requestingPumpStaionMode,
                           // Send denied reason when requesting FiFi
                           ( _requestingFiFi ? denialReason : JETfighterRequestDeniedReason::None ) );
        bool changed = false;
        keyValues.DetectChange( changed, message.FFSClutchEngaged, message.FiFiRequestInputIsActive,
                                message.RequestingPumpStationMode, message.RequestDeniedReason, message.FiFiState );
        demandValue.DetectChange( changed, message.PumpStationThrottleDemand );
        if ( statusSender.Send( &message, changed ) )
        {
            demandValue.ForceUpdate( message.PumpStationThrottleDemand );
        }
    }
}

void FFSController::HandleFiFiDemandUpdated( SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                             const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    // This is to handle the case of switching vessel leader while FiFi'ing. Ticket #9821.
    // If this is called on a tick when vessel leader has switched but it hasn't received the next FiFiDemand,
    // the sources are NeverFunctional and FiFi will be deactivated.
    // In the case of missing RemoteDemandController, it will enter ThrottleShutdown and exit FiFi.
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    if ( const auto location = Context::PropulsionLineLocation();
         IsValid( location ) )
    {
        _fifiIsAllowed = remoteDemandController.FiFiAllowed( location ).Value( false );
        _requestingFiFi = remoteDemandController.RequestingFiFi( location ).Value( false );
        // State machine will be updated on the next call to Tick()
    }
}

// PENDING: FiFi: if we ever support FiFi on CCU, this PG needs to be handled by CCU's source manager.
void FFSController::HandleFFSStatusUpdated( SystemModels::AVX3::FFSController& ffsController,
                                            const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( ffsController.Parent() == nullptr  ) ||
         ( ffsController.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    // Only interested in Updates (ignore Expiries)
    if ( eventFlags.LatchedSourceUpdated && !LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
    {
        // Synchronise the FiFiState with the leading node
        // This way if we're in an unresolvable Active-Standdown situation the non-leading node will synchronise itself.
        if ( auto peerState = ffsController.State().Value( JETfighterState::Unknown );
             _ffs.FiFiState() != peerState )
        {
            switch ( peerState )
            {
                case JETfighterState::Unavailable:
                    _ffs.PeerInUnavailable();
                    break;
                case JETfighterState::Available:
                    _ffs.PeerInAvailable();
                    break;
                case JETfighterState::Priming:
                    _ffs.PeerInPriming();
                    break;
                case JETfighterState::Active:
                    _ffs.PeerInActive();
                    break;
                case JETfighterState::PumpStationMode:
                    _ffs.PeerInPumpStationMode();
                    break;
                case JETfighterState::ThrottleShutdown:
                    _ffs.PeerInThrottleShutdown();
                    break;
                default:
                    // Do nothing
                    break;
            }
        }
    }
}

void FFSController::HandlePropulsionLineErrorListUpdated( SystemModels::AVX3::PropulsionErrorController& propulsionErrorController, const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    _pumpClutchErrorIsPresent = ( propulsionErrorController.PropulsionLineErrorList().Value().Find( [] ( const SystemModels::AVX3::ErrorListItem& error )
                                                                                                    { return error.ID == (uint8_t)PropulsionLineErrorID::JETFighterPumpClutchActive; } ) != nullptr );
    _hasRelevantPropulsionLineError = _pumpClutchErrorIsPresent ||
                                ( propulsionErrorController.PropulsionLineErrorList().Value().Find( [] ( const SystemModels::AVX3::ErrorListItem& error )
                                                                                                    { return ( error.ID == (uint8_t)PropulsionLineErrorID::ThrottleControl ) ||
                                                                                                               error.ID == (uint8_t)PropulsionLineErrorID::UncommandedGearChange ||
                                                                                                               error.ID == (uint8_t)PropulsionLineErrorID::GearboxControl ||
                                                                                                               error.ID == (uint8_t)PropulsionLineErrorID::UncommandedHighRatioChange ||
                                                                                                               error.ID == (uint8_t)PropulsionLineErrorID::HighRatioControlFailure; } ) != nullptr );

    HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Has relevant error = %s", __FUNCTION__, _hasRelevantPropulsionLineError ? "TRUE" : "FALSE");
}


bool FFSController::IsForcingGearboxNeutral()
{
    // FFS "locks" the Gearbox to 'N' whenever we are Active in a Non-Shared Engine Mode OR Pump Station Mode
    return ( _ffs.GetState() == FFSInterfaceSTM::State::NonSharedEngineMode ) || _ffs.InPumpStationMode();
}

bool FFSController::GearboxControlIsProhibited()
{
    // FFS "locks" the Gearbox to 'N' whenever we are Active in a Non-Shared Engine Mode OR Pump Station Mode
    return ( _ffs.GetState() == FFSInterfaceSTM::State::NonSharedEngineMode ) || _ffs.InPumpStationMode();
}

bool FFSController::InhibitGearboxShift( GearboxState toState )
{
    // FFS prevents shifting into Backflush when JETfightering.
    return _ffs.InActive() && ( GearboxState::Backflush == toState );
}

bool FFSController::ExternalFaultInputIsActive()
{
    // Fault is active when the FFS System Fault input signal is ACTIVE
    return DIO::ReadInput( InputFunction::FFSSystemFault ) == Discrete::On;
}

bool FFSController::PumpClutchInputFaultIsActive()
{
    // Pump clutch fault is present when FFS Pump Clutch Engaged signal is active and JETfighter is not in the ACTIVATED state.
    return ( ( DIO::ReadInput( InputFunction::FFSPumpClutchEngaged ) == Discrete::On ) && !_ffs.InActivated() );
}

bool FFSController::PumpStationThrottleDemandIsValid()
{
    return !_externalThrottleDemandIsOOR &&
           !_externalThrottleDemandTooLow &&
           !_externalThrottleDemandTooHigh;
}

bool FFSController::IsSynchronised()
{
    bool isSynchronised = true;
    if ( const auto* pthisPropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
         pthisPropulsionLine != nullptr )
    {
        if ( const auto* pffsController = pthisPropulsionLine->FFSController();
             pffsController != nullptr )
        {
            auto pumpClutchEngaged = DIO::ReadInput( InputFunction::FFSPumpClutchEngaged );
            auto pumpStationRequest = DIO::ReadInput( InputFunction::FiFiPumpStationRequest );
            isSynchronised = Synchronisation::ValueIsAligned( _ffs.FiFiState(),
                                                              pffsController->State().Latched() ) &&
                             // If fail to read input, stay NOT sync. Systems approved.
                             IsValid( pumpClutchEngaged ) &&
                             Synchronisation::ValueIsAligned( pumpClutchEngaged == Discrete::On,
                                                              pffsController->FFSClutchEngaged().Latched() ) &&
                             // If fail to read input, stay NOT sync. NotFitted is OK. Systems approved.
                             IsValid( pumpStationRequest ) &&
                             Synchronisation::ValueIsAligned( pumpStationRequest == Discrete::On,
                                                              pffsController->RequestingPumpStationMode().Latched() );
        }
        else
        {
            // FFSController is not fitted = OK
        }
    }
    else
    {
        // We can't compare for Synchronisation
        // Bad system model... we have a bigger problem.
    }
    return isSynchronised;
}

void FFSOutputController::SetOutput( OutputID output, bool value )
{
    _ffsOutputs[(uint_fast8_t)output].Active = value;
    // The value will get written to the actual physical output (if fitted) at the next call to UpdateAll()
    // This is called by the FFSController Tick()
}

void FFSOutputController::ResetAll()
{
    for ( auto& output : _ffsOutputs )
    {
        output.Active = false;
    }
}
