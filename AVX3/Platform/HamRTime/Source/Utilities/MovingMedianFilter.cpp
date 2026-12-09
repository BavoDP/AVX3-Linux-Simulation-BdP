/// A moving median filter. Takes a single sample and returns the median
/// of a moving window of the most recent samples.
/// 

// Includes
#include "HamRTime/Utilities/MovingMedianFilter.h"

#include <algorithm>

namespace HamJet::RTE::Utilities
{

MovingMedianFilter::MovingMedianFilter()
{
    Reset();
}

uint16_t MovingMedianFilter::Add( uint16_t sample )
{
    _samples[_at++] = sample;

    _at %= _Taps;
    _numberOfSamples += ( _numberOfSamples < _Taps ) ? 1 : 0;

    return Calculate();
}

void MovingMedianFilter::Reset()
{
    _current = 0;
    _at = 0;
    _numberOfSamples = 0;
}

uint16_t MovingMedianFilter::Calculate()
{
    uint16_t orderedSamples[_Taps] = { 0 };

    for ( uint_fast8_t i = 0; i < _numberOfSamples; i++ )
    {
        orderedSamples[i] = _samples[i];
    }

    std::sort( orderedSamples, orderedSamples + _numberOfSamples );

    uint_fast8_t middle = _numberOfSamples / 2;

    if ( _numberOfSamples % 2 )
    {
        // Odd number of samples, take the middle ordered sample.
        _current = orderedSamples[middle];
    }
    else
    {
        // Even number of samples, take the average of the two middle ordered samples.
        if ( middle > 0 )
        {
            // Should always happen. Checking to be defensive by avoiding accessing the array out of bounds.
            _current = ( orderedSamples[middle] + orderedSamples[middle - 1] ) / 2;
        }
    }
    return _current;
}
}
