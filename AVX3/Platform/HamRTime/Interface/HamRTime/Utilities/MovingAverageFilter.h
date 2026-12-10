/// A moving average filter.
///
#pragma once

// Includes
#include <stdint.h>

#include "IFilter.h"


namespace HamJet::RTE::Utilities
{
/// A moving average filter.  This filter is useful when large time periods
/// are being used such that the buffer size for an arithmetic filter would
/// use a large amount of memory.
///
class MovingAverageFilter : public IFilter
{
public:
    /// Constructor
    ///
    /// @param numberOfSamples  Number of samples to use in the time period
    ///
    MovingAverageFilter( uint16_t numberOfSamples );

    /// Adds a new sample to the filter, returning the moving
    /// average.
    ///
    /// @param sample   New value to add to the moving average
    /// @return average
    ///
    uint16_t Add( uint16_t sample ) override;

    /// Get the present average.  You can call IsPrimed() to see if at least
    /// NumberOfSamples samples have been added since the last Reset().
    ///
    /// @return average
    ///
    uint16_t Value() const override;

    /// Returns true if the filter has been fed at least NumberOfSamples
    /// values since the last Reset().
    ///
    /// @return true if fully primed
    ///
    bool IsPrimed() const override;

    /// Reset the average.
    ///
    void Reset() override;

private:
    /// Number of samples in the average
    const uint16_t _numberOfSamplesToAverage;

    /// Moving average
    uint32_t _average;

    /// Leftover remainder from average
    uint16_t _remainder;

    /// Number of samples contained in the average.
    uint16_t _numberOfSamplesAveraged;
};
}
