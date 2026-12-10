/// A Performance Monitor with "slots" that can be (or in the case of Dedicated Slots, are) allocated to
/// Diagnostics that measure the performance of certain sections of code.
///
/// Note: depends on the uPDriver implementation having a 32-bit timer.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Diagnostics/IntervalDiagnostic.h"
#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
    class PerformanceMonitor
    {
    public:

        // Dedicated slots should be limited to Common or Library code, and assigned either by Slot (to Common code),
        // or by reference to the Diagnostic in the slot (to hook Library code into this centralised system).
        enum class DedicatedSlot : uint8_t
        {
            CommandTaskRunTime,
            MainTaskRunTime,
            ErrorPoll,
            FaultPoll,
            FileSaveTime,
            Count,
        };

        // Generic Slots (all have Descriptions as these are required to make sense of them):
        // Classes should Acquire a Generic Slot, but should be careful to handle disappointment if the slot is already taken.
        enum class GenericSlot : uint8_t
        {
            Generic0,
            Generic1,
            Generic2,
            Generic3,
            Generic4,
            Generic5,
            Generic6,
            Generic7,
            Generic8,
            Generic9,
            Count
        };
        static constexpr uint32_t DedicatedSlotCount = static_cast< uint32_t >( DedicatedSlot::Count );
        static constexpr uint32_t GenericSlotCount = static_cast< uint32_t >( GenericSlot::Count );

        /// Acquire a Generic Slot and set the Description.
        ///
        /// If a Generic Slot is never Acquired the Description will default to "Not Fitted"
        /// The description MUST be a string literal or something that otherwise
        /// has a long enough lifetime that it will not be prematurely destroyed.
        ///
        /// May return nullptr when all Generic Slots are used up.
        /// For convenient and nullptr safe usage:
        /// {
        ///     static auto* pmonitor = PerformanceMonitor::Acquire( "Sample Text" );
        ///     ScopedInterval interval( pmonitor );
        ///     ...
        ///     ... Code under measurement here ...
        ///     ...
        /// }
        ///
        static HamJet::RTE::Diagnostics::IntervalDiagnostic* Acquire( const char* pdescription );

        /// Get the monitor corresponding to the given slot.
        /// If the slot doesn't exist, will return the useless Null Monitor, but will otherwise be safe.
        ///
        static HamJet::RTE::Diagnostics::IntervalDiagnostic& Diagnostic( DedicatedSlot slot );

        /// Get the monitor corresponding to the given slot.
        /// Should only be used in Diagnostics Code-Gen.
        /// Users of Generic Slots should call Acquire.
        /// If the slot doesn't exist, will return the useless Null Monitor, but will otherwise be safe.
        ///
        static HamJet::RTE::Diagnostics::IntervalDiagnostic& Diagnostic( GenericSlot slot );

        /// Descriptions can only be obtained for Generic Slots.
        /// Getting a Description out of this range will return "Invalid". but will otherwise be safe.
        ///
        static const char* Description( GenericSlot slot );

        /// Periodically Clear all Diagnostics to remove outliers from the average,
        /// except the FileSaveTime as that only happens rarely.
        /// Note that the Tick rate here is just to ensure the Expiry is checked,
        /// it does not Clear on every call.
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

    private:
        static HamJet::RTE::Diagnostics::IntervalDiagnostic _nullDiagnostic;
        static HamJet::RTE::Diagnostics::IntervalDiagnostic _dedicatedDiagnostics[DedicatedSlotCount];

        static HamJet::RTE::Diagnostics::IntervalDiagnostic _genericDiagnostics[GenericSlotCount];
        static uint32_t _loanedGenericDiagnosticCount;
        static const char* _description[GenericSlotCount];

        /// Reset all Diagnostics every 1 minute.
        static constexpr uint32_t _ResetTime = 60 * 1000;
        static HamJet::RTE::Timing::ExpiryTimer _resetTimer;

    };

}
