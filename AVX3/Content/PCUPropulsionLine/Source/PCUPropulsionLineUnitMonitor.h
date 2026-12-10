/// Monitors the PropulsionLine and Local Buses for expected units and raises faults if they
/// are not seen or if unexpected units are seen.
///
/// @file PCUPropulsionLineUnitMonitor.h
/// @date 22/02/2017
///

#pragma once

// Includes
#include "BusStatus.h"

#include "AVX3SystemModel/SystemConstraints.h"


namespace AVX3
{
    class PCUPropulsionLineUnitMonitor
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

        /// To support 14 Not OK Units (this includes an allowance for 2 JCUs, 3 DP units, 1 ESIU and 1 PCXU ), we send
        /// one every 200ms before starting the next cycle after 3s.
        ///
        /// @attribute Handler(CommandTick, 200)
        ///
        static void AnnounceNextNotOKUnit();

        /// The timing of the AnnouncementCycle needs to work for the worst case number of Not OK Units (1x missing + 1x unexpected):
        static constexpr uint32_t MaximumAnnounceableNotOKUnits = ( 3000 / 200 );
        static_assert( MaximumAnnounceableNotOKUnits >=
                       HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNotOKPropulsionLineBusUnits,
                       "Cannot successfully announce all Not OK Units in the worst case" );

        /// Indicate PropulsionLine Bus Faults - UnexpectedUnitsSeen and ExpectedUnitsMissing
        static bool UnexpectedPropulsionLineBusUnitsSeen() { return _propulsionLineBusStatus.UnexpectedUnitsSeen(); }
        static bool ExpectedPropulsionLineBusUnitsMissing() { return _propulsionLineBusStatus.ExpectedUnitsMissing(); }
        static bool ExpectedPropulsionLineBusNodesMissing() { return _propulsionLineBusStatus.ExpectedNodesMissing(); }
        static bool ExpectedPropulsionLineBusNodesNotOperational() { return _propulsionLineBusStatus.ExpectedNodesNotOperational(); }

        /// Indicate Local Bus Faults - UnexpectedUnitsSeen and ExpectedUnitsMissing
        static bool UnexpectedLocalBusUnitsSeen() { return _localBusStatus.UnexpectedUnitsSeen(); }
        static bool ExpectedLocalBusUnitsMissing() { return _localBusStatus.ExpectedUnitsMissing(); }
        static bool ExpectedLocalBusNodesMissing() { return _localBusStatus.ExpectedNodesMissing(); }
        static bool ExpectedLocalBusNodesNotOperational() { return _localBusStatus.ExpectedNodesNotOperational(); }

        /// Diagnostics for PropulsionLine Bus Unit Monitor
        static HamJet::Types::HJTypes::GUID28 UnexpectedPropulsionLineBusUnitGUID()
        {
            return _propulsionLineBusStatus.UnexpectedUnitGUID();
        }

        static HamJet::Types::HJTypes::GUID28 MissingExpectedPropulsionLineBusUnitGUID()
        {
            return _propulsionLineBusStatus.MissingExpectedUnitGUID();
        }

        /// Diagnostics for Local Bus Unit Monitor
        static HamJet::Types::HJTypes::GUID28 UnexpectedLocalBusUnitGUID() { return _localBusStatus.UnexpectedUnitGUID(); }
        static HamJet::Types::HJTypes::GUID28 MissingExpectedLocalBusUnitGUID() { return _localBusStatus.MissingExpectedUnitGUID(); }

    private:
        /// Private constructor as this is a static class
        PCUPropulsionLineUnitMonitor() = delete;
        ~PCUPropulsionLineUnitMonitor() = default;

        static const BusStatus::GetAddressesFunction _GetPropulsionLineBusAddressesFunction;
        static const BusStatus::GetAddressesFunction _GetLocalBusAddressesFunction;
        static const BusStatus::FindNodeFunction _FindNodeFunction;

        // PropulsionLine Bus
        static const BusStatus::ExpectedUnitTypeFixedSizeArray<4> _ExpectedPropulsionLineBusUnitTypes;
        static const uint_fast8_t _MaximumPropulsionLineBusUnits =
                                                        HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnitsPerPropulsionLineBus;
        static BusStatus::ExpectedUnit _expectedPropulsionLineBusUnits[_MaximumPropulsionLineBusUnits];
        static BusStatus _propulsionLineBusStatus;

        // Local Bus
        static const BusStatus::ExpectedUnitTypeFixedSizeArray<1> _ExpectedLocalBusUnitTypes;
        //PENDING:(WLF:) This should probably also come from "AVX3SystemModel/SystemConstraints.h"
        static const uint_fast8_t _MaximumLocalBusUnits = 1;
        static BusStatus::ExpectedUnit _expectedLocalBusUnits[_MaximumLocalBusUnits];
        static BusStatus _localBusStatus;

        static uint32_t _announcementCycle;
    };

}
