/// A set of rules governing the transfer of Control.
/// Common so that the same rules are implemented in the VCU for determining Transfer, and in
/// the SDU for providing guidance to the user
///

// Includes

#include "TransferRules.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Data;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::RTE::Math;

using namespace AVX3;


bool TransferRules::ReverseIsAtZeroSpeed( HJTypes::SignalBipolar value, bool useGuidanceThreshold /*=false*/ )
{
    HJTypes::SignalBipolar zeroSpeedThreshold = useGuidanceThreshold ? ZeroSpeedGuidanceThreshold
                                                                     : ZeroSpeedThreshold;
    return ReverseIsAtZeroSpeed( value, zeroSpeedThreshold );
}

bool TransferRules::ReverseIsAtZeroSpeed( HJTypes::SignalBipolar value, HJTypes::SignalBipolar threshold )
{
    value = Utilities::ClampToNominalLimits( value );
    return Utilities::IsWithinTolerance( value, ZeroSpeedTarget, threshold );
}

bool TransferRules::ThrottleIsAtIdle( HJTypes::SignalBipolar value, bool useGuidanceThreshold /*=false*/ )
{
    HJTypes::SignalBipolar idleThreshold = useGuidanceThreshold ? IdleTarget + IdleGuidanceThreshold
                                                                : IdleTarget + IdleThreshold;

    value = Utilities::ClampToNominalLimits( value );
    return ( value <= idleThreshold );
}

bool TransferRules::ThrottleIsAtIdle( HJTypes::Signal value )
{
    HJTypes::Signal idleThreshold = Convert::TypeTo<HJTypes::Signal>( IdleThreshold );

    value = Utilities::ClampToNominalLimits( value );
    return ( value <= idleThreshold );
}

bool TransferRules::CombinedIsAtIdle( HJTypes::SignalBipolar value, bool useGuidanceThreshold /*=false*/ )
{
    HJTypes::SignalBipolar idleThreshold = useGuidanceThreshold ? CombinedIdleGuidanceThreshold
                                                                : CombinedIdleThreshold;

    value = Utilities::ClampToNominalLimits( value );
    return Utilities::IsWithinTolerance( value, CombinedZeroSpeedIdleTarget, idleThreshold );
}

bool TransferRules::CombinedIsAtZeroSpeedIdle( HJTypes::SignalBipolar value, bool useGuidanceThreshold /*=false*/ )
{
    HJTypes::SignalBipolar zeroSpeedIdleThreshold = useGuidanceThreshold ? CombinedZeroSpeedIdleGuidanceThreshold
                                                                         : CombinedZeroSpeedIdleThreshold;

    value = Utilities::ClampToNominalLimits( value );
    return Utilities::IsWithinTolerance( value, CombinedZeroSpeedIdleTarget, zeroSpeedIdleThreshold );
}


bool TransferRules::ReverseIsAligned( HJTypes::SignalBipolar value, HJTypes::SignalBipolar target, bool useGuidanceThreshold /*=false*/ )
{
    HJTypes::SignalBipolar alignmentThreshold = useGuidanceThreshold ? ReverseAlignmentGuidanceThreshold
                                                                     : ReverseAlignmentThreshold;
    return ReverseIsAligned( value, target, alignmentThreshold );
}

bool TransferRules::ReverseIsAligned( HJTypes::SignalBipolar value, HJTypes::SignalBipolar target, HJTypes::SignalBipolar threshold )
{
    value = Utilities::ClampToNominalLimits( value );
    target = Utilities::ClampToNominalLimits( target );

    return Utilities::IsWithinTolerance( value, target, threshold );
}

bool TransferRules::ThrottleIsAligned( HJTypes::SignalBipolar value, HJTypes::SignalBipolar target, bool useGuidanceThreshold /*=false*/ )
{
    HJTypes::SignalBipolar alignmentThreshold = useGuidanceThreshold ? ThrottleAlignmentGuidanceThreshold
                                                                     : ThrottleAlignmentThreshold;

    value = Utilities::ClampToNominalLimits( value );
    target = Utilities::ClampToNominalLimits( target );

    return Utilities::IsWithinTolerance( value, target, alignmentThreshold );
}

bool TransferRules::ThrottleIsAligned( HJTypes::Signal value, HJTypes::Signal target )
{
    // NOTE that we HALVE the Threshold as we are going from a Signal Bipolar (span = -100% - 100%) to a Signal (span = 0% - 100%).
    // I.e. - half the Range
    HJTypes::Signal alignmentThreshold = HJTypes::Signal::FromConstant( Convert::ToFloat( ThrottleAlignmentThreshold ) / 2.0f );

    value = Utilities::ClampToNominalLimits( value );
    target = Utilities::ClampToNominalLimits( target );

    return Utilities::IsWithinTolerance( value, target, alignmentThreshold );
}

bool TransferRules::CombinedIsAligned( HJTypes::SignalBipolar value, HJTypes::SignalBipolar target, bool useGuidanceThreshold /*=false*/ )
{
    HJTypes::SignalBipolar alignmentThreshold = useGuidanceThreshold ? CombinedAlignmentGuidanceThreshold
                                                                     : CombinedAlignmentThreshold;

    value = Utilities::ClampToNominalLimits( value );
    target = Utilities::ClampToNominalLimits( target );

    return Utilities::IsWithinTolerance( value, target, alignmentThreshold );
}


bool TransferRules::ThrottleIsLowerThan( HJTypes::SignalBipolar value, HJTypes::SignalBipolar target )
{
    value = Utilities::ClampToNominalLimits( value );
    target = Utilities::ClampToNominalLimits( target );

    return ( value <= target );
}

bool TransferRules::CombinedIsLowerInMagnitudeThan( HJTypes::SignalBipolar value, HJTypes::SignalBipolar target )
{
    value = Utilities::ClampToNominalLimits( value );
    target = Utilities::ClampToNominalLimits( target );

    // Take the absolute value to compare magnitude
    value = Abs( value );
    target = Abs( target );

    return ( value <= target );
}

bool TransferRules::SteeringIsAtDeadAhead( HJTypes::SignalBipolar value, HJTypes::SignalBipolar threshold /* = SteeringDeadAheadThreshold */ )
{
    value = Utilities::ClampToNominalLimits( value );
    return Utilities::IsWithinTolerance( value, SteeringDeadAheadTarget, threshold );
}

bool TransferRules::ThreeAxisInputIsAtCenter( HJTypes::SignalBipolar value, HJTypes::SignalBipolar threshold )
{
    if ( value == HJTypes::SignalBipolar::NotFitted )
    {
        return true;
    }
    value = Utilities::ClampToNominalLimits( value );
    return Utilities::IsWithinTolerance( value, CenterTarget, threshold );
}


bool TransferRules::HeadingIsAligned( HJTypes::AngleDegrees value, HJTypes::AngleDegreesShortish target )
{
    // Get both values in the same scale...
    auto scaledTarget = Convert::TypeTo<HJTypes::AngleDegrees>( target );
    // Check the Heading is "close enough" - and also allow for the 'wrap' from 360.0<->0.0...
    // If value = 357.25 and target = 1.25:
    //      35725 + 36000 - 125 = 71600   BUT   125 + 36000 - 35725 = 400   (tolerance = 5.0 => 500)
    return Utilities::IsWithinTolerance( value, scaledTarget, HeadingAlignmentThreshold ) ||
            ( ( (uint32_t)value.BaseValue() + (uint32_t)HJTypes::AngleDegrees::Maximum - (uint32_t)scaledTarget.BaseValue() ) <= (uint32_t)HeadingAlignmentThreshold.BaseValue() ) ||
            ( ( (uint32_t)scaledTarget.BaseValue() + (uint32_t)HJTypes::AngleDegrees::Maximum - (uint32_t)value.BaseValue() ) <= (uint32_t)HeadingAlignmentThreshold.BaseValue() );
}

bool TransferRules::VelocityIsAligned( HJTypes::VelocityBipolar value, HJTypes::VelocityBipolar target )
{
    // Check the Velocity is "close enough"...
    return Utilities::IsWithinTolerance( value, target, VelocityAlignmentThreshold );
}
