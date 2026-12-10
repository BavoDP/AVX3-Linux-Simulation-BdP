/// Ethernet Mux Manager
///

#pragma once

#include "NegotiatedMultiplexer.h"
#include "AVX3NodeRecords/ESIUControlInterfaceNodeRecord.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "ChargeControllerManager.h"

#include <optional>
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Threading/AutoLock.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "HamRTime/Utilities/ExpiringCache.h"

#include "HJTypes/Types.h"
#include "HJTypes/Convert.h"

#include "HJInternetComms/UDPService.h"

namespace AVX3
{
    struct EthernetMuxManagerDiagnostics
    {
        // We depend on the default constructor to reset all Diagnostics
        EthernetMuxManagerDiagnostics() = default;

        // These are not guarded by the mutex: they are only updated on HandlePeerData.
        // If access is non-atomic, it shouldn't be a big deal as this should change very slowly and a glitched Diagnostic is not the worst.
        // On the plus side, this means Diagnostics requests shouldn't interfere with actual operation.
        HamJet::Types::HJTypes::GUID32 MuxHolderNodeGUID = HamJet::Types::HJTypes::GUID32::None;
        HamJet::Types::HJTypes::IPv4Address MuxHolderIPAddress = HamJet::Types::HJTypes::IPv4Address::Invalid;

        // These fields are copied on Tick, which means they may lag a little. This is not a big deal for Diagnostics.
        bool MuxIsFitted = false;
        bool HasMux = false;
        bool WantMux = false;

        /// PENDING: This should be using the plain IPv4Address, but we don't support sending structs via diagnostics
        /// Instead, encode as a uint32, where the LSB is Address0 and MSB is Address3, etc
        uint32_t MuxHolderIPAddressAsUInt32() const { return HamJet::Types::HJTypes::Convert::IPv4AddressToUInt32( MuxHolderIPAddress ); }

        // The full Node GUID is what uniquely identifies the Node, however as a raw Diagnostic (without any extra interpretation in Field Support)
        // it's not that useful. A pair of Unit GUID/Node Number Diagnostics are more usable for a human. Currently the Node Number is always the same
        // (as this is only used in the ESIUControlInterface Node) so just the UnitGUID is enough for now.
        HamJet::Types::HJTypes::GUID28 MuxHolderUnitGUID() const { return HamJet::Types::HJTypes::Convert::ToUnitGUID( MuxHolderNodeGUID ); }
    };

    class EthernetMuxManager
    {
    public:
        /// MUST be called on the Main Task, as this Opens a UDP Client which must be on the Main Thread.
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        static_assert( NegotiatedMultiplexer::ExpectedTickRate == 100 );
        /// Must be on the Main Tick, as this sends on the UDP Client which must be on the Main Thread.
        ///
        /// @attribute Handler(MainTick, 100)
        ///
        static void Tick();

        static HamJet::Types::HJTypes::Discrete MuxState();

        /// Do we have the Mux? Note, NotFitted is treated as YES here.
        /// If the MuxState is NotFitted, it means that we don't need the Mux to operate.
        ///
        static bool HasMux();

        /// If any of our Peers (which excludes the local Node) require the Powerplant, and we have the Mux,
        /// we must act on their behalf to ensure that the Powerplant is enabled.
        /// This only takes into account the "current" Peers, ie those who have not expired.
        ///
        static bool AnyPeerRequiresPowerplant();

        /// If any of our Peers (which excludes the local Node) require the System Reset, and we have the Mux,
        /// we must act on their behalf to ensure that the Reset requirement is correctly indicated and handled.
        /// This only takes into account the "current" Peers, ie those who have not expired.
        ///
        static bool AnyPeerSystemResetIsRequired();

        /// Returns the highest Shore Charging Plug Inlet Cycle Count for the given inlet index, as reported by (any of) our Peers.
        ///
        static HamJet::Types::HJTypes::ValidatedUInt16 HighestPeerShoreChargingPlugLockCount( uint8_t inletIndex );

        /// Returns the Propulsion Power required for the given Location, as reported by (any of) our Peers.
        /// If multiple Peers are reporting this Location, the highest, In-Range value will be taken.
        ///
        /// This only takes into account the "current" Peers, ie those who have not expired.
        ///
        static HamJet::Types::HJTypes::PowerUltraHighBipolar RequiredPropulsionPower( HamJet::Types::HJTypes::PropulsionLineLocation location );

        // Diagnostics:
        static const EthernetMuxManagerDiagnostics& Diagnostics() { return _diagnostics; }
        // Both of these Counts always exclude the local Node:
        static uint16_t TotalPeerCount();
        // "Current" means last seen within the last Peer Expiry Time (1s)
        static uint16_t CurrentPeerCount();

    private:
        EthernetMuxManager() = delete;
        ~EthernetMuxManager() = delete;

        // Extra information appended to the NegotiatedMultiplexerData:
        struct ElectricalSystemStatus
        {
            // Use the MaximumPropulsionLineCount from the ESIU's node record rather than SystemConstraints as the ESIU
            // doesn't need to support as many propulsion-lines as SystemConstraints defines
            static constexpr uint32_t MaximumPropulsionLineCount = ESIUControlInterfaceNodeRecord::BindingSection::AVX3Section::MaximumPropulsionLineCount;
            using PowerMap = HamJet::RTE::Collections::UnorderedFlatMap<
                HamJet::Types::HJTypes::PropulsionLineLocation,
                HamJet::Types::HJTypes::PowerUltraHighBipolar,
                MaximumPropulsionLineCount>;

            // 3 bits covers us for 0..6 Propulsion-Lines, nothing to be gained by optimising for only 4 as 2 bits isn't enough
            static_assert( MaximumPropulsionLineCount == 4, "Need to adjust PropulsionLineCountWidth" );
            static constexpr uint32_t PropulsionLineCountWidth = 3;
            static constexpr uint32_t PowerMapWidth = PropulsionLineCountWidth +
                ( MaximumPropulsionLineCount * ( HamJet::Types::Width<PowerMap::key_type>() +
                                                 HamJet::Types::Width<PowerMap::mapped_type>() ) );

            ElectricalSystemStatus() = default;

            static_assert( ChargeControllerManager::MaximumInletsPerChargeController == 1,
                           "Need to modify initialiser for ShoreChargingPlugLockCount" );
            ElectricalSystemStatus( bool requiresPowerplant, PowerMap requiredPower, bool systemResetIsRequired,
                                    HamJet::Types::HJTypes::ValidatedUInt16 shoreChargingPlugLockCount ) :
                RequiresPowerplant( requiresPowerplant ),
                RequiredPower( requiredPower ),
                SystemResetIsRequired( systemResetIsRequired ),
                ShoreChargingPlugLockCount{ shoreChargingPlugLockCount }
            {}

            explicit ElectricalSystemStatus( HamJet::Data::Utilities::Unpacker& unpacker ) :
                RequiresPowerplant( HamJet::Types::UnpackUsingNativeWidth<decltype( RequiresPowerplant )>( unpacker ) )
            {
                // Required Power:
                {
                    const auto count = HamJet::Types::UnpackFrom<uint8_t, PropulsionLineCountWidth>( unpacker );
                    for ( uint32_t i = 0; i < count; i++ )
                    {
                        const auto location = HamJet::Types::UnpackFrom<PowerMap::key_type>( unpacker );
                        const auto power = HamJet::Types::UnpackFrom<PowerMap::mapped_type>( unpacker );
                        RequiredPower.Insert( { location, power } );
                    }
                }

                SystemResetIsRequired = HamJet::Types::UnpackUsingNativeWidth<decltype( SystemResetIsRequired )>( unpacker );

                for ( auto& lockCount : ShoreChargingPlugLockCount )
                {
                    lockCount = HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ValidatedUInt16>( unpacker );
                }

                // Consume the middle fill bits, probably doesn't matter but it's the right thing to do in case
                // multiple objects are in the same unpacker.
                unpacker.SkipToBoundary();
            }

            // The "Powerplant" must be enabled based on whether any of the Peers require it. This may have consequences such as connecting batteries,
            // starting Gensets, etc, but without this Electric Propulsion will not be available.
            bool RequiresPowerplant;
            // We broadcast the Required Power for all bound Propulsion-Lines:
            PowerMap RequiredPower;
            // We broadcast whether we think the Electrical System requires a reset.
            // This should be identical to our Peer, except for the Propulsion-Lines that aren't shared.
            bool SystemResetIsRequired;
            // The shore charging plug inlet cycle count
            HamJet::Types::HJTypes::ValidatedUInt16 ShoreChargingPlugLockCount[ChargeControllerManager::MaximumInletsPerChargeController];

            // PENDING: Anything else that relies on information that can be unique to a single ESIU that needs to affect the shared ECS,
            // and therefore must be communicated to the Mux Holder to act on its behalf, must be added here (and then handled properly where required).

            static constexpr uint32_t ShoreChargingPlugLockCountArrayWidth =
                HamJet::Types::Width<std::remove_all_extents_t<decltype( ShoreChargingPlugLockCount )>>() *
                NUM_ELEMS( ShoreChargingPlugLockCount );

            static constexpr uint32_t Width =
            {
                HamJet::Types::NativeWidth<decltype( RequiresPowerplant )>() +
                PowerMapWidth +
                HamJet::Types::NativeWidth<decltype( SystemResetIsRequired )>() +
                ShoreChargingPlugLockCountArrayWidth +
                // 7 bit fill:
                7
            };
            static_assert( ( Width % 8 ) == 0,
                           "Must fill with 0xFF to a multiple of 8 bytes, for the ease of consumers sizing buffers,\
                       and so we can manage future extensions if required" );
            // Encoded (packed) size in bytes. Note that Width already includes rounding up to the next byte boundary.
            static constexpr uint32_t MaximumEncodedSize = ( Width / 8 );

            // For an empty set of Propulsion-Lines, the Minimum Width is just a Count of 0, followed by a fill to the end:
            static constexpr uint32_t MinimumWidth =
                HamJet::Types::NativeWidth<decltype( RequiresPowerplant )>() +
                PropulsionLineCountWidth +
                HamJet::Types::NativeWidth<decltype( SystemResetIsRequired )>() +
                HamJet::Types::Width<std::remove_all_extents_t<decltype( ShoreChargingPlugLockCount )>>() *
                    NUM_ELEMS( ShoreChargingPlugLockCount ) +
                // 3 bit fill:
                3;
            static_assert( ( MinimumWidth % 8 ) == 0,
                           "Must fill with 0xFF to a multiple of 8 bytes, for the ease of consumers sizing buffers,\
                       and so we can manage future extensions if required" );
            static constexpr uint32_t MinimumEncodedSize = ( MinimumWidth / 8 );

            // Always Valid and InRange:
            constexpr bool IsValid() const { return true; }
            constexpr bool IsInRange() const { return true; }

            void PackInto( HamJet::Data::Utilities::Packer& packer ) const
            {
                HamJet::Types::PackUsingNativeWidth( RequiresPowerplant, packer );
                // Required Power:
                {
                    HamJet::Types::PackInto<uint8_t, PropulsionLineCountWidth>( RequiredPower.Count(), packer );
                    for ( const auto& item : RequiredPower )
                    {
                        HamJet::Types::PackInto( item.Item1, packer );
                        HamJet::Types::PackInto( item.Item2, packer );
                    }
                }
                HamJet::Types::PackUsingNativeWidth( SystemResetIsRequired, packer );
                for ( const auto& lockCount : ShoreChargingPlugLockCount )
                {
                    HamJet::Types::PackInto( lockCount, packer );
                }
                packer.SkipToBoundary();
            }
        };

        // Private-only struct to hold the Mux state, i.e., the Mux itself plus the UDP Client.
        struct MuxClientState
        {
            MuxClientState( NegotiatedMultiplexer::Priority priority, HamJet::Comms::Internet::UDPClient& client ) :
                Mux( priority ), Client( client ) { }

            NegotiatedMultiplexer Mux;
            HamJet::Comms::Internet::UDPClient& Client;
        };

        static ElectricalSystemStatus LocalElectricalSystemStatus();

        static void InitialiseMuxIfRequired();

        static void HandlePeerData( const HamJet::Comms::Internet::UDPSocket& socket, const uint8_t* pdata, uint32_t count );

        static constexpr bool _Trace = false;

        static inline bool _muxIsFitted = false;
        static inline std::optional<MuxClientState> _mux;

        // The server takes a pointer to IFunction, so we need the Function object to outlive the server:
        static inline HamJet::RTE::Patterns::Function _dataReceived = &HandlePeerData;
        // This is designed to work with raw lwIP UDP API, which forces Tick to be on the Main thread.
        // The _dataReceived callback may or may not be on the same thread (it depends on the Platform).
        // However, forcing all usage to be on the Main Task is too burdensome.
        // Therefore, use a Mutex so that functions (except Tick) can be called on any thread.
        static inline HamJet::RTE::Threading::Mutex _mutex;
        static inline struct EthernetMuxManagerDiagnostics _diagnostics;
        // This could be achived more simply by instead using an ExpiryTimer, when no Peer requires the Powerplant/is requesting control
        // for a certain timeout, return false. However this approach means that there is no extra delay introduced based on whether the
        // requiree has the mux or not, meaning the BatteryAutoDisconnectTime etc will always be correctly honoured.
        // It also scales more easily to different requirements, and we need some kind of map anyway for diagnostics.
        static constexpr uint32_t PeerStatusExpiryTime = 1000;
        static constexpr uint32_t TicksUntilExpiry = PeerStatusExpiryTime / NegotiatedMultiplexer::ExpectedTickRate;
        using PeerSatusCache = HamJet::RTE::Utilities::ExpiringCache<ElectricalSystemStatus, TicksUntilExpiry>;
        // The Negotiated Multiplexer is totally agnostic to the total number of Peers, but we need a bound for the storage of Peer Status.
        // Note this never includes us, if we are set up for a Broadcast we will see our own reflection (but not always), but will be filtered out
        // rather than being added to this Map.
        static constexpr uint32_t SupportedEthernetPeerCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumESIUs - 1;
        using PeerStatusMap = HamJet::RTE::Collections::UnorderedFlatMap<HamJet::Types::HJTypes::GUID32, PeerSatusCache, SupportedEthernetPeerCount>;
        // PENDING: Some of the operations on _peerStatus are getting complex enough that they could benefit from unit testing.
        // This could be achieved by making PeerStatusMap its own class, with unit testable member functions that the MuxManager can call.
        static PeerStatusMap _peerStatus;
    };
}
