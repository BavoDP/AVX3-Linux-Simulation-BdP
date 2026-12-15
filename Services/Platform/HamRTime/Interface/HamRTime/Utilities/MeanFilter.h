/// A simple averaging filter.  Takes a range of samples and returns
/// the mean.
/// Imported from bA2 AverageFilter
///
#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

/// Doesn't reject high and low.
/// Doesn't check for overflow.
///
/// The signal delay is Nsamples/2, so at 1 kHz and 8 samples the
/// value is delayed by 4 ms.  Attenuation is noticed at F*2/N/10 or
/// around 25 Hz in this example.
///
/// Note that a moving average filter is optimal for reducing
/// random white noise while keeping the sharpest step response.
///
/// @see http://www.dspguide.com/ch15/2.htm
///
namespace HamJet::RTE::Utilities
{
    // PENDING: This filter has an interface which is compatible with IFilter.
    //          It is foreseen that it could implement the IFilter interface,
    //          so consider this when making changes to this interface.
    //          It isn't yet an IFilter because we simply haven't needed it to be.
    //          See HLDM 1030

    class MeanFilter
    {
    public:
        MeanFilter();

        /// Adds a new sample to the filter, returning the updated
        /// result.
        ///
        uint16_t Add( uint16_t sample );

        /// Get the current filtered value.
        uint16_t Value() const { return (uint16_t)( _totalSum / _Taps ); }

        /// Helper function that calculates the mean of a burst of
        /// samples.
        ///
        /// @param psamples  the samples in time order
        /// @param nsamples  the number of samples
        ///
        /// @return the mean of the samples
        ///
        static uint16_t Filter( const uint16_t* psamples, uint_fast16_t nsamples );

    private:
        static const uint16_t _Initial = 0;
        static const uint_fast16_t _Taps = 8;

        /// The total sum of all values within the filter
        uint32_t _totalSum;
        /// All of the samples in historical order
        uint16_t _samples[_Taps];
        /// The index of the oldest and soon to be newest sample
        uint16_t _at;
    };
}
