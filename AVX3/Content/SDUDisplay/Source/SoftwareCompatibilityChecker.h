/// Detects whether the Package Versions of Software in the System are all compatible, and whether anything
/// can be done to remedy a mismatch.
///

#pragma once

#include "HJTypes/Types.h"
#include "HJTypes/Convert.h"
#include "HJProtocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "HJIdentity/Version.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "HamRTime/Collections/List.h"
#include "HJDataUtilities/String.h"
#include "HJNetworkComms/NetworkPort.h"

// Forward-declare the Unit Test classes so we can be friends :-)
// Need to forward-declare as they are not in this namespace.
class TestSoftwareUpdateProcedure;

namespace AVX3
{
    class SoftwareCompatibilityChecker
    {
    public:
        /// Start the checking with an option to perform automatic software update for unit
        /// replacement or full system software upgrade.
        ///
        static void Start( bool fullSystemSoftwareUpgrade = false );

        /// Tick it along. Has no effect if not started, or if it has completed (until Start is called again),
        /// or if it has been cancelled.
        ///
        /// Tick period must be kept aligned with _TickPeriod.
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// Handle Boot Responses to our Boot Commands.
        /// Note that the design is such that all production Nodes respond in the same way,
        /// whether they are running just the Bootloader or a full Application.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNBootMessage)
        ///
        static void HandleBootMessage( const HamJet::Protocols::HJProtocol::BootMessage& message,
                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        enum class State
        {
            Inactive,
            Discovering,
            CheckingPackageVersion,
            // PENDING: Selecting, Identifying to provide diagnostics of non-conforming NodeTypes if required for HMI
            AutomaticUpdateNotAllowed,
            AutomaticUpdateRequired,
            ManualUpdateReady,
            UpdateNotRequired
        };

        static State Result() { return _state; }

        struct PackageVersion
        {
            // Although the Bootloader and Node Apps will include the Stage in their responses,
            // it does not impact compatibility so is neither stored nor checked by this class.
            // In any case, it's very unlikely that two Packages with the same Build Number will have
            // different stages. Also note that the weird ordering is deliberate: it results in less padding.
            uint32_t Build;
            uint16_t Set;
            uint8_t Patch;
            bool IsRetrieved;

            bool operator==( const PackageVersion& other ) const
            {
                return ( ( this->Build == other.Build ) &&
                         ( this->Set == other.Set ) &&
                         ( this->Patch == other.Patch ) &&
                         ( this->IsRetrieved == other.IsRetrieved ) );
            }

            bool operator!=( const PackageVersion& other ) const
            {
                return !( *this == other );
            }

            bool PatchIsFitted() const
            {
                return ( Patch != HamJet::Characteristics::Identity::PackageVersion::PatchNotFitted );
            }

            bool IsFitted() const
            {
                return ( ( Set < 0xFFFF ) && ( Build < 0xFFFFF ) && PatchIsFitted() );
            }
        };

        struct DiscoveredNode
        {
            DiscoveredNode() :
                NodeGUID( HamJet::Types::HJTypes::GUID32::None ),
                Package( { 0, 0, 0, false } ),
                LastCommandSequenceNumber( 0 ),
                FirstSeenNetwork( HamJet::Comms::Network::NoNetwork )
            {}

            explicit DiscoveredNode( HamJet::Types::HJTypes::GUID32 nodeGUID, HamJet::Comms::Network::NetworkPortReference seenNetwork ) :
                NodeGUID( nodeGUID ),
                Package( { 0, 0, 0, false } ),
                LastCommandSequenceNumber( 0 ),
                FirstSeenNetwork( seenNetwork )
            {}

            HamJet::Types::HJTypes::GUID28 UnitGUID() const
            {
                return HamJet::Types::HJTypes::Convert::ToUnitGUID( NodeGUID );
            }

            HamJet::Types::HJTypes::GUID32 NodeGUID;
            PackageVersion Package;
            // We need to track this to avoid handling the same Node twice (and therefore mislabelling another Node).
            // If a Node is too slow to respond (before the next command goes out) we'll drop the response.
            uint8_t LastCommandSequenceNumber;
            HamJet::Comms::Network::NetworkPortReference FirstSeenNetwork;
        };

        /// Get a pointer to the first Node that has an incompatible Package Version.
        /// Returns nullptr if the state is not AutomaticUpdateRequired.
        /// Sets the conditions for further repeated calls of GetFirstIncompatibleNodeOfNextUnit.
        ///
        static DiscoveredNode* GetFirstIncompatibleNode();

        /// Get a pointer to the first network0/1 node that hasn't failed software update.
        /// Returns nullptr if the state is not AutomaticUpdateRequired.
        ///
        static DiscoveredNode* GetNextSoftwareUpdateNode( bool onNetwork0 );

        /// Removethe first network0/1 node that hasn't failed software update.
        ///
        static void RemoveNextSoftwareUpdateNode( bool onNetwork0 );

        /// Return the node count in our node table.
        ///
        static uint32_t IncompatibleNodeCount();

        /// Return the node count in our node table which are first seen on network0/1.
        ///
        static uint32_t IncompatibleNodeCount( bool onNetwork0 );

        /// Return the unit count in our node table.
        ///
        static uint32_t IncompatibleUnitCount();

        /// Get the details of the first discovered Node that has an incompatible Package Version in the next unit.
        /// Note that this will skip over any other Nodes in that unit, so if a unit has mixed Package Versions,
        /// only one will be given through this interface.
        /// Returns nullptr if the state is not AutomaticUpdateRequired.
        /// Returns nullptr when there are no more units.
        /// Will keep on returning nullptr until GetFirstIncompatibleNode is called again.
        ///
        static DiscoveredNode* GetFirstIncompatibleNodeOfNextUnit();

        /// Get a description of the Unit.
        /// All GetXDescription functions use the same buffer, so the value
        /// should be copied out immediately before the next call.
        /// Be careful not to call it multiple times in a StringHelper::Format
        /// function (or similar).
        ///
        static const char* GetUnitDescription( const DiscoveredNode& node );

        /// Get a description of the Package Version upgrade.
        /// All GetXDescription functions use the same buffer, so the value
        /// should be copied out immediately before the next call.
        /// Be careful not to call it multiple times in a StringHelper::Format
        /// function (or similar).
        ///
        static const char* GetPackageUpgradeDescription( const DiscoveredNode& node );

        /// Setter and Getter for SoftwareUpdateFailedCount
        ///
        static void RecordSoftwareUpdateFailed();
        static uint32_t SoftwareUpdateFailureCount() { return _softwareUpdateFailureNodeCount; }

    private:
        static const bool _Trace = true;

        static bool MatchingNetwork( const DiscoveredNode& node, const HamJet::Comms::Network::NetworkPortReference& matchingNetwork );

        static void SendNextDiscoveryPing();

        static void MoveToCheckingNextNode();

        static void SendPackageVersionCheck();

        static void DetermineResult();

        static DiscoveredNode* Find( HamJet::Types::HJTypes::GUID32 nodeGUID );

        static PackageVersion GetLeaderPackageVersion();

        static PackageVersion GetSoftwareUpdatePackageVersion();

        static constexpr uint32_t _NodeTableCapacity = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerSystem;
        using NodeTable = HamJet::RTE::Collections::FixedSizeList<DiscoveredNode, _NodeTableCapacity>;

        static NodeTable _nodeTable;
        static State _state;
        static HamJet::RTE::Utilities::WrapCounter<uint8_t> _sequenceNumber;
        static uint32_t _nodeTableTargetIndex;

        static constexpr uint32_t _TickPeriod = 100;
        static constexpr uint32_t _DiscoveryPeriod = 7000;
        // From AVX3Bootloaders Boot.cpp, the sequence number is masked by 7, so will go from 0 to 7.
        // Each node will generate a magic number with the same mask from its GUID and only respond
        // when they both match. So we need to send at least that many times to have any hope of
        // discovering all nodes.
        static constexpr uint8_t _MaxSequenceNumber = 255;
        static constexpr uint8_t _SequenceNumberMask = 7;
        static constexpr uint32_t _DiscoveryPingCount = _DiscoveryPeriod / _TickPeriod;
        static_assert( ( _DiscoveryPingCount >= _SequenceNumberMask ) &&
                       ( _DiscoveryPingCount % _SequenceNumberMask == 0 ),
                       "The ping count is not a good fit for the behaviour of the system" );
        static constexpr uint32_t _CheckRetryCount = 5;
        static uint32_t _commandSendCount;

        // State variable for the GetFirstIncompatibleNode/GetFirstIncompatibleNodeOfNextUnit functions.
        static uint32_t _nodeTableReadoutIndex;
        // Storage for the Description strings.
        // +1 for null terminator
        static constexpr uint32_t _MaximumDescriptionSize = 1 +
                                  HamJet::Data::Utilities::String::MaximumLength( "[123456...789]",
                                                                                  "255.253->255.254",
                                                                                  "Unknown->255.254" );
        static char _descriptionBuffer[_MaximumDescriptionSize];

        static bool _fullSystemSoftwareUpgrade;
        static uint32_t _softwareUpdateFailureNodeCount;

        friend class ::TestSoftwareUpdateProcedure;
    };
}