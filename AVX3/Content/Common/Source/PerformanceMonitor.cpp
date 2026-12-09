/// A Performance Monitor with "slots" that can be (or in the case of Dedicated Slots, are) allocated to
/// Diagnostics that measure the performance of certain sections of code.
///
/// Note: depends on the uPDriver implementation having a 32-bit timer.
///

#include "PerformanceMonitor.h"
#include "HJHAL/uPDriver.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJDataUtilities/Enum.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;

IntervalDiagnostic PerformanceMonitor::_nullDiagnostic( nullptr );
IntervalDiagnostic PerformanceMonitor::_dedicatedDiagnostics[DedicatedSlotCount]
{
    &uPDriver::Microseconds, &uPDriver::Microseconds,
    &uPDriver::Microseconds, &uPDriver::Microseconds,
    &uPDriver::Microseconds,
};

IntervalDiagnostic PerformanceMonitor::_genericDiagnostics[GenericSlotCount]
{
    &uPDriver::Microseconds, &uPDriver::Microseconds,
    &uPDriver::Microseconds, &uPDriver::Microseconds,
    &uPDriver::Microseconds, &uPDriver::Microseconds,
    &uPDriver::Microseconds, &uPDriver::Microseconds,
    &uPDriver::Microseconds, &uPDriver::Microseconds,
};

uint32_t PerformanceMonitor::_loanedGenericDiagnosticCount = 0;

const char* PerformanceMonitor::_description[GenericSlotCount]
{
    "Not Fitted", "Not Fitted",
    "Not Fitted", "Not Fitted",
    "Not Fitted", "Not Fitted",
    "Not Fitted", "Not Fitted",
    "Not Fitted", "Not Fitted",
};

HamJet::RTE::Timing::ExpiryTimer PerformanceMonitor::_resetTimer;

IntervalDiagnostic* PerformanceMonitor::Acquire( const char* pdescription )
{
    if ( _loanedGenericDiagnosticCount >= GenericSlotCount )
    {
        // Out of Slots
        _DEBUG_ASSERT_( false );
        return nullptr;
    }

    _description[_loanedGenericDiagnosticCount] = pdescription;
    auto* pdiagnostic = &( _genericDiagnostics[_loanedGenericDiagnosticCount] );
    // As these are exposed generically in CommonDiagnostics.xml as type
    // HJTypes::Time Interval, Ultra Low, the only option for a prescale is 1.
    pdiagnostic->SetPrescale(1);
    ++_loanedGenericDiagnosticCount;
    return pdiagnostic;
}

IntervalDiagnostic& PerformanceMonitor::Diagnostic( DedicatedSlot slot )
{
    uint32_t index = static_cast< uint32_t >( slot );
    if ( index >= DedicatedSlotCount )
    {
        _nullDiagnostic.Clear();
        return _nullDiagnostic;
    }
    return _dedicatedDiagnostics[index];
}

IntervalDiagnostic& PerformanceMonitor::Diagnostic( GenericSlot slot )
{
    uint32_t index = static_cast< uint32_t >( slot );
    if ( index >= GenericSlotCount )
    {
        _nullDiagnostic.Clear();
        return _nullDiagnostic;
    }
    return _genericDiagnostics[index];
}

const char* PerformanceMonitor::Description( GenericSlot slot )
{
    uint32_t index = static_cast< uint32_t >( slot );
    if ( index >= GenericSlotCount )
    {
        return "Invalid";
    }
    return _description[index];
}

void PerformanceMonitor::Tick()
{
    if ( !_resetTimer.IsActive() )
    {
        _resetTimer.Start( _ResetTime );
        {
            DedicatedSlot slot{ 0 };
            for ( auto& diagnostic : _dedicatedDiagnostics )
            {
                if ( slot != DedicatedSlot::FileSaveTime )
                {
                    diagnostic.Clear();
                }
                Enum::Increment( slot );
            }
        }

        for ( auto& diagnostic : _genericDiagnostics )
        {
            diagnostic.Clear();
        }
    }
}
