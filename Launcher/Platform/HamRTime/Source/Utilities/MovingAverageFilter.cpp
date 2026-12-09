/// A moving-average filter.  Takes a single sample and returns the moving average.
/// This is actually a "Modified Moving Average" filter, which is an exponential moving average
/// with alpha = 1 / NumberOfSamples
///

// Includes
#include "HamRTime/Utilities/MovingAverageFilter.h"
#include "HamRTime/Macros.h"
#include "HamRTime/Diagnostics/Debug.h"

namespace HamJet::RTE::Utilities
{

/// Constructor
///
/// @param NumberOfSamples  Number of samples to use in the time period
///
MovingAverageFilter::MovingAverageFilter( uint16_t numberOfSamples )
    : _numberOfSamplesToAverage( numberOfSamples ), _average( 0 ), _remainder( 0 ),
    _numberOfSamplesAveraged( 0 )
{
    _DEBUG_ASSERT_( numberOfSamples > 0 );
}

/// Adds a new sample to the filter, returning the moving
/// average.
///
/// @param sample   New value to add to the moving average
/// @return average
///
uint16_t MovingAverageFilter::Add( uint16_t sample )
{
    if ( _numberOfSamplesToAverage == 0 )
    {
        // Badly configured
        return 0;
    }
    if ( _numberOfSamplesAveraged < _numberOfSamplesToAverage )
    {
        _numberOfSamplesAveraged++;
    }

    // calculate the moving average
    uint32_t tmp = ( _numberOfSamplesAveraged - 1 ) * _average + sample + _remainder;
    _average = tmp / _numberOfSamplesAveraged;

    // keep the remainder to avoid loss of precision
    _remainder = tmp % _numberOfSamplesAveraged;

    return (uint16_t)_average;
}

/// Get the current average.
///
/// @return average
///
uint16_t MovingAverageFilter::Value() const
{
    return (uint16_t)_average;
}

/// Reset the average.
///
void MovingAverageFilter::Reset()
{
    _average = 0;
    _remainder = 0;
    _numberOfSamplesAveraged = 0;
}

/// Returns true if the filter has been fed at least NumberOfSamples
/// values since the last Reset().
///
/// @return true if fully primed
///
bool MovingAverageFilter::IsPrimed() const
{
    return _numberOfSamplesAveraged >= _numberOfSamplesToAverage;
}

}
