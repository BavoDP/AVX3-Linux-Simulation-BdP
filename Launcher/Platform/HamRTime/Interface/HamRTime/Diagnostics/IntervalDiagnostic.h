/// A diagnostic that measures Time Intervals using a provided Tick Counter.
/// Records the Maximum and Minimum, and holds running Average.
///
#pragma once

// Includes
#include "HamRTime/Diagnostics/LevelDiagnostic.h"
#include <stdint.h>


// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Diagnostics
{

/// A diagnostic that measures Time Intervals using a provided Tick Counter.
/// Records the Maximum and Minimum, and holds running Average.
///
class IntervalDiagnostic : public LevelDiagnostic
{
public:
    // PENDING:(WLF:) Make this more flexible - would be nice if it could be uint32_t/uint16_t
    // depending on the Ticker...
    /// Pointer-To-Function that provides the Tick Count.
    typedef uint32_t( *TickCountProvider )();

    /// Create a new Interval diagnostic that uses the given function to get the current
    /// time in Ticks.
    /// Given a nullptr will create a "null Diagnostic" that will always do nothing and return the default state.
    /// The prescaler is used if the desired timer resolution is different from the TickCountProvider's resolution. The default
    /// value is set to 1, meaning it uses the TickProviders resolution and no need for scaling.
    /// NOTE: IntervalDiagnostic does not have any idea of the TickProvider actual resolution. It would be up to the user
    ///  to set the prescaler correctly.
    //
    IntervalDiagnostic( TickCountProvider tickCountProvider )
        : _tickCountProvider( tickCountProvider ), _prescale( 1 )
    {
        Clear();
    }

    /// Clears this diagnostic, resetting all data and state back to zero
    ///
    void Clear() override;

    /// Start measuring an interval
    ///
    void Start();

    /// Get the interval from start to NOW without stopping the timer
    ///
    uint16_t Lap() const;

    /// Stop measuring an interval
    ///
    void Stop();

    void SetPrescale( uint32_t prescale );

private:
    uint32_t TickCount() const;

    TickCountProvider _tickCountProvider;
    uint32_t _startTicks;
    uint32_t _prescale;
    bool _running;
};

// A helper class for IntervalDiagnostics.
// Create on the stack with a pointer (may be null) to the diagnostic.
// Will automatically stop the timer on leaving the scope it was created in.
class ScopedInterval
{
public:
    explicit ScopedInterval( HamJet::RTE::Diagnostics::IntervalDiagnostic* pdiagnostic ) :
        _pdiagnostic( pdiagnostic )
    {
        if ( _pdiagnostic != nullptr )
        {
            _pdiagnostic->Start();
        }
    }

    explicit ScopedInterval( HamJet::RTE::Diagnostics::IntervalDiagnostic& diagnostic) :
        ScopedInterval( &diagnostic)
    {}

    ~ScopedInterval()
    {
        if ( _pdiagnostic != nullptr )
        {
            _pdiagnostic->Stop();
        }
    }

private:
    HamJet::RTE::Diagnostics::IntervalDiagnostic* _pdiagnostic;
};

}
}
}
