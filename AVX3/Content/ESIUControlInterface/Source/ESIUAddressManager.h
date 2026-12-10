#pragma once

#include <AVX3SystemModel/SystemConstraints.h>
#include <ISO11783Comms/AddressClaimSTM.h>
#include <HamRTime/Memory/Heap.h>
#include <HJNetworkComms/NetworkPort.h>

namespace AVX3
{
    class ESIUAddressManager
    {
    public:
        static constexpr uint8_t MaxAddressClaims = ( 5 );

        /// Get notified when the External Network has been set-up by the Network Stack.
        /// Called AFTER the initial load of the Node Record. We use this to delay the first call to Configure() until AFTER the External Network
        /// has been built.
        ///
        /// @attribute Handler(ExternalNetwork0Established, Function)
        static void HandleExternalNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

        // Returns the address for the bound HV Power System. If the address has not been claimed then Address::Null is
        // returned instead.
        static HamJet::Types::XCTypes::Address GetHVPowerSystemAddress( HamJet::Types::HJTypes::ElectricalSystemScope scope );

        // Returns the address for the requested propulsion line. If the address has not been claimed then Address::Null
        // is returned instead.
        static HamJet::Types::XCTypes::Address GetElectricPropulsionAddress( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Handle a selected set of "canary" PGs here to identify whether our Peer is still sending on an Address we share.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNDCLinkStatus)
        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNHighVoltagePowerSystemStatus)
        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNBatterySystemStatus)
        ///
        template<typename PG>
        static void Handle( [[maybe_unused]] const PG& message, HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
        {
            if ( sourceNetwork != _network )
            {
                return;
            }

            ResetRetryCountdown( sourceAddress );
        }

    private:
        using AddressClaimVector = HamJet::RTE::Collections::ReferenceVector<HamJet::Comms::ISO11783::AddressClaimSTM, MaxAddressClaims>;

        static constexpr uint32_t _RequiredAddressClaimHeapSize = sizeof( HamJet::Comms::ISO11783::AddressClaimSTM ) * MaxAddressClaims;

        // Tick rate is 1s, so this means 5s of not seeing any of the expected PGs
        // form a shared address before retrying
        static constexpr uint8_t _TicksBeforeRetrySharedClaim = 5;

        static uint8_t _addressClaimMemory[_RequiredAddressClaimHeapSize];
        static HamJet::RTE::Memory::Heap _addressClaimHeap;

        static constexpr uint32_t _RequiredNameDataHeapSize = sizeof( HamJet::Comms::ISO11783::AddressClaimNameData ) * MaxAddressClaims;
        static uint8_t _nameDataMemory[_RequiredNameDataHeapSize];
        static HamJet::RTE::Memory::Heap _nameDataHeap;

        // All address claims including those exclusive to this node and shared claims.
        static AddressClaimVector _addressClaims;
        // These claims are shared between nodes. Only the node with the ethernet mux will actively claim them.
        static AddressClaimVector _sharedAddressClaims;


        // When multiple nodes have the Ethernet Mux (due to a comms failure between them), but
        // each still has comms to at least one source of data, they will all try to claim the
        // shared address. This will be resolved via Address Claim, i.e. arbitrarily based on the NAME
        // data as a tie-breaker.
        // If the node with the address ends up relinquishing the Mux, there's no mechanism to signal
        // that it has relinquished the address so there is nothing to trigger the remaining peer with
        // the Mux to take over the shared address.
        // Seeing the node that successfully claimed the address falling silent triggers a retry of
        // the previously failed claim.
        // See http://hamctl/trac/ticket/10433
        //
        // 1:1 indexed with each shared claim:
        static uint8_t _retrySharedClaimCountdown[MaxAddressClaims];
        // These address claims should not be claimed by any other node.
        static AddressClaimVector _exclusiveAddressClaims;

        static HamJet::Comms::Network::NetworkPortReference _network;

        // Initialise memory for any required address claims. Called on parameters loaded.
        // Attach address claims to the network port. Called on network started.
        static void Configure();
        // Claim or release any shared addresses, depending on the state of the EthernetMux.
        static void SetClaimState();

        // Returns true if we have successfully claimed the address.
        static bool AddressIsClaimed( HamJet::Types::XCTypes::Address address );

        static void ResetRetryCountdown( HamJet::Protocols::ISO11783Protocol::Address sourceAddress );
    };
}
