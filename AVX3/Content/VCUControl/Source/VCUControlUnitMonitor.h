/// Monitors the System Ring Bus and Extension Bus for expected units and raises
/// faults if they are not seen or if unexpected units are seen.
///

#pragma once

// Includes
#include "BusStatus.h"

#include "AVX3SystemModel/SystemConstraints.h"


namespace AVX3
{
    class VCUControlUnitMonitor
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

        /// To support 60 Not OK Units, we send one every 50ms
        /// before starting the next cycle after 3s.
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void AnnounceNextNotOKUnit();

        /// The timing of the AnnouncementCycle needs to work for the worst case number of Not OK Units:
        static constexpr uint32_t MaximumAnnounceableNotOKUnits = ( 3000 / 50 );
        static_assert( MaximumAnnounceableNotOKUnits >=
                       HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNotOKRingBusUnits +
                       HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNotOKExtensionBusUnits,
                       "Cannot successfully announce all Not OK Units in the worst case" );

        /// Indicate System Ring Bus Faults - UnexpectedUnitsSeen and ExpectedUnitsMissing
        static bool UnexpectedSystemRingBusUnitsSeen() { return _systemRingBusStatus.UnexpectedUnitsSeen(); }
        static bool ExpectedSystemRingBusUnitsMissing() { return _systemRingBusStatus.ExpectedUnitsMissing(); }
        static bool ExpectedSystemRingBusNodesMissing() { return _systemRingBusStatus.ExpectedNodesMissing(); }
        static bool ExpectedSystemRingBusNodesNotOperational() { return _systemRingBusStatus.ExpectedNodesNotOperational(); }

        /// Indicate Extension Bus Faults - UnexpectedUnitsSeen and ExpectedUnitsMissing
        static bool UnexpectedExtensionBusUnitsSeen() { return _extensionBusStatus.UnexpectedUnitsSeen(); }
        static bool ExpectedExtensionBusUnitsMissing() { return _extensionBusStatus.ExpectedUnitsMissing(); }
        static bool ExpectedExtensionBusNodesMissing() { return _extensionBusStatus.ExpectedNodesMissing(); }
        static bool ExpectedExtensionBusNodesNotOperational() { return _extensionBusStatus.ExpectedNodesNotOperational(); }

        /// Determine whether there is anything expected on the Extension Bus.
        /// Used to inform whether to mask faults with the Extension Bus CAN Port.
        static bool ExtensionBusIsEmpty() { return ( _extensionBusStatus.ExpectedUnitCount() == 0 ); }

        /// Diagnostics for System Ring Bus Unit Monitor
        static HamJet::Types::HJTypes::GUID28 UnexpectedSystemRingBusUnitGUID() { return _systemRingBusStatus.UnexpectedUnitGUID(); }
        static HamJet::Types::HJTypes::GUID28 MissingExpectedSystemRingBusUnitGUID() { return _systemRingBusStatus.MissingExpectedUnitGUID(); }

        /// Diagnostics for Extension Bus Unit Monitor
        static HamJet::Types::HJTypes::GUID28 UnexpectedExtensionBusUnitGUID() { return _extensionBusStatus.UnexpectedUnitGUID(); }
        static HamJet::Types::HJTypes::GUID28 MissingExpectedExtensionBusUnitGUID() { return _extensionBusStatus.MissingExpectedUnitGUID(); }

    private:
        /// Private constructor as this is a static class
        VCUControlUnitMonitor() = delete;
        ~VCUControlUnitMonitor() = default;

        static const BusStatus::GetAddressesFunction _GetSystemRingBusAddresses;
        static const BusStatus::GetAddressesFunction _GetExtensionBusAddresses;
        static const BusStatus::FindNodeFunction _FindNodeFunction;

        // System Ring Bus
        static constexpr uint32_t _ExpectedSystemRingBusUnitTypeCount = 18;
        using ExpectedSystemRingBusUnitTypes = BusStatus::ExpectedUnitTypeFixedSizeArray<_ExpectedSystemRingBusUnitTypeCount>;
        static const ExpectedSystemRingBusUnitTypes _ExpectedSystemRingBusUnitTypes;

        static constexpr uint32_t _ExtraAllowedSystemRingBusUnitTypeCount = 3;
        using ExtraAllowedSystemRingBusUnitTypes = BusStatus::ExpectedUnitTypeFixedSizeArray<_ExtraAllowedSystemRingBusUnitTypeCount>;
        static const ExtraAllowedSystemRingBusUnitTypes _ExtraAllowedSystemRingBusUnitTypes;

        static constexpr uint32_t _MaximumSystemRingBusUnits =
                                                        HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnitsPerCrossSegment +
                                                        HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPCUs +
                                                        // +1 for the Peer VCU
                                                        1;
        static BusStatus::ExpectedUnit _expectedSystemRingBusUnits[_MaximumSystemRingBusUnits];

        // Currently the only use-case for ignored units is propulsion-line
        // ESIUs that are visible on the ring bus, which we should not count as
        // unexpected if seen, but also not complain if we do see them.
        static constexpr uint32_t _MaximumIgnoredSystemRingBusUnits = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemInterfaces;
        static BusStatus::IgnoredUnit _ignoredSystemRingBusUnits[_MaximumIgnoredSystemRingBusUnits];

        static BusStatus _systemRingBusStatus;

        // Extension Bus
        static constexpr uint32_t _ExpectedExtensionBusUnitTypeCount = 1;
        using ExpectedExtensionBusUnitTypes = BusStatus::ExpectedUnitTypeFixedSizeArray<_ExpectedExtensionBusUnitTypeCount>;
        static const ExpectedExtensionBusUnitTypes _ExpectedExtensionBusUnitTypes;

        static constexpr uint32_t _ExtraAllowedExtensionBusUnitTypeCount = 17;
        using ExtraAllowedExtensionBusUnitTypes = BusStatus::ExpectedUnitTypeFixedSizeArray<_ExtraAllowedExtensionBusUnitTypeCount>;
        static const ExtraAllowedExtensionBusUnitTypes _ExtraAllowedExtensionBusUnitTypes;
        // This is the maximum number of NTUs on the Extension Bus...
        static const uint32_t _MaximumExtensionBusUnits =
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteNetworkExtendersPerExtensionBus;
        static BusStatus::ExpectedUnit _expectedExtensionBusUnits[_MaximumExtensionBusUnits];
        static BusStatus _extensionBusStatus;

        static uint32_t _announcementCycle;
    };

}
