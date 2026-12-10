/// Hydraulic Power Manager is a static class for monitoring the
/// presence/absence of Hydraulic Power.
/// PENDING - Shouldn't this be a Monitor? It doesn't actually manage the hydraulic power
///

// Includes
#include "HydraulicPowerManager.h"
#include "PropulsionControlParameters.h"
#include "EngineStateManager.h"
#include "PowertrainOutput.h"
#include "GearboxManager.h"
#include "Context.h"
#include "OperatingConditionManager.h"
#include "Utilities.h"

#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;


// Global data

// Local data
// START with Hydraulic Power ABSENT
bool HydraulicPowerManager::_hydraulicPowerIsPresent = false;

JetShaftRPM HydraulicPowerManager::_shaftSpeed = JetShaftRPM{ RPM::Error };
PressureShort HydraulicPowerManager::_jhpuPressure;
GearboxState HydraulicPowerManager::_gearboxFeedback;


// Class Implementation

const char* HydraulicPowerManager::ParametersAreSupported( const HydraulicPowerManagerConfiguration& config )
{
    if ( Utilities::ElectricMachineIsFitted( config.PropulsionType ) )
    {
        if ( ( config.Method == HydraulicPowerDetectionMethod::GearboxFeedback ) ||
             ( config.Method == HydraulicPowerDetectionMethod::EngineRunningInput ) ||
             ( config.Method == HydraulicPowerDetectionMethod::EngineRPMInput ) )
        {
            // Gearbox Feedback could be allowed if this code changes to use the Shaft Engagement instead.
            // However that will behave incorrectly in Zero Thrust Electric Stop, without further work,
            // and during unmatched transition as the shaft may briefly spin-down but we continue to report
            // shaft engagement = Drive
            return "Cannot use Gearbox or Engine based Hydraulic Power Detection with an Electric Machine";
        }
    }

    if ( config.GearboxIsFitted )
    {
        if ( ( config.Method == HydraulicPowerDetectionMethod::EngineRunningInput ) ||
             ( config.Method == HydraulicPowerDetectionMethod::EngineRPMInput ) )
        {
            return "Cannot use Engine based Hydraulic Power Detection with a Gearbox";
        }
    }
    else
    {
        if ( config.Method == HydraulicPowerDetectionMethod::GearboxFeedback )
        {
            return "Cannot use Gearbox based Hydraulic Power Detection without a Gearbox";
        }
    }

    // Otherwise, all good:
    return nullptr;
}

void HydraulicPowerManager::Init()
{
    // START with Hydraulic Power ABSENT
    _hydraulicPowerIsPresent = false;

    _shaftSpeed.Value = RPM::Error;
    _jhpuPressure = PressureShort::Error;
    _gearboxFeedback = GearboxState::Unknown;
}

void HydraulicPowerManager::Tick()
{
    // If we're not Operational then we NEVER have Hydraulic Pressure (and we can bang out early)
    // PENDING - That isn't strictly true - we _will_ have hydraulic pressure during jet-setup.
    if ( !OperatingConditionManager::IsOperational() )
    {
        _hydraulicPowerIsPresent = false;
        return;
    }

    switch ( PropulsionControlParameters::HydraulicPowerDetectionMethod() )
    {
    case HydraulicPowerDetectionMethod::JetShaftRPMInput:
        if ( IsInRange( PropulsionControlParameters::JetShaftSpeedThreshold() ) )
        {
            // A high enough Shaft RPM only counts for Hydraulic Pressure when the Gearbox State results in the Hydraulic Pump being engaged
            // NOTE: There is a small amount of Hydraulic Pressure produced when in Backflush, but not enough to move the Jet
            DetermineHydraulicPowerPresence( IsInRange( _shaftSpeed ),
                                             ( _shaftSpeed >= PropulsionControlParameters::JetShaftSpeedThreshold() ) &&
                                             PowertrainOutput::Controller().ExpectForwardJetShaftRotation() );
        }
        else
        {
            // Bad Set-Up - ASSUME Hydraulic Power is present - it is safer to falsely indicate 'Stuck' than to mask non-movement
            _hydraulicPowerIsPresent = true;
        }
        break;

    case HydraulicPowerDetectionMethod::HydraulicPressureInput:
        if ( IsInRange( PropulsionControlParameters::JetHydraulicOilPressureThreshold() ) )
        {
            DetermineHydraulicPowerPresence( IsInRange( _jhpuPressure ),
                                                        _jhpuPressure >= PropulsionControlParameters::JetHydraulicOilPressureThreshold() );
        }
        else
        {
            // Bad Set-Up - ASSUME Hydraulic Power is present - it is safer to falsely indicate 'Stuck' than to mask non-movement
            _hydraulicPowerIsPresent = true;
        }
        break;

    case HydraulicPowerDetectionMethod::EngineRunningInput:
        {
            const EngineStateManager::EngineState ecuState = EngineStateManager::ECUBasedEngineState();
            if ( ecuState != EngineStateManager::EngineState::NotFitted )
            {
                DetermineHydraulicPowerPresence( ecuState != EngineStateManager::EngineState::Error,
                                                 ecuState == EngineStateManager::EngineState::IsRunning );
            }
            else
            {
                // Bad Set-Up - ASSUME Hydraulic Power is present - it is safer to falsely indicate 'Stuck' than to mask non-movement
                _hydraulicPowerIsPresent = true;
            }
        }
        break;

    case HydraulicPowerDetectionMethod::EngineRPMInput:
        {
            RPM ecuRPM = EngineStateManager::ECUBasedEngineRPM();
            // May be: An In Range value if the RPM Input is fitted and In Range
            // An Out of Range value if the RPM Input is fitted and not In Range (and the ECUBasedEngineState will be Error)
            // Running/Stopped/NotFitted/Error if the RPM Input is not fitted but the state input is, to reflect the RPM version of the EngineState.
            if ( ( ecuRPM != RPM::NotFitted ) &&
                 ( ecuRPM != RPM::Error ) )
            {
                DetermineHydraulicPowerPresence( ( IsInRange( ecuRPM ) || ( ecuRPM == RPM::Running ) || ( ecuRPM == RPM::Stopped ) ),
                                                 EngineStateManager::ECUBasedEngineState() == EngineStateManager::EngineState::IsRunning );
            }
            else
            {
                // Bad Set-Up - ASSUME Hydraulic Power is present - it is safer to falsely indicate 'Stuck' than to mask non-movement
                _hydraulicPowerIsPresent = true;
            }
        }
        break;

    case HydraulicPowerDetectionMethod::GearboxFeedback:
        if ( _gearboxFeedback != GearboxState::NotFitted )
        {
            // NOTE: There is a small amount of Hydraulic Pressure produced when in Backflush, but not enough to move the Jet
            DetermineHydraulicPowerPresence(IsValid(_gearboxFeedback), ( _gearboxFeedback == GearboxState::Drive ) ||
                                                                       ( _gearboxFeedback == GearboxState::AutoDrive ) );
        }
        else
        {
            // Bad Set-Up - ASSUME Hydraulic Power is present - it is safer to falsely indicate 'Stuck' than to mask non-movement
            _hydraulicPowerIsPresent = true;
        }
        break;

    case HydraulicPowerDetectionMethod::NotFitted:
        // We're not detecting it AT ALL - i.e. - "WE DON'T CARE!!!"
        // This will effectively MASK all JCU 'Stuck' Faults...
        _hydraulicPowerIsPresent = false;
        break;

    default:
        // Bad Set-Up - ASSUME Hydraulic Power is present - it is safer to falsely indicate 'Stuck' than to mask non-movement
        _hydraulicPowerIsPresent = true;
        break;
    }
}


void HydraulicPowerManager::HandleNewParametersLoaded()
{
    // Just re-initialise...
    // It is safe to call this at any time
    Init();
}

void HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering& owner, const SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    // Actually, we're only interested in the RPM...
    _shaftSpeed.Value = owner.ShaftSpeed().Value( RPM::Error );
}

void HydraulicPowerManager::HandleJetHydraulicOilSensorsUpdated( JetReverse& owner, const SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( owner.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    // Actually, we're only interested in the JHPU Pressure...
    _jhpuPressure = owner.HydraulicOilPressure().Value( PressureShort::Error );
}

void HydraulicPowerManager::HandleControlGearboxFeedbackUpdated( Gearbox& gearbox, const SourceEvents& eventFlags )
{
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( gearbox.Parent()->BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }

    _gearboxFeedback = gearbox.ControlGearboxFeedback().Value( GearboxState::Unknown );
}

void HydraulicPowerManager::DetermineHydraulicPowerPresence( bool inputIsInRange, bool inputIsAboveThreshold )
{
    static bool inputWasInRange = true;
    static uint_fast8_t count = 0;

    if ( inputIsInRange )
    {
        inputWasInRange = true;
        if ( inputIsAboveThreshold )
        {
            // Debounce PRESENCE
            if ( count < ( PropulsionControlParameters::HydraulicPowerTimeThreshold() / HydraulicPowerPollTime) )
            {
                count++;
            }
            else
            {
                // Good to GO!
                _hydraulicPowerIsPresent = true;
            }
        }
        else
        {
            if ( !_hydraulicPowerIsPresent )
            {
                // Never got to 'Present' - reset the PRESENCE debounce...
                count = 0;
            }
            else
            {
                // Debounce ABSENCE
                if ( count > 0 )
                {
                    if ( count > ( _HydraulicPowerAbsentTimeThreshold / HydraulicPowerPollTime) )
                    {
                        count = ( _HydraulicPowerAbsentTimeThreshold / HydraulicPowerPollTime);
                    }
                    count--;
                }
                else
                {
                    // No hydraulic power :-(
                    _hydraulicPowerIsPresent = false;
                }
            }
        }
    }
    else
    {
        if ( !inputWasInRange )
        {
            // Just gone Out-Of-Range - restart the count
            count = 0;
        }
        if ( count < ( _HydraulicPowerInvalidTimeThreshold / HydraulicPowerPollTime) )
        {
            count++;
        }
        else
        {
            // ASSUME Hydraulic Power is present - it is safer to falsely indicate 'Stuck' than to mask non-movement
            _hydraulicPowerIsPresent = true;
        }
        inputWasInRange = false;
    }
}
