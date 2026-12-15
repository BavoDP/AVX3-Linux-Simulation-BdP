/// A moving median filter. Takes a single sample and returns the median
/// of a moving window of the most recent samples.
///
#pragma once

// Includes
#include <stdint.h>

#include "IFilter.h"

// Defines

// Types

/// Doesn't reject high and low.
/// Doesn't check for overflow.
///
/// The signal delay is Nsamples/2, so at 1 kHz and 8 samples the value is delayed by 4 ms.
///
namespace HamJet::RTE::Utilities
{
    class MovingMedianFilter : public IFilter
    {
    public:
        MovingMedianFilter();

        /// Adds a new sample to the filter, returning the updated result.
        ///
        uint16_t Add( uint16_t sample ) override;

        /// Get the current filtered value.
        uint16_t Value() const override { return _current; }

        bool IsPrimed() const override { return _numberOfSamples >= _Taps; }

        void Reset() override;

    private:
        // PENDING: If _Taps increases, consider optimizing the sorting algorithm to
        //          only sort half of the samples as we are only finding the middle value.
        //          With _Taps = 5 it would only save 1 loop at the expense of a non-generic
        //          sorting algorithm.
        static const uint8_t _Taps = 5;

        uint16_t Calculate();

        /// The current filter value
        uint16_t _current;
        /// All of the samples in historical order
        uint16_t _samples[_Taps];
        /// The index of the oldest and soon to be newest sample
        uint8_t _at;
        /// Number of samples in the calculation
        uint8_t _numberOfSamples;

    };
}
