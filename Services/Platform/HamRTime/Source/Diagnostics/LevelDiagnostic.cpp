/// A diagnostic that tracks a 'measured' physical attribute.
/// Records the Maximum and Minimum, and holds running Average.
///
/// @file   LevelDiagnostic.cpp
/// @date   06/03/2017
///

// Includes
#include "HamRTime/Math/Math.h"

#include "HamRTime/Diagnostics/LevelDiagnostic.h"


// Defines & Macros

// Types

// Class Implementation

namespace HamJet {
namespace RTE {
namespace Diagnostics
{

/// Clears this diagnostic, resetting all data and state back to zero
void LevelDiagnostic::Clear()
{
    _count = 0;
    _max = 0;
    _min = UINT16_MAX;
    _total = 0;
    _totalSq = 0;
    _lastValue = 0;
}

void LevelDiagnostic::UpdateStatistics()
{
    // Update all data and state...
    _max = HamJet::RTE::Math::Max( _max, _lastValue );
    _min = HamJet::RTE::Math::Min( _lastValue, _min );
    _total += (uint32_t)_lastValue;
    _totalSq += ((uint64_t)_lastValue)*_lastValue;
    _count++;
    // 'Count' has wrapped-around - reset 'Total' to current average and start again...
    if ( _count == 0 )
    {
        _total = _total / ((uint32_t)UINT16_MAX + 1);
        // Reset the totalSq to zero as it will mess up the standard-deviation otherwise
        _totalSq = 0;
        _count++;
    }
}

} // namespace System
} // namespace Diagnostics
} // namespace HamJet
