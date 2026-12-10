/// A diagnostic that measures Time Intervals using a provided Tick Counter.
/// Records the Maximum and Minimum, and holds running Average.
///
/// @file   IntervalDiagnostic.cpp
/// @date   05/01/2017
///

// Includes
#include "HamRTime/Diagnostics/IntervalDiagnostic.h"
#include "HamRTime/Math/Arithmetic.h"

// Defines & Macros

// Types

// Class Implementation

namespace HamJet {
namespace RTE {
namespace Diagnostics
{

/// Clears this diagnostic, resetting all data and state back to zero
void IntervalDiagnostic::Clear()
{
    _running = false;
    _startTicks = 0;
    LevelDiagnostic::Clear();
}

/// Start measuring an interval
void IntervalDiagnostic::Start()
{
    if ( _tickCountProvider != nullptr )
    {
        _startTicks = TickCount();
        _running = true;
    }
}

/// sets prescale value
void IntervalDiagnostic::SetPrescale( uint32_t prescale )
{
    _prescale = prescale;
    Clear();
}

/// Get the interval from start to NOW without stopping the timer
uint16_t IntervalDiagnostic::Lap() const
{
    if ( !_running )
    {
        return 0;
    }
    // The interval is not expected to exceed UINT16_MAX.
    // If it is, the IntervalDiagnostic should be configured to use the appropriate value of prescale.
    // We can signal that here by capping to UINT16_MAX rather than returning an incorrect value.
    // Use 64 bit signed maths to handle a wrapping TickCount:
    // eg _startTicks = 4294967280 (0xFFFFFFF0), TickCount = 0, delta = -4294967280
    // delta = -4294967280 + UINT32_MAX + 1= 0x10
    auto delta = static_cast<int64_t>( TickCount() ) - _startTicks;
    if ( delta < 0 )
    {
        delta = delta + UINT32_MAX + 1;
    }
    // The cast here will never truncate as delta is now between 0 and UINT32_MAX
    const auto interval = Math::Round( static_cast<uint32_t>( delta ), _prescale );
    // Min will now guarantee a value between 0 and UINT16_MAX before the cast
    return static_cast<uint16_t>( Math::Min<uint32_t>( interval, UINT16_MAX ) );
}

/// Stop measuring an interval
void IntervalDiagnostic::Stop()
{
    if ( _running )
    {
        Update( Lap() );
        _running = false;
    }
}

uint32_t IntervalDiagnostic::TickCount() const
{
    return ( _tickCountProvider != nullptr ) ? _tickCountProvider() : 0u;
}

} // namespace System
} // namespace Diagnostics
} // namespace HamJet
