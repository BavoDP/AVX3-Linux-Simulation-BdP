/// A set of rules governing the transfer of Control.
/// Common so that the same rules are implemented in the VCU for determining Transfer, and in
/// the SDU for providing guidance to the user
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"


// Types

namespace AVX3::TransferRules
{

    // For VCU:
    // This means we accept -7% to +7%, i.e. a 14% band for ZeroSpeed
    constexpr auto ZeroSpeedTarget = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 0 );
    constexpr auto ZeroSpeedThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 7 );
    // As we clamp SignalBipolar this means we'll accept -120% to -93% as Idle
    constexpr auto IdleTarget = HamJet::Types::HJTypes::SignalBipolar::FromConstant( -100 );
    constexpr auto IdleThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 7 );
    // Use the same targets and threshold for combined levers:
    constexpr auto CombinedZeroSpeedIdleTarget = ZeroSpeedTarget;
    constexpr auto CombinedZeroSpeedIdleThreshold = ZeroSpeedThreshold;
    // Must be kept aligned with ControlSetProcessorData::StandardControlSet::_CombinedThrottleDeadband.
    // if 7% throttle is Idle (as above), then with the dead-band and saturation set to 33 and 100,
    // 7% throttle will be the equivalent of 38%
    constexpr auto CombinedIdleThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 38 );

    // PENDING: This may be replaced by a Parameter
    // For now: 28 deg Steering = -100 to +100
    // 5 degrees from 0 = -18% to +18%
    constexpr auto SteeringDeadAheadTarget = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 0 );
    constexpr auto SteeringDeadAheadThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 18 );
    // The threshold for the Center of a Three Axis Input is given as a function argument
    constexpr auto CenterTarget = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 0 );

    // These Alignment Thresholds are bidirectional, meaning we will accept +/- 15%.
    // Note all of these are with respect to -100..+100% signals, meaning this is +/- 7.5% of the full span of a lever
    constexpr auto ReverseAlignmentThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 15 );
    constexpr auto ThrottleAlignmentThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 15 );
    constexpr auto CombinedAlignmentThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 15 );

    // For SDU Display: We use tighter thresholds for guidance
    // This means we accept -5% to +5%, i.e. a 10% band for ZeroSpeed
    constexpr auto ZeroSpeedGuidanceThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 5 );
    // As we clamp SignalBipolar this means we'll accept -120% to -95% as Idle
    constexpr auto IdleGuidanceThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 5 );
    // Use the same threshold for combined levers:
    constexpr auto CombinedZeroSpeedIdleGuidanceThreshold = ZeroSpeedGuidanceThreshold;
    // Must be kept aligned with ControlSetProcessorData::StandardControlSet::_CombinedThrottleDeadband.
    // Taking into account the general rule of being 2% stricter for guidance:
    constexpr auto CombinedIdleGuidanceThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 36 );

    // These Alignment Thresholds are bidirectional, meaning we will accept +/- 10%.
    // Note all of these are with respect to -100..+100% signals, meaning this is +/- 5% of the full span
    // of a lever
    constexpr auto ReverseAlignmentGuidanceThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 10 );
    constexpr auto ThrottleAlignmentGuidanceThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 10 );
    constexpr auto CombinedAlignmentGuidanceThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 10 );

    // 'Matched' Thresholds for Heading & Velocity Transfers
    // These Alignment Thresholds are bidirectional, meaning we will accept +/- 5 degrees and +/- 2 m/s.
    constexpr auto HeadingAlignmentThreshold = HamJet::Types::HJTypes::AngleDegrees::FromConstant( 5 );
    constexpr auto VelocityAlignmentThreshold = HamJet::Types::HJTypes::VelocityBipolar::FromConstant( 2 );


    /// Check if the given Reverse Input Signal corresponds to Zero Speed
    ///
    bool ReverseIsAtZeroSpeed( HamJet::Types::HJTypes::SignalBipolar value, bool useGuidanceThreshold = false );

    /// Check if the given Reverse Input Signal corresponds to Zero Speed
    ///
    bool ReverseIsAtZeroSpeed( HamJet::Types::HJTypes::SignalBipolar value, HamJet::Types::HJTypes::SignalBipolar threshold );

    /// Check if the given Throttle Input Signal corresponds to Idle
    ///
    bool ThrottleIsAtIdle( HamJet::Types::HJTypes::SignalBipolar value, bool useGuidanceThreshold = false );

    /// Check if the given Throttle Signal corresponds to Idle
    /// Used for checking external inputs
    ///
    bool ThrottleIsAtIdle( HamJet::Types::HJTypes::Signal value );

    /// Check if the given Combined Input Signal corresponds to Idle (but not necessarily Zero Speed)
    ///
    bool CombinedIsAtIdle( HamJet::Types::HJTypes::SignalBipolar value, bool useGuidanceThreshold = false );

    /// Check if the given Combined Input Signal corresponds to Zero Speed and Idle
    ///
    bool CombinedIsAtZeroSpeedIdle( HamJet::Types::HJTypes::SignalBipolar value, bool useGuidanceThreshold = false );


    /// Check if the given Reverse Input Signals are aligned
    ///
    bool ReverseIsAligned( HamJet::Types::HJTypes::SignalBipolar value, HamJet::Types::HJTypes::SignalBipolar target,
                           bool useGuidanceThreshold = false );

    /// Check if the given Reverse Input Signals are aligned
    ///
    bool ReverseIsAligned( HamJet::Types::HJTypes::SignalBipolar value, HamJet::Types::HJTypes::SignalBipolar target,
                           HamJet::Types::HJTypes::SignalBipolar threshold );

    /// Check if the given Throttle Input Signals are aligned
    ///
    bool ThrottleIsAligned( HamJet::Types::HJTypes::SignalBipolar value, HamJet::Types::HJTypes::SignalBipolar target,
                            bool useGuidanceThreshold = false );

    /// Check if the given Throttle Signals are aligned
    /// Used for aligning external inputs with Throttle Feedback
    ///
    bool ThrottleIsAligned( HamJet::Types::HJTypes::Signal value, HamJet::Types::HJTypes::Signal target );

    /// Check if the given Combined Input Signals are aligned
    ///
    bool CombinedIsAligned( HamJet::Types::HJTypes::SignalBipolar value, HamJet::Types::HJTypes::SignalBipolar target,
                            bool useGuidanceThreshold = false );


    /// Check if the given Throttle Input Signal is less than a Threshold
    ///
    bool ThrottleIsLowerThan( HamJet::Types::HJTypes::SignalBipolar value, HamJet::Types::HJTypes::SignalBipolar target );

    /// Check if the given Combined Input Signal is less than a Threshold (in absolute terms)
    ///
    bool CombinedIsLowerInMagnitudeThan( HamJet::Types::HJTypes::SignalBipolar value, HamJet::Types::HJTypes::SignalBipolar target );

    /// Check if the given Steering Input Signal is "Dead Ahead"
    ///
    bool SteeringIsAtDeadAhead( HamJet::Types::HJTypes::SignalBipolar value,
                                HamJet::Types::HJTypes::SignalBipolar threshold = SteeringDeadAheadThreshold );

    /// Check if the given Three Axis Input Signal is at center
    ///
    bool ThreeAxisInputIsAtCenter( HamJet::Types::HJTypes::SignalBipolar value, HamJet::Types::HJTypes::SignalBipolar threshold );


    /// Check if the given Heading values are aligned
    ///
    bool HeadingIsAligned( HamJet::Types::HJTypes::AngleDegrees value, HamJet::Types::HJTypes::AngleDegreesShortish target );

    /// Check if the given Velocity values are aligned
    ///
    bool VelocityIsAligned( HamJet::Types::HJTypes::VelocityBipolar value, HamJet::Types::HJTypes::VelocityBipolar target );

}
// namespace AVX3::TransferRules
