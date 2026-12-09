/// Monitors the Backup Bus for expected units and raises faults if they
/// are not seen or if unexpected units are seen.
///
/// @file PCUBackupControlUnitMonitor.h
/// @date 22/02/2017
///

#pragma once

// Includes
#include "BusStatus.h"

#include "AVX3SystemModel/SystemConstraints.h"


namespace AVX3
{
    class PCUBackupControlUnitMonitor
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

        /// To support 12 Not OK Units, we send one every 200ms
        /// before starting the next cycle after 3s.
        ///
        /// @attribute Handler(CommandTick, 200)
        ///
        static void AnnounceNextNotOKUnit();

        /// The timing of the AnnouncementCycle needs to work for the worst case number of Not OK Units:
        static constexpr uint32_t MaximumAnnounceableNotOKUnits = ( 3000 / 200 );
        static_assert( MaximumAnnounceableNotOKUnits >=
                       HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNotOKBackupBusUnits,
                       "Cannot successfully announce all Not OK Units in the worst case" );

        /// Indicate Backup Bus Faults - UnexpectedUnitsSeen and ExpectedUnitsMissing
        static bool UnexpectedBackupBusUnitsSeen() { return _backupBusStatus.UnexpectedUnitsSeen(); }
        static bool ExpectedBackupBusUnitsMissing() { return _backupBusStatus.ExpectedUnitsMissing(); }
        static bool ExpectedBackupBusNodesMissing() { return _backupBusStatus.ExpectedNodesMissing(); }
        static bool ExpectedBackupBusNodesNotOperational() { return _backupBusStatus.ExpectedNodesNotOperational(); }

        /// Diagnostics for Backup Bus Unit Monitor
        static HamJet::Types::HJTypes::GUID28 UnexpectedBackupBusUnitGUID() { return _backupBusStatus.UnexpectedUnitGUID(); }
        static HamJet::Types::HJTypes::GUID28 MissingExpectedBackupBusUnitGUID() { return _backupBusStatus.MissingExpectedUnitGUID(); }

        static uint8_t GetBackupBusAddresses( BusStatus::AddressArray& recordedAddresses );

    private:
        /// Private constructor as this is a static class
        PCUBackupControlUnitMonitor() = delete;
        ~PCUBackupControlUnitMonitor() = default;

        // Backup Bus
        static const BusStatus::GetAddressesFunction _GetBackupBusAddressesFunction;
        static const BusStatus::FindNodeFunction _FindNodeFunction;
        static const BusStatus::ExpectedUnitTypeFixedSizeArray<1> _ExpectedBackupBusUnitTypes;
        static const uint_fast8_t _MaximumBackupBusUnits =
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBIUs /
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines;
        static BusStatus::ExpectedUnit _expectedBackupBusUnits[_MaximumBackupBusUnits];
        static BusStatus _backupBusStatus;

        static uint32_t _announcementCycle;
    };

}
