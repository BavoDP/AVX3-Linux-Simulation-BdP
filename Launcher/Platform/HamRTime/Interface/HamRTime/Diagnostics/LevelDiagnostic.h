/// A diagnostic that tracks a 'measured' physical attribute.
/// Records the Maximum and Minimum, and holds running Average.
///

#pragma once

// Includes
#include <stdint.h>
#include <math.h>


// Defines

// Types
namespace HamJet::RTE::Diagnostics
{

/// A diagnostic that tracks a 'measured' physical attribute.
/// Records the Maximum and Minimum, and holds running Average.
///
class LevelDiagnostic
{
public:
    /// Create a new Level Diagnostic
    ///
    LevelDiagnostic()
    {
        Clear();
    }

    /// Clear this diagnostic, resetting all data and state back to zero
    ///
    virtual void Clear();

    /// Add a measurement
    ///
    template<typename T>
    void Update( T value, bool( *validityChecker )(T) = nullptr )
    {
        _lastValue = (uint16_t)value;
        if ( validityChecker == nullptr || (validityChecker)(value) )
        {
            UpdateStatistics();
        }
    }

    /// The latest measured value
    uint16_t CurrentValue() const { return _lastValue; }
    /// Number of values that have been measured
    uint16_t Count() const { return _count; }
    /// All-time highest value measured (starts at 0 with no measurements taken)
    uint16_t Maximum() const { return _max; }
    /// All-time lowest value measured (starts at UINT16_MAX with no measurements taken)
    uint16_t Minimum() const { return _min; }
    /// Average of the last 'Count' measurements.
    /// NOTE that when 'Count' wraps the Average should again be treated as "low statistics" (and
    /// quite volatile) until 'Count' has accumulated to a sufficiently large number again.
    uint16_t Average() const { return (_count > 0) ? (uint16_t)(_total / _count) : 0; }
    /// Standard deviation of all values measured
    uint16_t StandardDeviation() const { return ( _count > 1 ) ? (uint16_t)( sqrt( (double)(_totalSq - ((uint64_t)_total)*_total/_count) / (_count-1) ) ) : 0; }

protected:
    void UpdateStatistics();

    uint16_t _lastValue;
    uint16_t _max;
    uint16_t _min;
    uint16_t _count;
    uint32_t _total;
    uint64_t _totalSq;
};

}
