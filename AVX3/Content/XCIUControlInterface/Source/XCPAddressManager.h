/// Manages the Addresses claimed on the J1939/ISO11783 External Network for use by XCP messages.
///

#pragma once

// Includes
#include "HamRTime/Memory/Heap.h"
#include "XCTypes/Types.h"
#include "HJTypes/Types.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3NodeRecords/XCIUControlInterfaceNodeRecord.h"


// Types

namespace AVX3
{
    /// Manages the Addresses claimed on the J1939/ISO11783 External Network for use by XCP messages.
    ///
    class XCPAddressManager
    {
    public:
        /// Initialise External Network Address Management.
        /// NOTE: MUST be called before the 'ExternalNetworkEstablished' or 'NewNodeRecordLoaded' Triggers or you will suffer a _TRACE_ASSERT_()...
        static void Init();

        /// Check that all of the J1939 Addressing Parameters are correct and legal
        static bool ParametersAreSupported( const XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection& dataToCheck,
                                            uint_fast8_t propulsionLineCount );

        /// Returns true if any of the currently active Address Claims have failed to claim an Address.
        ///
        static bool AnyAddressClaimHasFailed();

        /// Translate a Propulsion-Line Location to an XCP 'Instance' (which is XCP 'Number' - 1)
        /// The translation matrix depends on the total number of Propulsion-Lines in the vessel.
        ///
        /// "In bA1, waterjets and engines are numbered consecutively from port to starboard starting at 1.
        ///  In a twin installation, the port waterjet will be instance 1 and the starboard waterjet instance 2.
        ///  Note that a blue ARROW 1 installation may only have one XCI. The XCI function instance will always be 1."
        ///
        static uint32_t ToInstance( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Translate a XCP 'Instance' (which is XCP 'Number' - 1) to a Propulsion-Line Location.
        /// The translation matrix depends on the total number of Propulsion-Lines in the vessel.
        ///
        /// "In bA1, waterjets and engines are numbered consecutively from port to starboard starting at 1.
        ///  In a twin installation, the port waterjet will be instance 1 and the starboard waterjet instance 2.
        ///  Note that a blue ARROW 1 installation may only have one XCI. The XCI function instance will always be 1."
        ///
        static HamJet::Types::HJTypes::PropulsionLineLocation ToLocation( uint_fast8_t instance );


        static uint32_t ToFunctionAndInstance( HamJet::Protocols::ISO11783Protocol::Address address, HamJet::Types::XCTypes::Function& function );
        static HamJet::Protocols::ISO11783Protocol::Address ToAddress( HamJet::Types::XCTypes::Function function, uint_fast8_t instance );
        static HamJet::Protocols::ISO11783Protocol::Address ToAddress( uint_fast8_t globalControlStationIndex );
        static HamJet::Protocols::ISO11783Protocol::Address ToAddress( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Protocols::ISO11783Protocol::Address ToEngineAddress( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Get notified after an attempt to load Parameters.
        /// This is called FIRST - before NewNodeRecordLoaded() and SystemModelUpdated().
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        static void HandleNewParametersLoaded();

        /// Get notified after an attempt to load a NodeRecord.
        /// This is called after EVERYTHING else Node-Record-related (so Parameters have been loaded, and the SystemModel has been built),
        /// *BUT* BEFORE ExternalNetworkEstablished(). So we need to delay the first call to Configure() until AFTER the External Network has been
        /// built.
        ///
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        static void HandleNewNodeRecordLoaded();

        /// Get notified when the External Network has been set-up by the Network Stack.
        /// Called AFTER the initial load of the Node Record. We use this to delay the first call to Configure() until AFTER the External Network
        /// has been built.
        ///
        /// @attribute Handler(ExternalNetwork0Established, Function)
        static void HandleExternalNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Get notified when an Address Claim does something notable.
        /// We use this to step through our required Address Claims consecutively.
        ///
        ///  @attribute Handler(AddressClaimSTMSignal, Function)
        static void HandleAddressClaimSignal( const HamJet::Comms::ISO11783::AddressClaimSTM* psignallingAddressClaimSTM,
                                              HamJet::Comms::ISO11783::AddressClaimSTM::Signal signal );

    private:
        // Private constructor as this is a static class
        XCPAddressManager() = delete;
        ~XCPAddressManager() = default;

        static void Configure();

        // Add up what we need for Stations, Waterjets, and Engines.
        // The Address for THIS XCIU is managed by the External Network Port itself (as its 'Native' Address).
        static constexpr uint_fast8_t _MaxAddressClaims = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations +
                                                          ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines * 2 ) +
                                                          // Plus one for the Electrical System Alarm Controller
                                                          1;
        static constexpr uint32_t _RequiredAddressClaimHeapSize = sizeof( HamJet::Comms::ISO11783::AddressClaimSTM ) * _MaxAddressClaims;
        static uint8_t _addressClaimMemory[_RequiredAddressClaimHeapSize];
        static HamJet::RTE::Memory::Heap _addressClaimHeap;

        // Each one needs its own Name Data
        static constexpr uint32_t _RequiredNameDataHeapSize = sizeof( HamJet::Comms::ISO11783::AddressClaimNameData ) * _MaxAddressClaims;
        static uint8_t _nameDataMemory[_RequiredNameDataHeapSize];
        static HamJet::RTE::Memory::Heap _nameDataHeap;

        template<uint32_t Capacity>
        using AddressClaimVector = HamJet::RTE::Collections::ReferenceVector<HamJet::Comms::ISO11783::AddressClaimSTM, Capacity>;
        template<uint32_t Capacity>
        using AddressClaimNameDataVector = HamJet::RTE::Collections::ReferenceVector<HamJet::Comms::ISO11783::AddressClaimNameData, Capacity>;

        static AddressClaimVector<_MaxAddressClaims> _allAddresses;
        using StationAddressesVector = AddressClaimVector<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations>;
        using WaterjetAddressesVector = AddressClaimVector<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using EngineAddressesVector = AddressClaimVector<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        static StationAddressesVector _stations;
        static WaterjetAddressesVector _waterjets;
        static EngineAddressesVector _engines;
        static HamJet::Comms::ISO11783::AddressClaimSTM* _pelectricalSystemAlarmController;

        using StationNamesVector = AddressClaimNameDataVector< HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations>;
        using WaterjetNamesVector = AddressClaimNameDataVector<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using EngineNamesVector = AddressClaimNameDataVector<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        static StationNamesVector _stationNames;
        static WaterjetNamesVector _waterjetNames;
        static EngineNamesVector _engineNames;
        static HamJet::Comms::ISO11783::AddressClaimNameData* _pelectricalSystemAlarmControllerName;

        // Keep a pointer to the External Network Port 'Native' Address Claimer for checking for "Couldn't Claim" when we need to...
        // Once set, this value will NEVER change for as long as this software is running - we never tear-down and re-create the Network Ports...
        static const HamJet::Comms::ISO11783::AddressClaimSTM* _pexternalPortAddressClaim;
    };

}
// namespace AVX3
