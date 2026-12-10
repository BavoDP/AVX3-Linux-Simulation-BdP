/// Helper functions for computing jet related quantities
///

#include "PropulsionControlParameters.h"
#include "PropulsionControlMeasurements.h"
#include "OperatingConditionManager.h"
#include "Utilities.h"
#include "JetModelManager.h"

#include "HamRTime/Math/Math.h"
#include "HamRTime/Physics/Physics.h"
#include "HamRTime/Utilities/LinearInterpolater1D.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;

bool JetMechanics::IsAtIdle( JetShaftRPM rpm, JetShaftRPM tolerance )
{
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    // If we don't know the Idle RPM, default to Idle if we get an In Range RPM.
    // If we get an OOR RPM as well, just let it fall through to the normal check.
    // This is used to disable the closed loop controller,
    // which is a Good Idea if the Idle RPM Parameter is Out of Range.
    if ( !IsInRange( idleRPM ) && IsInRange( rpm ) )
    {
        return true;
    }
    // This will always return false if rpm or idleRPM are OOR
    return IsWithinToleranceOrBelow( rpm.Value, idleRPM.Value, tolerance.Value );
}

LinearThrottle JetMechanics::MinimumAutomaticDieselThrottlePercentage()
{
    // This percentage represents the Minimum Automatic Diesel RPM as a percentage of the Diesel (including Boost) RPM span.
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    const auto maximumRPM = PropulsionControlParameters::MaximumRPM();
    // If the Maximum Electric RPM is Out of Range just use the normal one, it may be a full electric or a hybrid with electric-diesel parity.
    const auto maximumElectricRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumElectricOnlyRPM(),
                                                                       maximumRPM );

    // If the Minimum Automatic Diesel RPM is Out of Range just use the Maximum Electric RPM, for no hysteresis.
    const auto minimumAutomaticDieselRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MinimumAutomaticDieselRPM(),
                                                                              maximumElectricRPM );

    if ( !IsInRange( idleRPM ) ||
         !IsInRange( maximumRPM ) ||
         ( idleRPM > maximumRPM ) ||
         ( idleRPM > minimumAutomaticDieselRPM ) ||
         ( minimumAutomaticDieselRPM > maximumElectricRPM ) )
    {
        // Invalid Parameters
        return LinearThrottle{ HJTypes::PercentageUnipolar::Error };
    }

    return LinearThrottle{ Convert::ScaleTo<HJTypes::PercentageUnipolar>( minimumAutomaticDieselRPM.Value, idleRPM.Value, maximumRPM.Value ) };
}

LinearThrottle JetMechanics::MaximumElectricThrottlePercentage()
{
    // Note that this is ignoring the possibility of a lower Electric Idle. That is handled entirely by ThrottleOutputToElectricShaftRPM.
    // This percentage represents the Maximum Electric Only RPM as a percentage of the Diesel (including Boost) RPM span.
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    const auto maximumRPM = PropulsionControlParameters::MaximumRPM();

    // If the Maximum Electric RPM is Out of Range just use the normal one, it may be a full electric or a hybrid with electric-diesel parity.
    const auto maximumElectricRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumElectricOnlyRPM(),
                                                                       maximumRPM );

    if ( !IsInRange( idleRPM ) ||
         !IsInRange( maximumRPM ) ||
         ( idleRPM > maximumRPM ) ||
         ( idleRPM > maximumElectricRPM ) ||
         ( maximumElectricRPM > maximumRPM ) )
    {
        // Invalid Parameters
        return LinearThrottle{ HJTypes::PercentageUnipolar::Error };
    }

    return LinearThrottle{ Convert::ScaleTo<HJTypes::PercentageUnipolar>( maximumElectricRPM.Value, idleRPM.Value, maximumRPM.Value ) };
}

JetShaftRPM JetMechanics::ThrottleOutputToShaftRPMLinear( LinearThrottle percentageOutput )
{
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    const auto maximumRPM = PropulsionControlParameters::MaximumRPM();

    // A LinearThrottle is a percentage of the nominal RPM range (IdleRPM to MaximumRPM).
    // That means there is NO calibration needed here - that is only needed between Engine Throttle Output and Shaft RPM.
    return ToShaftRPM( percentageOutput.Value, idleRPM, maximumRPM );
}

LinearInterpolater2D<3> JetMechanics::GetElectricThrottleCurve()
{
    // If the Idle Electric RPM is Not Fitted (or Error) just use the normal Diesel one.
    const auto idleRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::IdleElectricRPM().Value,
                                                            PropulsionControlParameters::IdleRPM().Value );

    const auto maximumElectricPercent = MaximumElectricThrottlePercentage().Value;
    // If the Throttle For Identical Diesel And Electric RPM is Not Fitted (or Error),
    // or larger than the Maximum Electric Percent, assume convergence at the Maximum Electric Throttle instead.
    const auto matchPercent = Min( maximumElectricPercent,
                                   Utilities::InRangeValueOrFallback( PropulsionControlParameters::ThrottleForIdenticalDieselAndElectricRPM().Value,
                                                                      maximumElectricPercent ) );


    const auto matchRPM = ThrottleOutputToShaftRPMLinear( LinearThrottle{ matchPercent } ).Value;

    // If the Maximum Electric RPM is Out of Range just use the normal one, it may be a full electric or a hybrid with electric-diesel parity.
    const auto maximumElectricRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumElectricOnlyRPM().Value,
                                                                       PropulsionControlParameters::MaximumRPM().Value );

    if ( IsInRange( idleRPM ) &&
         IsInRange( matchPercent ) &&
         IsInRange( matchRPM ) &&
         IsInRange( maximumElectricPercent ) &&
         IsInRange( maximumElectricRPM ) &&
         ( idleRPM <= matchRPM ) &&
         ( matchRPM <= maximumElectricRPM ) &&
         ( matchPercent <= maximumElectricPercent ) )
    {
        // Rely on RVO to not actually copy 6 floats here...
        return LinearInterpolater2D
        {
            {
                { 0.0f, Convert::ToFloat( idleRPM ) },
                { Convert::ToFloat( matchPercent ), Convert::ToFloat( matchRPM ) },
                { Convert::ToFloat( maximumElectricPercent ), Convert::ToFloat( maximumElectricRPM ) }
            }
        };
    }
    else
    {
        return {};
    }
}

JetShaftRPM JetMechanics::ThrottleOutputToElectricModeShaftRPM( LinearThrottle percentageOutput )
{
    HJTypes::RPM electricRPM = HJTypes::RPM::Error;
    // Interpolator may be empty due to invalid Parameters:
    const LinearInterpolater2D electricThrottleCurve = GetElectricThrottleCurve();
    if ( float rpm; electricThrottleCurve.YFromX( Convert::ToFloat( percentageOutput.Value ), rpm ) == ErrorNo::ErrorOK )
    {
        electricRPM = Convert::FloatTo<HJTypes::RPM>( rpm );
    }

    return JetShaftRPM{ electricRPM };
}

JetShaftRPM JetMechanics::LimitToDieselOnlyRPM( JetShaftRPM rpm )
{
    const auto maximumDieselOnlyRPM = PropulsionControlParameters::MaximumDieselOnlyRPM();
    if ( !IsInRange( rpm.Value ) ||
         !IsInRange( maximumDieselOnlyRPM ) )
    {
        return rpm;
    }
    return Min( rpm, maximumDieselOnlyRPM );
}

LinearThrottle JetMechanics::ShaftRPMToLinearThrottle( JetShaftRPM rpm )
{
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    const auto maximumRPM = PropulsionControlParameters::MaximumRPM();
    return LinearThrottle{ ShaftRPMTo<HJTypes::PercentageUnipolar>( rpm, idleRPM, maximumRPM ) };
}

LinearDieselOnlyThrottle JetMechanics::ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM rpm )
{
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    // If the Maximum Diesel RPM is Out of Range just use the normal one, it may be a full electric or a hybrid with electric-diesel parity.
    const auto maximumRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumDieselOnlyRPM(),
                                                               PropulsionControlParameters::MaximumRPM() );
    return LinearDieselOnlyThrottle{ ShaftRPMTo<HJTypes::PercentageUnipolar>( rpm, idleRPM, maximumRPM ) };
}

HJTypes::Signal JetMechanics::ShaftRPMToFeedbackLinear( JetShaftRPM rpm )
{
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    const auto maximumRPM = PropulsionControlParameters::MaximumRPM();
    return ShaftRPMTo<HJTypes::Signal>( rpm, idleRPM, maximumRPM );
}

HJTypes::Signal JetMechanics::ShaftRPMToElectricOnlyFeedback( JetShaftRPM rpm )
{
    HJTypes::Signal feedback = HJTypes::Signal::Error;
    // Interpolator may be empty due to invalid Parameters:
    const LinearInterpolater2D electricThrottleCurve = GetElectricThrottleCurve();
    if ( float output; electricThrottleCurve.XFromY( Convert::ToFloat( rpm.Value ), output ) == ErrorNo::ErrorOK )
    {
        feedback = Convert::FloatTo<HJTypes::Signal>( output );
    }

    return feedback;
}

LinearThrottle JetMechanics::ToThrottleOutputDiesel( JetShaftRPM rpm )
{
    // Convert a jet-shaft RPM to a linear throttle in Diesel mode.
    // There is NO calibration needed here - we can just use the standard linear scaling.
    // The linear scaling is not valid in Electric mode as the Electric Idle may be lower.
    return ShaftRPMToLinearThrottle( rpm );
}

LinearThrottle JetMechanics::ToThrottleOutputDiesel( LinearThrottle throttleOutputElectric )
{
    HJTypes::PercentageUnipolar throttleOutputDiesel = HJTypes::PercentageUnipolar::Error;
    // Interpolator may be empty due to invalid Parameters:
    const LinearInterpolater2D electricThrottleCurve = GetElectricThrottleCurve();
    if ( float rpm; electricThrottleCurve.YFromX( Convert::ToFloat( throttleOutputElectric.Value ), rpm ) == ErrorNo::ErrorOK )
    {
        const auto idleRPM = PropulsionControlParameters::IdleRPM();
        const auto maximumRPM = PropulsionControlParameters::MaximumRPM();
        throttleOutputDiesel = ShaftRPMTo<HJTypes::PercentageUnipolar>( JetShaftRPM{ Convert::FloatTo<HJTypes::RPM>( rpm ) },
                                                                        idleRPM, maximumRPM );
    }
    return LinearThrottle{ throttleOutputDiesel };
}

LinearThrottle JetMechanics::ToThrottleOutputDiesel( LinearDieselOnlyThrottle dieselOnlyThrottle )
{
    // Get the RPM then convert it back to a LinearThrottle
    // Note that Throttle Output is the output requested by Propulsion Output Control NOT an Engine Throttle.
    // That means there is NO calibration needed here - that is only needed between Engine Throttle Output and Shaft RPM.
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    // If the Maximum Diesel RPM is Out of Range just use the normal one, it may be a full electric or a hybrid with electric-diesel parity.
    const auto maximumRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumDieselOnlyRPM(),
                                                               PropulsionControlParameters::MaximumRPM() );

    // Non-Hybrid (or one that doesn't need to care), or an OOR value we want to preserve - just a plain type conversion
    if ( !Utilities::PropulsionPowerModeControlIsFitted( PropulsionControlParameters::PropulsionType() ) ||
         !IsInRange( idleRPM ) || !IsInRange( maximumRPM ) ||
         !IsInRange( dieselOnlyThrottle.Value ) )
    {
        return LinearThrottle{ dieselOnlyThrottle.Value };
    }

    const auto dieselOnlyShaftRPM = ToShaftRPM( dieselOnlyThrottle.Value, idleRPM, maximumRPM );
    return ShaftRPMToLinearThrottle( dieselOnlyShaftRPM );
}

LinearDieselOnlyThrottle JetMechanics::ToThrottleOutputDieselOnly( LinearThrottle fullRangeThrottle )
{
    // Get the RPM then convert it back to a LinearThrottle
    // Note that Throttle Output is the output requested by Propulsion Output Control NOT an Engine Throttle.
    // That means there is NO calibration needed here - that is only needed between Engine Throttle Output and Shaft RPM.
    const auto idleRPM = PropulsionControlParameters::IdleRPM();
    const auto maximumRPM = PropulsionControlParameters::MaximumRPM();

    // Non-Hybrid (or one that doesn't need to care), or an OOR value we want to preserve - just a plain type conversion
    if ( !Utilities::PropulsionPowerModeControlIsFitted( PropulsionControlParameters::PropulsionType() ) ||
         !IsInRange( idleRPM ) || !IsInRange( maximumRPM ) ||
         !IsInRange( fullRangeThrottle.Value ) )
    {
        return LinearDieselOnlyThrottle{ fullRangeThrottle.Value };
    }

    const auto dieselShaftRPM = ToShaftRPM( fullRangeThrottle.Value, idleRPM, maximumRPM );
    return ShaftRPMToLinearDieselOnlyThrottle( dieselShaftRPM );
}

LinearThrottle JetMechanics::ToLinearThrottle( PhysicalThrottle physicalThrottle )
{
    // Convert to a linear throttle.
    LinearThrottle linearThrottle = ( Utilities::PhysicalThrottleRequiresLinearisation( PropulsionControlParameters::PropulsionType() ) ) ?
        JetMechanics::ShaftRPMToLinearThrottle( JetModelManager::EngineThrottleToShaftRPM( physicalThrottle ) ) :
        LinearThrottle{ physicalThrottle.Value };
    return linearThrottle;
}

HJTypes::PowerUltraHighBipolar JetMechanics::JetShaftPowerAtRPM( JetShaftRPM rpm , HJTypes::GearboxState shaftEngagement )
{
    float power;
    ErrorNo status = CalculatePower( Convert::ToFloat( rpm.Value ), power );

    if ( status != ErrorOK )
    {
        return HJTypes::PowerUltraHighBipolar::Error;
    }
    else
    {
        switch ( shaftEngagement )
        {
        case HJTypes::GearboxState::Backflush:
            return HJTypes::PowerUltraHighBipolar::NotFitted;
            break;
        case HJTypes::GearboxState::Neutral:
            return Zero<HJTypes::PowerUltraHighBipolar>;
            break;
        case HJTypes::GearboxState::NotFitted:
        case HJTypes::GearboxState::Drive:
            return Convert::FloatTo<HJTypes::PowerUltraHighBipolar>( power );
            break;
        case HJTypes::GearboxState::Unknown:
        default:
            return HJTypes::PowerUltraHighBipolar::Error;
            break;
        }
    }
}

HJTypes::TorqueBipolar JetMechanics::JetShaftTorqueAtRPM( JetShaftRPM rpm )
{
    float torque;
    ErrorNo status = CalculateTorque( Convert::ToFloat( rpm.Value ), torque );

    if ( status != ErrorOK )
    {
        return HJTypes::TorqueBipolar::Error;
    }
    else
    {
        return Convert::FloatTo<HJTypes::TorqueBipolar>( torque );
    }
}

JetShaftRPM JetMechanics::CavitationJetShaftRPMLimit( float vesselSpeed )
{
    float coefficientA = Convert::ToFloat( PropulsionControlMeasurements::StaticCavitationProtectionCoefficientA() );
    float coefficientB = Convert::ToFloat( PropulsionControlMeasurements::StaticCavitationProtectionCoefficientB() );
    float coefficientC = Convert::ToFloat( PropulsionControlMeasurements::StaticCavitationProtectionCoefficientC() );

    // Enforce the zero speed limit when going aft or stopped.
    if ( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
         ( vesselSpeed <= -0.0f ) )
    {
        vesselSpeed = 0.0f;
    }

    if ( IsFinite( coefficientA ) &&
         IsFinite( coefficientB ) &&
         IsFinite( coefficientC ) &&
         IsFinite( vesselSpeed ) )
    {
        float shaftSpeedLimit = ( coefficientA * ( vesselSpeed * vesselSpeed ) ) +
                                ( coefficientB * vesselSpeed ) +
                                coefficientC;

        return JetShaftRPM{ Convert::FloatTo<HJTypes::RPM>( shaftSpeedLimit ) };
    }
    else
    {
        return JetShaftRPM{ HJTypes::RPM::Error };
    }
}

LinearThrottle JetMechanics::CavitationThrottleOutputLimit( float vesselSpeed )
{
    // As per the documentation, this must always return an InRange value (Max on error)
    auto throttle = LinearThrottle{ HJTypes::PercentageUnipolar::Maximum };
    const auto shaftSpeedLimit = CavitationJetShaftRPMLimit( vesselSpeed );
    if ( IsInRange( shaftSpeedLimit.Value ) )
    {
        const auto throttleLimit = ShaftRPMToLinearThrottle( shaftSpeedLimit );
        if ( IsInRange( throttleLimit ) )
        {
            throttle = throttleLimit;
        }
    }

    return throttle;
}

PhysicalThrottle JetMechanics::ToPhysicalThrottleWithoutCalibration( LinearThrottle percentageOutput )
{
    // Just a plain type conversion
    return PhysicalThrottle{ percentageOutput.Value };
}

ErrorNo JetMechanics::CalculatePower( float shaftSpeed, float& power )
{
    if ( !IsInRange( PropulsionControlParameters::ImpellerRatingAt1000() ) )
    {
        return ErrorNotInitialised;
    }

    // PENDING - The ToFloat conversion involves an integer division which is a little slow,
    // could be optimising by caching the value of the impeller rating as a float whenever new parameters are loaded.
    power = HamJet::RTE::Physics::JetPowerAtRPM( shaftSpeed, Convert::ToFloat(PropulsionControlParameters::ImpellerRatingAt1000()) );
    return ErrorOK;
}

ErrorNo JetMechanics::CalculateTorque( float shaftSpeed, float& torque )
{
    float power = 0.0f;
    ErrorNo result = CalculatePower( shaftSpeed, power );
    if ( result != ErrorOK )
    {
        return result;
    }
    torque = HamJet::RTE::Physics::ToTorque( shaftSpeed, power );
    return ErrorOK;
}

bool JetMechanics::IsWithinBounds( HJTypes::GearboxState shaftEngagement, HJTypes::RPMBipolar feedback, PropulsionControl::Bounds<HJTypes::RPM> bounds )
{
    // If Shaft Engagement is Neutral, Unknown, or NotFitted, check the Abs as it could be going in either direction.
    // This should never happen as Neutral shouldn't engage the auxiliary clutch, but if it does this stops
    // it from getting stuck on Disengage, while honouring the safety parameters as well as it can:
    return ( ( ( shaftEngagement == HJTypes::GearboxState::Drive ) &&
               bounds.IsBounded( Convert::TypeTo<HJTypes::RPM>( feedback ) ) ) ||
             ( ( shaftEngagement == HJTypes::GearboxState::Backflush ) &&
               bounds.IsBounded( Convert::TypeTo<HJTypes::RPM>( AdditiveInverse( feedback ) ) ) ) ||
             ( IsInRange( feedback ) && bounds.IsBounded( Convert::TypeTo<HJTypes::RPM>( Abs( feedback ) ) ) ) );
}

template<typename OutT>
OutT JetMechanics::ShaftRPMTo( JetShaftRPM rpm, JetShaftRPM idle, JetShaftRPM maximum )
{
    if ( !IsInRange( idle ) ||
         !IsInRange( maximum ) ||
         !IsInRange( rpm ) ||
         ( idle > maximum ) )
    {
        // Invalid Parameters
        return OutT::Error;
    }

    // Clamp RPM to range
    if ( rpm < idle )
    {
        return OutT::NominalMinimum;
    }
    else if ( rpm > maximum )
    {
        return OutT::NominalMaximum;
    }
    else
    {
        return Convert::ScaleTo<OutT>( rpm.Value, idle.Value, maximum.Value );
    }
}

JetShaftRPM JetMechanics::ToShaftRPM( HJTypes::PercentageUnipolar throttle,
                                      JetShaftRPM idle,
                                      JetShaftRPM maximum )
{
    if ( !IsInRange( idle ) ||
         !IsInRange( maximum ) ||
         !IsInRange( throttle ) ||
         ( idle > maximum ) )
    {
        // Invalid Parameters
        return JetShaftRPM{ JetShaftRPM::BaseType::Error };
    }

    return JetShaftRPM{ Convert::ScaleTo<JetShaftRPM::BaseType>( throttle, idle.Value, maximum.Value ) };
}
