/// Monitors the Cross Bus for expected units and raises faults if they
/// are not seen or if unexpected units are seen.
///

#pragma once

// Includes
#include "BusStatus.h"

#include "AVX3SystemModel/SystemConstraints.h"

namespace AVX3
{
    class CCUControlUnitMonitor
    {
    public:
        /// Handle a new NodeRecord loaded.
        ///
        /// @attribute Handler(NewNodeRecordLoaded, Function )
        ///
        static void HandleNewNodeRecordLoaded();

        /// @attribute Handler(CommandTick, 1000)
        ///
        static void UpdateExpectedUnitStatus();

        /// @attribute Handler(CommandTick, 3000)
        ///
        static void StartNextAnnouncementCycle();

        /// To support 34 (PENDING HLDM 591) Not OK Units, we send one every 50ms
        /// before starting the next cycle after 3s.
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void AnnounceNextNotOKUnit();

        /// The timing of the AnnouncementCycle needs to work for the worst case number of Not OK Units:
        static constexpr uint32_t MaximumAnnounceableNotOKUnits = ( 3000 / 50 );
        static_assert( MaximumAnnounceableNotOKUnits >= HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNotOKDistributorSystemUnits,
                       "Cannot successfully announce all Not OK Units in the worst case" );

        /// Indicate Cross Bus Faults - UnexpectedUnitsSeen and ExpectedUnitsMissing
        static bool UnexpectedCrossBusUnitsSeen() { return _crossBusStatus.UnexpectedUnitsSeen(); }
        static bool ExpectedCrossBusUnitsMissing() { return _crossBusStatus.ExpectedUnitsMissing(); }
        static bool ExpectedCrossBusNodesMissing() { return _crossBusStatus.ExpectedNodesMissing(); }
        static bool ExpectedCrossBusNodesNotOperational() { return _crossBusStatus.ExpectedNodesNotOperational(); }

        /// Diagnostics for Cross Bus Unit Monitor
        static HamJet::Types::HJTypes::GUID28 UnexpectedCrossBusUnitGUID() { return _crossBusStatus.UnexpectedUnitGUID(); }
        static HamJet::Types::HJTypes::GUID28 MissingExpectedCrossBusUnitGUID() { return _crossBusStatus.MissingExpectedUnitGUID(); }

    private:
        /// Private constructor as this is a static class
        CCUControlUnitMonitor() = delete;
        ~CCUControlUnitMonitor() = default;

        static const BusStatus::GetAddressesFunction _GetCrossBusAddressesFunction;
        static const BusStatus::FindNodeFunction _FindNodeFunction;

        // Cross Bus
        static constexpr uint32_t _ExpectedCrossBusUnitTypesCount = 16;
        using ExpectedCrossBusUnitTypes = BusStatus::ExpectedUnitTypeFixedSizeArray<_ExpectedCrossBusUnitTypesCount>;
        static const ExpectedCrossBusUnitTypes _ExpectedCrossBusUnitTypes;

        static constexpr uint32_t _ExtraAllowedSystemRingBusUnitTypeCount = 1;
        using ExtraAllowedSystemRingBusUnitTypes = BusStatus::ExpectedUnitTypeFixedSizeArray<_ExtraAllowedSystemRingBusUnitTypeCount>;
        static const ExtraAllowedSystemRingBusUnitTypes _ExtraAllowedSystemRingBusUnitTypes;

        static constexpr uint32_t _MaximumBridgedRingBusUnits =
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumCrossBusUnitsPerBridgedRingBus +
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumCCUs;

        static BusStatus::ExpectedUnit _expectedCrossBusUnits[_MaximumBridgedRingBusUnits];
        static BusStatus _crossBusStatus;

        static uint32_t _announcementCycle;
    };

}
