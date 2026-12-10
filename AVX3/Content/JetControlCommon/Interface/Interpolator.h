/// An upscaling interpolator that fills in the intermediate values between two samples.
/// Originally imported from bA2 Interpolator.
///

#pragma once

// Includes
#include <stdint.h>


// Defines

// Types

namespace AVX3
{

    /// An upscaling interpolator that fills in the intermediate values
    /// between two samples.  Designed using interpolator.py.  Always
    /// delays the input by one sample.  Handles minor amounts of jitter
    /// by aligning the input with the stepped output.
    ///
    /// Note that the upsampling factor, i.e. the number of samples out
    /// for one sample in, is fixed by the design.  For this particular
    /// interpolator the factor is 10 so that a 100 ms input rate leads
    /// to a 10 ms output rate.
    ///
    class Interpolator
    {
    public:
        Interpolator();

        /// Steps the interpolator on and retrieves the next value.  Keeps
        /// returning the last value if no new valid data has been seen.
        ///
        uint16_t Step();

        /// Feeds in the next value to be upscaled
        void Feed( uint16_t value, bool valid =true );

        /// Marks the input as invalid
        void MarkInvalid();

        uint16_t Early;
        uint16_t Late;
        uint16_t OnTime;

        /// The upsampling factor - 1 sample in gives Factor samples out
        static const uint_fast8_t Factor = 10;

    private:
        /// Number of input samples the interpolation is done over
        static const uint_fast8_t _Length = 3;
        /// The gain of the upsampler. Used to normalise the output
        static const uint32_t _Gain = 65536;

        static const uint16_t _Gains[Factor + 2][_Length];

        static const uint_fast8_t _EarlyPhase = Factor - 1;
        static const uint_fast8_t _OnTimePhase = Factor;
        static const uint_fast8_t _LatePhase = Factor + 1;

        static void Increase( uint16_t& v );

        uint16_t _next;
        uint16_t _samples[_Length];
        uint8_t _phase;
        bool _hasNext;
        bool _valid;
    };
}
// namespace AVX3


// Global data

// Macros

// Functions
