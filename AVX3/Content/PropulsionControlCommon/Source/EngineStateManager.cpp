/// EngineStateManager.
///
/// Static class for monitoring and controlling the state of the engine.
///

// Includes
#include "EngineStateManager.h"
#include "ShaftBrakeManager.h"
#include "PropulsionControlParameters.h"
#include "PropulsionOutputController.h"
#include "InterlockOverrideMonitor.h"
#include "Context.h"
#include "DIO.h"

#include "HJTypes/Types.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;

// Global data

// Local data
HWMap::InputPin EngineStateManager::_engineRunningStatePin = static_cast<HWMap::InputPin>(HWMap::ChannelNone);
PulseSequenceBasedRPMSensor EngineStateManager::_enginePulseRPMSensor;
HWMap::InputPin EngineStateManager::_engineInLocalStatePin = static_cast<HWMap::InputPin>( HWMap::ChannelNone );

bool EngineStateManager::_engineStartEnable = false;
bool EngineStateManager::_gearboxDemandingNeutral = false;
bool EngineStateManager::_gearboxFeedbackNeutral = false;
bool EngineStateManager::_demandOrControlInputAtZero = false;
bool EngineStateManager::_idleThrottle = false;
HJTypes::PercentageLowShorter EngineStateManager::_minimumThrottle = HJTypes::PercentageLowShorter::Error;

bool EngineStateManager::_indicateEngineStartInhibited = false;

EngineStateManager::EngineState EngineStateManager::_ecuBasedEngineState = EngineStateManager::EngineState::NotFitted;
EngineStateManager::EngineState EngineStateManager::_jetRPMBasedEngineState = EngineStateManager::EngineState::NotFitted;
EngineStateManager::EngineState EngineStateManager::_jhpuBasedEngineState = EngineStateManager::EngineState::NotFitted;

HamJet::RTE::Timing::ExpiryTimer EngineStateManager::_checkEngineStateDelayTimer;

ChangeDetector<bool> EngineStateManager::_engineInLocal( false );
// Keep the Ignition enabled on startup
bool EngineStateManager::_engineIgnition{ true };
bool EngineStateManager::_engineStart{ false };
bool EngineStateManager::_attemptedEngineStopAtLeastOnce{ false };

// Class Implementation
void EngineStateManager::Init( HWMap::InputPin engineRunningStatePin,
                               HWMap::CaptureChannel engineRPMSensorChannel,
                               HWMap::InputPin engineInLocalStatePin )
{
    _DEBUG_ASSERT_( engineRunningStatePin != static_cast<HWMap::InputPin>( HWMap::ChannelNone ) );
    _DEBUG_ASSERT_( engineRPMSensorChannel != static_cast<HWMap::CaptureChannel >( HWMap::ChannelNone ) );
    _DEBUG_ASSERT_( engineInLocalStatePin != static_cast<HWMap::InputPin>( HWMap::ChannelNone ) );

    _engineRunningStatePin = engineRunningStatePin;
    _engineInLocalStatePin = engineInLocalStatePin;

    _enginePulseRPMSensor.Assign( engineRPMSensorChannel );

    // _engineStartEnable defaults to false until we know it is safe to start the engine
    _engineStartEnable = false;
    // _indicateEngineStartInhibited defaults to false until we know that we need to indicate it
    _indicateEngineStartInhibited = false;
}

const char* EngineStateManager::ParametersAreSupported( EngineStateManagerParameterData& parameters,
                                                        EngineStateManagerConfigurationData& configuration )
{
    if ( configuration.EngineStateInputIsFitted &&
         configuration.EngineSpeedInputIsFitted )
    {
        return "Engine State Manager: Cannot have both Engine State and Engine Speed Inputs fitted";
    }
    return nullptr;
}

void EngineStateManager::HandleNewParametersLoaded()
{
    _enginePulseRPMSensor.Configure( PropulsionControlParameters::EngineRPMIntervalsPerRevolution() );
}

void EngineStateManager::UpdateEngineRPMSensor()
{
    // If the Engine Speed Input is not Fitted, then the EngineRPMIntervalsPerRevolution should also be NotFitted.
    // In this case, the Sensor will be Invalidated on Update, which is effectively the same as never updating it.
    // Additionally, the sensor value is never accessed if Not Fitted, so even in the unexpected scenario where
    // the sensor is configured, it won't make a difference. So there's no need for any extra check here.
    _enginePulseRPMSensor.Update();
}

void EngineStateManager::UpdateECUBasedEngineState()
{
    EngineState priorEngineState = _ecuBasedEngineState;
    if ( PropulsionControlParameters::EngineSpeedInputIsFitted() )
    {
        // The Sensor is updated on a higher-rate Update function
        const HJTypes::RPM engineRPM = _enginePulseRPMSensor.Value();

        if ( IsInRange( engineRPM ) )
        {
            _ecuBasedEngineState = ( engineRPM > 0 ) ? EngineState::IsRunning : EngineState::IsStopped;
        }
        else
        {
            // Signal is faulty. Set to Error and we fall
            // back to use jet based engine state.
            _ecuBasedEngineState = EngineState::Error;
        }
    }
    else if ( PropulsionControlParameters::EngineStateInputIsFitted() )
    {
        bool engineIsRunning = false;
        if ( HAL::ReadPin( _engineRunningStatePin, engineIsRunning, true ) )
        {
            _ecuBasedEngineState = engineIsRunning ? EngineState::IsRunning : EngineState::IsStopped;

        }
        else
        {
            // Read fails. Set to Error and we fall back to
            // use jet based engine state.
            _ecuBasedEngineState = EngineState::Error;
        }
    }
    else
    {
        _ecuBasedEngineState = EngineState::NotFitted;
    }

    if ( priorEngineState != _ecuBasedEngineState )
    {
        UpdateEngineStartEnable();
    }
}

void EngineStateManager::Tick()
{
    if ( _checkEngineStateDelayTimer.IsExpired() )
    {
        _checkEngineStateDelayTimer.Stop();
        UpdateEngineStartEnable();
    }

    // Update engine local pin state.
    // On read failure, set to false.
    bool pinState = false;
    HAL::ReadPin( _engineInLocalStatePin, pinState, true );

    bool changed = false;
    _engineInLocal.DetectChange( changed, pinState );
    if ( changed )
    {
        EngineInLocalChanged();
    }
}

void EngineStateManager::HandleJetControlSteeringFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    static bool assumeRunning = false;
    static bool engineWasRunning = false;
    EngineState priorEngineState = _jetRPMBasedEngineState;
    JetShaftRPM jetShaftRPM = JetShaftRPM{ owner.ControlShaftSpeed() };

    if ( assumeRunning )
    {
        // PENDING: Check timeout here.
        //          Timeout is hard-coded to be infinite for now. This means we never recheck and
        //          leave the state to be at Running. This timeout will be a parameter.

        // PENDING: TODO: On recheck, if jet shaft RPM is still less than minimum running speed, set to Stopped State.
        // Else leave the state set to Running.
    }
    else
    {
        if ( IsInRange( jetShaftRPM ) && IsInRange( PropulsionControlParameters::JetShaftSpeedThreshold() ) )
        {
            if ( jetShaftRPM >= PropulsionControlParameters::JetShaftSpeedThreshold() )
            {
                // Shaft is running at >= minimum jet shaft speed, engine must be running
                _jetRPMBasedEngineState = EngineState::IsRunning;
            }
            else if ( jetShaftRPM.Value > 0 )
            {
                // jetShaftRPM is not zero but less than minimum speed.
                // If engine was running, wait for timeout then recheck jet shaft RPM.
                // PENDING: start timer here when engine was running.
                assumeRunning = engineWasRunning;
            }
            else
            {
                // jet shaft RPM is 0
                if ( PropulsionControlParameters::GearboxInterfaceIsFitted() &&
                    _gearboxDemandingNeutral &&
                        engineWasRunning )
                {
                    // Gear is in neutral and engine was running. Wait for timeout then recheck jet shaft RPM.
                    // PENDING: start timer here.
                    assumeRunning = true;
                }
                else
                {
                    _jetRPMBasedEngineState = EngineState::IsStopped;
                }
            }
        }
        else if ( jetShaftRPM.Value == HJTypes::RPM::NotFitted )
        {
            _jetRPMBasedEngineState = EngineState::NotFitted;
        }
        else
        {
            // Invalid RPM. Set engine state to Error and we fall
            // back to use JHPU oil pressure based engine state.
            _jetRPMBasedEngineState = EngineState::Error;
        }
    }

    if ( priorEngineState != _jetRPMBasedEngineState )
    {
        engineWasRunning = ( _jetRPMBasedEngineState == EngineState::IsRunning);
        UpdateEngineStartEnable();
    }
}

void EngineStateManager::HandleJetHydraulicOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    static bool assumeRunning = false;
    static bool engineWasRunning = false;
    const EngineState priorEngineState = _jhpuBasedEngineState;
    HJTypes::PressureShort hydraulicOilPressure = owner.HydraulicOilPressure().Value( HJTypes::PressureShort::Error );

    if ( assumeRunning )
    {
        // PENDING: Check timeout here.
        //          Timeout is hard-coded to be infinite for now. This means we never recheck and
        //          leave the state to be at Running. This timeout will be a parameter.
    }
    else
    {
        if ( IsInRange( hydraulicOilPressure ) && IsInRange( PropulsionControlParameters::JetHydraulicOilPressureThreshold() ) )
        {
            if ( hydraulicOilPressure >= PropulsionControlParameters::JetHydraulicOilPressureThreshold() )
            {
                // oil pressure is good, engine must be running
                _jhpuBasedEngineState = EngineState::IsRunning;
            }
            else
            {
                // not enough pressure
                if ( PropulsionControlParameters::GearboxInterfaceIsFitted() &&
                    _gearboxDemandingNeutral &&
                        engineWasRunning )
                {
                    // Gear is in neutral and engine was running.
                    // PENDING: Wait for timeout then recheck the oil pressure. Start timer here.
                    assumeRunning = true;
                }
                else
                {
                    _jhpuBasedEngineState = EngineState::IsStopped;
                }
            }

        }
        else if ( hydraulicOilPressure == HJTypes::PressureShort::NotFitted )
        {
            _jhpuBasedEngineState = EngineState::NotFitted;
        }
        else
        {
            // Invalid oil pressure. Set engine state to Error.
            _jhpuBasedEngineState = EngineState::Error;
        }
    }

    if ( priorEngineState != _jhpuBasedEngineState )
    {
        engineWasRunning = ( _jhpuBasedEngineState == EngineState::IsRunning );
        UpdateEngineStartEnable();
    }
}

void EngineStateManager::HandleRemotePropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    bool demandOrControlInputAtZero = _demandOrControlInputAtZero;

    if ( HJTypes::Discrete::On == PropulsionOutputController::ControlMethodIsThrustVector() )
    {

        // In Thrust Vector
        // Update for Thrust Vector Demand
        const auto xDemand = remoteDemandController.RemoteXDemand( Context::PropulsionLineLocation() ).Value( HJTypes::PercentageBipolar::Error );

        demandOrControlInputAtZero = ( Zero<HJTypes::PercentageBipolar> == xDemand ) ||
                                     ( HJTypes::PercentageBipolar::NotFitted == xDemand );
    }
    else
    {
        // Not in Thrust Vector
        // Update for Control Input
        demandOrControlInputAtZero = remoteDemandController.ControlInputAtZeroSpeedPosition( Context::PropulsionLineLocation() ).Value( false );
    }

    if ( demandOrControlInputAtZero != _demandOrControlInputAtZero )
    {
        _demandOrControlInputAtZero = demandOrControlInputAtZero;
        UpdateEngineStartEnable();
    }
}

void EngineStateManager::HandlePropulsionOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
        ( propulsionOutputController.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    bool idleThrottle = PropulsionOutputController::EngineThrottleIsIdle();

    if ( _idleThrottle != idleThrottle )
    {
        _idleThrottle = idleThrottle;
        UpdateEngineStartEnable();
    }
}

void EngineStateManager::HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
        ( propulsionOutputController.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    bool gearboxDemandingNeutral = propulsionOutputController.PhysicalGearboxOutput().Equals( HJTypes::GearboxState::Neutral ) ||
                                   propulsionOutputController.PhysicalGearboxOutput().Equals( HJTypes::GearboxState::AutoNeutral );
    if ( _gearboxDemandingNeutral != gearboxDemandingNeutral )
    {
        _gearboxDemandingNeutral = gearboxDemandingNeutral;
        UpdateEngineStartEnable();
    }
}

void EngineStateManager::HandleControlGearboxFeedbackUpdated( HamJet::Models::SystemModels::AVX3::Gearbox & gearbox,
                                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( gearbox.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    bool gearboxFeedbackNeutral = gearbox.ControlGearboxFeedback().Equals( HJTypes::GearboxState::Neutral ) ||
                                  gearbox.ControlGearboxFeedback().Equals( HJTypes::GearboxState::AutoNeutral );
    if ( _gearboxFeedbackNeutral != gearboxFeedbackNeutral )
    {
        if ( !gearboxFeedbackNeutral && IsInRange( PropulsionControlParameters::CheckEngineStateDelay() ) )
        {
            _checkEngineStateDelayTimer.Start( PropulsionControlParameters::CheckEngineStateDelay() );
        }

        _gearboxFeedbackNeutral = gearboxFeedbackNeutral;
        UpdateEngineStartEnable();
    }
}

void EngineStateManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                  OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    if ( current == OperatingConditionSTM::State::Stopped )
    {
        _attemptedEngineStopAtLeastOnce = false;
    }
}

bool EngineStateManager::EngineStartInhibitedFaultIsPresent()
{
    // Raise a fault when indicate is true and engine start is inhibited.
    return ( _indicateEngineStartInhibited && !_engineStartEnable );
}

HJTypes::RPM EngineStateManager::ECUBasedEngineRPM()
{
    if ( PropulsionControlParameters::EngineSpeedInputIsFitted() )
    {
        return _enginePulseRPMSensor.Value();
    }
    else
    {
        switch ( _ecuBasedEngineState )
        {
            case EngineState::IsRunning:
                return HJTypes::RPM::Running;
            case EngineState::IsStopped:
                return HJTypes::RPM::Stopped;
            case EngineState::Error:
                return HJTypes::RPM::Error;
            case EngineState::NotFitted:
            default:
                return HJTypes::RPM::NotFitted;
        }
    }
}

bool EngineStateManager::TryToStartEngine()
{
    _engineIgnition = true;
    // This requires an Engine Speed Input so we know that it has started.
    // Note that we can't just use the _ecuBasedEngineState here as while the starter is running
    // it may look like the Engine is running when it's actually not. We need to check that we've actually hit the IdleRPM,
    // which should only happen once the Engine has actually spun up.
    if ( PropulsionControlParameters::EngineSpeedInputIsFitted() )
    {
        constexpr auto tolerance = Convert::ConstantTo<HJTypes::RPM>( 50 );
        // The IdleRPM is given in terms of the Jet Shaft, so apply the Gearbox Ratio to compare correctly
        // Always valid to use the Drive Gearbox Ratio here, as idle jet-shaft RPMs are specified assuming Drive
        const auto rpmAtJetShaft = GearboxMechanics::JetShaftFromInputShaftRPM( EngineRPM{ _enginePulseRPMSensor.Value() }, HJTypes::GearboxState::Drive );
        const bool engineHasStarted = IsWithinToleranceOrAbove( rpmAtJetShaft.Value, PropulsionControlParameters::IdleRPM().Value, tolerance );
        _engineStart = !engineHasStarted;
        return engineHasStarted;
    }
    else
    {
        // Not supported, give up immediately
        _engineStart = false;
        return true;
    }
}

bool EngineStateManager::TryToStopEngine()
{
    // Disable the Ignition until the engine is stopped, but be sure to re-enable it after!
    // If the Engine State is Error or NoInputs, just give up immediately.
    bool engineIsStopped = ( _ecuBasedEngineState != EngineState::IsRunning );
    _engineIgnition = engineIsStopped;
    _engineStart = false;

    // Set the flag to true even if the engine hasn't actually stopped yet - the intent
    // is to require the first engine start by the operator, so it's sufficient that we tried to stop the engine.
    // Note that this is only ever set to false again on power cycle
    _attemptedEngineStopAtLeastOnce = true;

    return engineIsStopped;
}

void EngineStateManager::RestoreNormalIgnition()
{
    _engineIgnition = true;
    _engineStart = false;
}

void EngineStateManager::UpdateEngineStartEnable()
{
    if ( !DIO::OutputIsFitted( HJTypes::OutputFunction::EngineStartInterlock ) )
    {
        // Do nothing
        return;
    }

    // Determine whether we should enable engine start
    // Safe to start the engine when: [PCU.vsd : Act Engine Management]
    // # Interlocks Overridden therefore uninhibited [SID-4-15010] or (
    // # Gearbox is not fitted or ( Gearbox is demanding neutral and in neutral )
    // # PCU Demanding idle throttle
    // # ( Control input is at Zero Speed position #7416 ) or
    // # In Advanced Controls ( ie, Thrust Vector is what the p-lines knows ) and thrust vector demand is at zero )
    //
    _engineStartEnable = ( InterlockOverrideMonitor::IsInterlockOverrideActive() ||
                           ( ( !PropulsionControlParameters::GearboxInterfaceIsFitted() ||
                                   ( PropulsionControlParameters::GearboxInterfaceIsFitted() &&
                                     _gearboxDemandingNeutral && _gearboxFeedbackNeutral ) ) &&
                             _idleThrottle &&
                             _demandOrControlInputAtZero ) );

    // Set output: We expect this to succeed (as we have checked above) however we can't do anything if it fails.
    // Note the inversion here: The Start Interlock Function is Active when Engine Start is not Enabled.
    // PENDING: The return value could be inspected for "no pin implements this function" to avoid calling OutputIsFitted,
    // with a bit of a reshuffle.
    (void)DIO::WriteOutputDeferred( HJTypes::OutputFunction::EngineStartInterlock, !_engineStartEnable );

    // Raise a fault. See PCU.vsd - Act Engine Management - Engine Start Inhibit HMI
    // Make sure to mask while the Gearbox is Engaging, plus the Check Engine Delay afterwards
    const bool gearboxIsEngaging = ( !_gearboxDemandingNeutral && _gearboxFeedbackNeutral );
    const bool waitingForShaftToSpin = ( gearboxIsEngaging || _checkEngineStateDelayTimer.IsRunning() );

    // Mask the "Engine Start Inhibited" notification whenever the "InputBrakeEngaged" is ACTIVE in all Shaft Brake Modes
    _indicateEngineStartInhibited = ( !InterlockOverrideMonitor::IsInterlockOverrideActive() &&
                                      !waitingForShaftToSpin &&
                                      !EngineIsRunning() &&
                                      !ShaftBrakeManager::IsShaftBrakeEngaged() );
}

EngineStateManager::EngineState EngineStateManager::State()
{
    // Determine which jet based engine state to use
    EngineState jetEngineState = EngineState::NotFitted;
    if ( IsValid( _jetRPMBasedEngineState ) && IsValid( _jhpuBasedEngineState ) )
    {
        if ( ( _jetRPMBasedEngineState == EngineState::IsRunning ) || ( _jhpuBasedEngineState == EngineState::IsRunning ) )
        {
            // If one says running, engine is running.
            jetEngineState = EngineState::IsRunning;
        }
        else
        {
            // jetRPMBased takes priority
            jetEngineState = _jetRPMBasedEngineState;
        }
    }
    else if ( IsValid( _jetRPMBasedEngineState ) )
    {
        // jetRPMBased takes priority
        jetEngineState = _jetRPMBasedEngineState;
    }
    else
    {
        jetEngineState = _jhpuBasedEngineState;
    }

    // Use ECU based Engine State if available. Otherwise use jet based engine state.
    EngineState engineState = EngineState::Error;
    if ( IsValid( _ecuBasedEngineState ) )
    {
        engineState = _ecuBasedEngineState;
    }
    else if ( IsValid( jetEngineState ) )
    {
        engineState = jetEngineState;
    }
    else if ( _ecuBasedEngineState == jetEngineState )
    {
        // Both the same (NotFitted, NotFitted) or (Error, Error), just return it
        engineState = _ecuBasedEngineState;
    }
    else
    {
        // Left as Error. States must be (NotFitted, Error)
    }

    return engineState;
}

bool EngineStateManager::IsValid( EngineState engineState )
{
    return ( ( engineState != EngineState::NotFitted ) && ( engineState != EngineState::Error ) );
}
