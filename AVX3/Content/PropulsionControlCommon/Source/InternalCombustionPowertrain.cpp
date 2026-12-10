/// A model of a physical Internal Combustion Powertrain, consisting of an Engine mated to a Gearbox.
/// Maps Jet Shaft RPM and Gear demands to the actual outputs for these components.
/// Contains an Engine RPM Closed-Loop controller.
///

#include "InternalCombustionPowertrain.h"
#include "PropulsionControlParameters.h"
#include "EngineStateManager.h"
#include "JetModelManager.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using AVX3::PropulsionControl::InternalCombustionPowertrain;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;

void InternalCombustionPowertrain::Configure( RPM maximumRPMCompensation,
                                              TimeInterval timeStep,
                                              GainLow proportional,
                                              GainLow integral,
                                              Gain antiWindup )
{
    if ( IsInRange( maximumRPMCompensation ) &&
         IsInRange( timeStep ) )
    {
        _maximumRPMCompensation = Convert::ToFloat( maximumRPMCompensation );

        auto inRangeFloatOrZero = []( auto value ) -> float
        {
            return IsInRange( value ) ?
                Convert::ToFloat( value ) :
                0.0f;
        };

        _throttleController.Init( inRangeFloatOrZero( proportional ),
                                  inRangeFloatOrZero( integral ),
                                  inRangeFloatOrZero( antiWindup ),
                                  Convert::ToFloat( timeStep ) );
    }
    else
    {
        _maximumRPMCompensation = 0.0f;
        _throttleController.Disable();
    }
}

void InternalCombustionPowertrain::Set( JetShaftRPM jetShaftRPMDemand,
                                        EngineRPM engineRPMFeedback,
                                        bool limitToDieselOnly, HJTypes::GearboxState gear )
{
    // Note that the demand we are given is at the Jet Shaft.
    // We need to apply the Gearbox Ratio to figure out the Engine RPM to demand.
    _engineRPMDemand.Value = GearboxMechanics::InputShaftFromJetShaftRPM( jetShaftRPMDemand, gear ).Value;

    // If the Demand is close to Idle, set to Idle.
    // Without this a poorly tuned controller, or Parameters that don't match the real Diesel Engine,
    // may hold the output high, which means that we won't be able to enter setup in order to fix it!
    // This also handles the case where the demand is below the Diesel Idle, which can be the case during Transitions to Electric.
    if ( HamJet::Types::IsInRange( jetShaftRPMDemand.Value ) &&
        !JetMechanics::IsAtIdle( jetShaftRPMDemand, JetShaftRPM{ PropulsionControlParameters::InternalCombustionIdleRPMDeadband() } ) )
    {
        const auto idleRPM = PropulsionControlParameters::IdleRPM();
        const auto maximumDieselRPM = PropulsionControlParameters::MaximumDieselOnlyRPM();
        const auto maximumAvailableRPM = ( limitToDieselOnly && IsInRange( maximumDieselRPM ) ) ?
            maximumDieselRPM :
            PropulsionControlParameters::MaximumRPM();

        // If there is an issue with the sensor we may see 0 RPM (which is InRange)...
        // So also ensure that the engine is running as well.
        // Still drive Open Loop even if we don't think the engine is running, as we could be wrong.
        if ( EngineStateManager::EngineIsRunning() &&
             IsInRange( engineRPMFeedback.Value ) &&
             IsInRange( idleRPM ) &&
             IsInRange( maximumAvailableRPM ) )
        {
            // Control the engine in terms of engine RPM, and then get the throttle from the JetModel as the last step.
            // This should handle non-linear throttle curves better than controlling the throttle output directly.
            const EngineRPM idleEngineRPM{ GearboxMechanics::InputShaftFromJetShaftRPM( JetShaftRPM{ idleRPM }, gear ).Value };
            const EngineRPM maximumEngineRPM{ GearboxMechanics::InputShaftFromJetShaftRPM( JetShaftRPM{ maximumAvailableRPM }, gear ).Value };

            const EngineRPM engineRPM = StepEngineController( Convert::ToFloat( _engineRPMDemand.Value ),
                                                              Convert::ToFloat( engineRPMFeedback.Value ),
                                                              Convert::ToFloat( idleEngineRPM.Value ),
                                                              Convert::ToFloat( maximumEngineRPM.Value ) );

            const JetShaftRPM jetShaftRPM = GearboxMechanics::JetShaftFromInputShaftRPM( engineRPM, gear );
            EnginePhysicalThrottle = JetModelManager::ShaftRPMToEngineThrottle( jetShaftRPM );
        }
        else
        {
            _throttleController.Reset();
            _rpmCompensation = 0.0f;

            // Just use the Open Loop lookup, but still limit to the maximum available if possible
            if ( IsInRange( maximumAvailableRPM ) )
            {
                jetShaftRPMDemand = Min( jetShaftRPMDemand, maximumAvailableRPM );
            }
            EnginePhysicalThrottle = JetModelManager::ShaftRPMToEngineThrottle( jetShaftRPMDemand );
        }
    }
    else
    {
        SetIdle();
    }
}

void InternalCombustionPowertrain::SetIdle()
{
    _engineRPMDemand = EngineRPM{ RPM::NotFitted };
    EnginePhysicalThrottle.Value = PercentageUnipolar::Minimum;
    _throttleController.Reset();
    _rpmCompensation = 0.0f;
}

RPMUnipolarCoarse InternalCombustionPowertrain::RPMDemand() const
{
    return Convert::TypeTo<RPMUnipolarCoarse>( _engineRPMDemand.Value );
}

RPMBipolarCoarse InternalCombustionPowertrain::RPMError() const
{
    return Convert::FloatTo<RPMBipolarCoarse>
        ( _throttleController.Proportional().Error(), true );
}

RPMBipolarCoarse InternalCombustionPowertrain::ProportionalTerm() const
{
    return Convert::FloatTo<RPMBipolarCoarse>
        ( _throttleController.Proportional().ControlVariable(), true );
}

RPMBipolarCoarse InternalCombustionPowertrain::IntegralTerm() const
{
    return Convert::FloatTo<RPMBipolarCoarse>
        ( _throttleController.Integral().ControlVariable(), true );
}

RPMBipolarCoarse InternalCombustionPowertrain::TotalContribution() const
{
    return Convert::FloatTo<RPMBipolarCoarse>
        ( _rpmCompensation, true );
}

AVX3::EngineRPM InternalCombustionPowertrain::StepEngineController( float engineRPMDemand, float engineRPMFeedback,
                                                                    float minimumEngineRPM, float maximumEngineRPM )
{
    engineRPMDemand = Limit( engineRPMDemand, minimumEngineRPM, maximumEngineRPM );

    // Keep the controller limited to the maximum amount of fine tuning allowed,
    // which will keep all terms and the total output within these limits.
    const auto negativeRPMCompensationLimit = -1.0f * _maximumRPMCompensation;
    const auto positiveRPMCompensationLimit = _maximumRPMCompensation;
    const auto rpmCompensation = _throttleController.Step( engineRPMDemand, engineRPMFeedback,
                                                           positiveRPMCompensationLimit, negativeRPMCompensationLimit,
                                                           _rpmCompensation );

    const auto fineTunedRPMDemand = ( IsFinite( rpmCompensation ) ) ?
        engineRPMDemand + rpmCompensation :
        engineRPMDemand;

    const auto inRangeRPMDemand = Limit( fineTunedRPMDemand, minimumEngineRPM, maximumEngineRPM );

    // Ensure the limits are fed back into the controller for next time
    _rpmCompensation = inRangeRPMDemand - engineRPMDemand;

    return EngineRPM{ Convert::FloatTo<RPM>( inRangeRPMDemand ) };
}