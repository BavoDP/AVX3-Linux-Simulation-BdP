/// Base class definition for PulseOut Driver.
/// Initially based off the PulseOutDriver.h from BA2

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

/// Generic PulseOut driver interface.  The actual implementation is made
/// available elsewhere.
///
namespace HamJet {
namespace Drivers
{
    class PulseOutDriver
    {
    public:
        /// Set the output PulseOut
        /// freq is the desired full sequence frequency in mHz.
        /// A negative frequency reverses the sequence.
        virtual bool SetFrequency(int32_t milliHertz = INT32_MAX) = 0;

        /// Set the PulseOut sequencing
        /// Where sequence is an array containing the sequence pattern, which is an array
        /// of relative wait lengths between setting the output high/low.
        /// Even entries (and the 0th) correspond to the output being high, and odd entries to the output low
        /// So a sequence of { 1, 8, 1, 8, 1, 8 } corresponds to a sequence of three short pulses where the gap between pulses
        /// is eight times longer than the pulse. The actual delays are scaled so that the sequence repeats with the specified frequency.
        /// seqLength is the pattern length.
        virtual bool SetSequence(const uint16_t* psequence = nullptr, uint_fast8_t seqLength = 0) = 0;
    };
}
}