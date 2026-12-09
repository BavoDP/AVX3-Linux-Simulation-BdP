/// Definitions of selected periodic functions and associated parameters.
///

#pragma once

#include "HamRTime/Math/Geometry.h"

/// Periodic Functions
namespace HamJet::RTE::Math::PeriodicWaveform
{
    // Type aliases for expressiveness, these could be made strong types to improve safety.
    using Amplitude = float;
    using Offset = float;
    // Frequency, nominally in radians/second, but will be radians/[T] for the given unit of Time
    using AngularFrequency = float;
    // Phase shift in radians:
    using Radians = float;
    // Time, nominally in seconds:
    using Time = float;

    // Pre-defined convenient phase shift values:
    constexpr Radians None = 0.0f;
    constexpr Radians FullPeriod = static_cast<float>( MATH_2PI );
    constexpr Radians HalfPeriod = static_cast<float>( MATH_PI );
    constexpr Radians OneThirdPeriod = static_cast<float>( MATH_2PI / 3.0 );
    constexpr Radians OneQuarterPeriod = static_cast<float>( MATH_PI / 2.0 );

    /// Normalise a value in radians to be between 0 and 2PI
    static Radians Normalise( Radians x )
    {
        return x - ( FullPeriod * static_cast<uint32_t>( x / FullPeriod ) );
    }

    /// Generate a sine wave with the given amplitude, offset, frequency, and phase.
    /// It is left to the user to supply an appropriate time source, which may be from a global or local timer.
    /// All periodic functions with the same time source will be in phase (or shifted by the phase given).
    /// The frequency given is nominally in radians/second, however if the time source is in another unit,
    /// the frequency will also be radians/[T] for the given unit of Time.
    ///
    static Amplitude SineWave( Amplitude amplitude, Offset offset, AngularFrequency frequency, Radians phase, Time t )
    {
        const Radians x = Normalise( ( frequency * t ) + phase );
        return ( amplitude * Math::Sin( x ) ) + offset;
    }

    /// Generate a square wave with the given amplitude, offset, frequency, and phase.
    /// It is left to the user to supply an appropriate time source, which may be from a global or local timer.
    /// All periodic functions with the same time source will be in phase (or shifted by the phase given).
    /// The frequency given is nominally in radians/second, however if the time source is in another unit,
    /// the frequency will also be radians/[T] for the given unit of Time.
    ///
    static Amplitude SquareWave( Amplitude amplitude, Offset offset, AngularFrequency frequency, Radians phase, Time t )
    {
        const Radians x = Normalise( ( frequency * t ) + phase );
        const int8_t sign = ( x < HalfPeriod ) ? 1 : -1;
        return ( amplitude * sign ) + offset;
    }
}
