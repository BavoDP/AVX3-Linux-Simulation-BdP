/// A simple averaging filter.  Takes a range of samples and returns
/// the mean.
/// Imported from bA2 AverageFilter
///

// Includes
#include "HamRTime/Utilities/MeanFilter.h"
#include "HamRTime/Diagnostics/Debug.h"

namespace HamJet::RTE::Utilities
{

MeanFilter::MeanFilter()
    : _totalSum( _Initial* _Taps ), _at( 0 )
{
    // Fill the queue with initial values
    for ( uint_fast16_t i = 0; i < _Taps; i++ )
    {
        _samples[i] = _Initial;
    }
}

uint16_t MeanFilter::Add( uint16_t sample )
{
    _totalSum = _totalSum + sample - _samples[_at];
    _samples[_at] = sample;

    ++_at %= _Taps;

    static_assert( _Taps > 0, "Mean Filter: divide by 0" );
    return (uint16_t)( _totalSum / _Taps );
}

uint16_t MeanFilter::Filter( const uint16_t* psamples, uint_fast16_t nsamples )
{
    // Make sure the count is reasonable
    _DEBUG_ASSERT_( ( nsamples > 0 ) && ( nsamples < 100 )  );

    uint32_t sum = 0;

    for ( uint_fast16_t i = 0; i < nsamples; i++ )
    {
        sum += *psamples++;
    }

    return (uint16_t)( sum / ( ( nsamples > 0 ) ? nsamples : 1 ) );
}

}
