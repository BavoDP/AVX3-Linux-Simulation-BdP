/// An "exponentially weighted moving average" filter.
///
#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Diagnostics/Debug.h"


namespace HamJet::RTE::Utilities
{
/// An exponentially weighted moving average filter.
/// This filter is useful when large time periods are being used such that the buffer size for a finite impulse response
/// filter would use a large amount of memory.
///
/// PENDING: This class performs the same function as the "MovingAverageFilter" class, but this allows for a signed output
///     type. It also passes through values when the sample count is configured to 0 (filter disabled).
///     We should consider replacing uses of that class with this in the future.
///
template<typename T>
class ExponentialMovingAverageFilter
{
public:
    /// Constructor
    ///
    /// @param samples  The filter's time constant, in samples.
    ///
    ExponentialMovingAverageFilter( uint16_t samples ) :
        _samplesMax( samples ),
        _sampleCount( 0 ),
        _average( 0 ),
        _remainder( 0 )
    {
        // This class doesn't support sizeof(T) > 2 because it's using an int32_t internally for calculating
        // the filter output. Greater values are at risk of overflow.
        static_assert( sizeof( T ) <= 2 );
    }

    /// Adds a new sample to the filter, returning the moving
    /// average.
    ///
    /// @param sample   New value to add to the moving average
    /// @return average
    ///
    T Add( T sample )
    {
        if ( _samplesMax == 0 )
        {
            // The filter is disabled. Set the average to the passed sample value.
            _average = sample;
            return sample;
        }

        if ( _sampleCount < _samplesMax )
        {
            _sampleCount++;
        }

        // calculate the moving average
        int32_t tmp = ( _sampleCount - 1 ) * _average + sample + _remainder;
        _average = tmp / _sampleCount;

        // keep the remainder to avoid loss of precision
        _remainder = tmp % _sampleCount;

        return static_cast<T>( _average );
    }

    /// Get the current filter output.
    ///
    T Value() const
    {
        return static_cast<T>( _average );
    }

    /// Reset the filter.
    ///
    void Reset()
    {
        _sampleCount = 0;
        _average = 0;
        _remainder = 0;
    }

    /// Set the number of samples to use in the output. This defines the filter's time constant.
    /// Calling this function will cause the filter to be reset.
    ///
    void SetNumberOfSamples( uint16_t samples )
    {
        _samplesMax = samples;
        Reset();
    }

private:
    /// Roughly corresponds to the time constant, in samples, of the filter.
    uint16_t _samplesMax;
    /// Number of samples that the filter has been loaded with, up to _samplesMax.
    uint16_t _sampleCount;

    /// The current value of the filter's output.
    T _average;
    /// Leftover remainder from average
    T _remainder;
};

using U16ExponentialMovingAverageFilter = ExponentialMovingAverageFilter<uint16_t>;
using I16ExponentialMovingAverageFilter = ExponentialMovingAverageFilter<int16_t>;

}
