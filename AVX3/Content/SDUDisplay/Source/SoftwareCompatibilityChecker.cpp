/// Detects whether the Package Versions of Software in the System are all compatible, and whether anything
/// can be done to remedy a mismatch.
///

#include "SoftwareCompatibilityChecker.h"
#include "RemoteElectionMonitor.h"
#include "Utilities.h"

#include "HJDataUtilities/Unpacker.h"
#include "HJDataUtilities/Packer.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJNetworkComms/NetworkStack.h"
#include "AVX3SystemModel/Caster.h"
#include "HJIdentity/NodeIdentity.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "Generated/NetworkMap.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Characteristics;
using namespace HamJet::RTE::Diagnostics;

SoftwareCompatibilityChecker::NodeTable SoftwareCompatibilityChecker::_nodeTable;

SoftwareCompatibilityChecker::State SoftwareCompatibilityChecker::_state( State::Inactive );
WrapCounter<uint8_t> SoftwareCompatibilityChecker::_sequenceNumber( _MaxSequenceNumber, 0 );
uint32_t SoftwareCompatibilityChecker::_nodeTableTargetIndex( 0 );
uint32_t SoftwareCompatibilityChecker::_commandSendCount( 0 );
uint32_t SoftwareCompatibilityChecker::_nodeTableReadoutIndex( 0 );
char SoftwareCompatibilityChecker::_descriptionBuffer[_MaximumDescriptionSize];
bool SoftwareCompatibilityChecker::_fullSystemSoftwareUpgrade(false);
uint32_t SoftwareCompatibilityChecker::_softwareUpdateFailureNodeCount( 0 );

void SoftwareCompatibilityChecker::Start( bool fullSystemSoftwareUpgrade /*=false*/ )
{
    _nodeTable.Clear();
    _state = State::Discovering;
    _sequenceNumber.Reset();
    _nodeTableTargetIndex = 0;
    _commandSendCount = 0;
    _softwareUpdateFailureNodeCount = 0;
    _fullSystemSoftwareUpgrade = fullSystemSoftwareUpgrade;
}

void SoftwareCompatibilityChecker::Tick()
{
    // Spend a few seconds sending CommandBootPing to fill up the Node Table
    // with Discovered Node GUIDs.
    // Then look at each in turn and attempt to find out their Package Version.
    // Once all have been found, look at the result and stay in that state until restarted.
    switch ( _state )
    {
    case State::Discovering:
        if ( _commandSendCount++ >= _DiscoveryPingCount )
        {
            if ( _fullSystemSoftwareUpgrade )
            {
                _state = State::ManualUpdateReady;
                if ( _Trace )
                {
                    Trace::WriteLine(" System update full list %u nodes: ", _nodeTable.Count() );
                    for ( uint32_t i = 0; i < _nodeTable.Count(); i++ )
                    {
                        Trace::WriteLine( "UnitGUID: %u, Node Number: %u, Network: %u",
                                          _nodeTable.Item(i)->UnitGUID().BaseValue(),
                                          HJTypes::Convert::ToNodeNumber(_nodeTable.Item( i )->NodeGUID).BaseValue(),
                                          _nodeTable.Item( i )->FirstSeenNetwork );
                    }
                }
            }
            else
            {
                // Need to check package version to tell who needs software update.
                _state = State::CheckingPackageVersion;
                _commandSendCount = 0;
            }
        }
        else
        {
            SendNextDiscoveryPing();
        }
        break;
    case State::CheckingPackageVersion:
        if ( _commandSendCount++ >= _CheckRetryCount )
        {
            // Note: _commandSendCount is reset on each call to MoveToCheckingNextNode.
            // When this is triggered it means a Node we Discovered isn't responding.
            MoveToCheckingNextNode();
        }
        else
        {
            SendPackageVersionCheck();
        }
        break;
    case State::AutomaticUpdateNotAllowed:
    case State::AutomaticUpdateRequired:
    case State::UpdateNotRequired:
    default:
        // We're done. Nothing more to do.
        break;
    }
}

void SoftwareCompatibilityChecker::HandleBootMessage( const HJProtocol::BootMessage& message,
                                                      NetworkPortReference sourceNetwork,
                                                      ISO11783Protocol::Address sourceAddress )
{
    if ( ( _state == State::Discovering ) &&
         ( message.MessageID == BootMessageID::ResponseBootPong ) )
    {
        Unpacker unpacker( message.Data.Data(), message.Data.Count() );
        // PENDING: Check Protocol version?
        unpacker.Skip( 8 );
        GUID32 nodeGUID = unpacker.GetUInt32();
        if ( Find( nodeGUID ) == nullptr )
        {
            DiscoveredNode newBootNode( nodeGUID, sourceNetwork );
            // Insert in order sorted by Unit GUID (lowest first, except the first one always be the local unit if there is one).
            // Also the nodes in local unit are sorted by node number (lowest first).
            // This makes retrieving the details by Unit a bit easier later.
            _nodeTable.Insert( []( const DiscoveredNode& nodeInTable, const DiscoveredNode& insertingNode ) -> int32_t
            {
                GUID28 unitGUIDInTable = nodeInTable.UnitGUID();
                GUID28 insertingUnitGUID = insertingNode.UnitGUID();
                if ( insertingUnitGUID == Identity::NodeIdentity::UnitGUID() )
                {
                    // Inserting the local unit node!
                    if ( unitGUIDInTable != insertingUnitGUID )
                    {
                        // Different unit, put in front!
                        return 1;
                    }
                    else
                    {
                        // Same unit, check node number!
                        // This aims to put the local node at the first few places with lowest first!
                        return HJTypes::Convert::ToNodeNumber( insertingNode.NodeGUID ) <
                               HJTypes::Convert::ToNodeNumber( nodeInTable.NodeGUID ) ? 1 : -1;
                    }
                }
                else
                {
                    if ( unitGUIDInTable == Identity::NodeIdentity::UnitGUID() )
                    {
                        // Put behind the local SDU nodes
                        return -1;
                    }
                    else if ( insertingUnitGUID == unitGUIDInTable )
                    {
                        return 0;
                    }
                    else
                    {
                        return insertingUnitGUID < unitGUIDInTable ? 1 : -1;
                    }
                }

            }, newBootNode );
        }
    }
    else if ( ( _state == State::CheckingPackageVersion ) &&
              ( message.MessageID == BootMessageID::ResponsePackageVersion ) )
    {
        // Got a response (assuming from our target)
        // We don't expect to end up here with an empty NodeTable, but fail gracefully anyway.
        if ( _nodeTableTargetIndex < _nodeTable.Count() )
        {
            DiscoveredNode& targetNode = *( _nodeTable.Item( _nodeTableTargetIndex ) );
            if ( targetNode.LastCommandSequenceNumber == message.Sequence )
            {
                // Not all Bootloaders support Package Patches (namely those that don't populate the 5th byte)
                bool hasPatchSupport = ( message.Data.Count() >= 6 );
                Unpacker unpacker( message.Data.Data(), message.Data.Count() );
                targetNode.Package.Set = unpacker.GetUInt16();
                targetNode.Package.Build = unpacker.Get( 20 );
                // Skip the Stage, it doesn't impact compatibility!
                unpacker.Skip( 4 );
                if ( hasPatchSupport )
                {
                    targetNode.Package.Patch = unpacker.GetUInt8();
                }
                else
                {
                    targetNode.Package.Patch = Identity::PackageVersion::PatchNotFitted;
                }

                targetNode.Package.IsRetrieved = true;

                // Got a response, try go to the next Node
                MoveToCheckingNextNode();
            }
        }
    }
    else
    {
        // Either not a message we're interested in, or not what we were expecting
    }
}

SoftwareCompatibilityChecker::DiscoveredNode* SoftwareCompatibilityChecker::GetFirstIncompatibleNode()
{
    // These criteria should be identical but no harm in double checking for consistency:
    if ( ( ( _state != State::AutomaticUpdateRequired ) && ( _state != State::ManualUpdateReady ) ) &&
         ( _nodeTable.Count() > 0 ) )
    {
        return nullptr;
    }

    _nodeTableReadoutIndex = 0;
    return _nodeTable.Item( _nodeTableReadoutIndex );
}

SoftwareCompatibilityChecker::DiscoveredNode* SoftwareCompatibilityChecker::GetNextSoftwareUpdateNode( bool onNetwork0 )
{
    // These criteria should be identical but no harm in double checking for consistency:
    if ( ( ( _state != State::AutomaticUpdateRequired ) && ( _state != State::ManualUpdateReady ) ) &&
         ( _nodeTable.Count() > 0 ) )
    {
        return nullptr;
    }

    NetworkPortReference networkReference = NetworkStack::NetworkReference( onNetwork0
                                                                            ? NetworkPortID::SystemNetwork0
                                                                            : NetworkPortID::SystemNetwork1 );
    return _nodeTable.Find( MatchingNetwork, networkReference );
}

void SoftwareCompatibilityChecker::RemoveNextSoftwareUpdateNode( bool onNetwork0 )
{
    DiscoveredNode* pnode = GetNextSoftwareUpdateNode( onNetwork0 );
    if ( pnode != nullptr )
    {
        _nodeTable.Remove( *pnode );
    }
}

uint32_t SoftwareCompatibilityChecker::IncompatibleNodeCount()
{
    return _nodeTable.Count();
}

uint32_t SoftwareCompatibilityChecker::IncompatibleNodeCount( bool onNetwork0 )
{
    uint32_t nodeCount = 0;
    NetworkPortReference networkReference = NetworkStack::NetworkReference( onNetwork0
                                                                            ? NetworkPortID::SystemNetwork0
                                                                            : NetworkPortID::SystemNetwork1 );
    for ( uint32_t i = 0; i < _nodeTable.Count(); i++ )
    {
        if ( networkReference == _nodeTable.Item( i )->FirstSeenNetwork )
        {
            nodeCount++;
        }
    }
    return nodeCount;
}

uint32_t SoftwareCompatibilityChecker::IncompatibleUnitCount()
{
    uint32_t unitCount = 0;
    GUID28 unitGUID = GUID28::None;
    // Other code in this class guarantees: That the NodeTable is sorted by Unit GUID (so Nodes of the same unit are
    // clumped together), and that only incompatible Nodes are present.
    for ( uint32_t i = 0; i < _nodeTable.Count(); i++ )
    {
        if ( unitGUID != _nodeTable.Item( i )->UnitGUID() )
        {
            unitGUID = _nodeTable.Item( i )->UnitGUID();
            unitCount++;
        }
    }
    return unitCount;
}

SoftwareCompatibilityChecker::DiscoveredNode* SoftwareCompatibilityChecker::GetFirstIncompatibleNodeOfNextUnit()
{
    // These criteria should be identical but no harm in double checking for consistency:
    if ( ( ( _state != State::AutomaticUpdateRequired ) && ( _state != State::ManualUpdateReady ) ) &&
         ( _nodeTable.Count() > 0 ) )
    {
        return nullptr;
    }

    // Other code in this class guarantees: That the NodeTable is sorted by Unit GUID (so Nodes of the same unit are
    // clumped together), and that only incompatible Nodes are present.
    // So all we need to do is skip past all the other Nodes in the same unit as the previous Node:
    DiscoveredNode* pnode = _nodeTable.Item( _nodeTableReadoutIndex );
    GUID28 previousUnitGUID = pnode->UnitGUID();
    do
    {
        if ( ( _nodeTableReadoutIndex + 1 ) >= _nodeTable.Count() )
        {
            // Hit the end of the table. We're done.
            pnode = nullptr;
        }
        else
        {
            pnode = _nodeTable.Item( ++_nodeTableReadoutIndex );
        }
    } while ( ( pnode != nullptr ) &&
              ( pnode->UnitGUID() == previousUnitGUID ) );

    return pnode;
}

const char* SoftwareCompatibilityChecker::GetUnitDescription( const DiscoveredNode& node )
{
    // PENDING: Add in the Unit Type if required
    StringHelper::Format( _descriptionBuffer, _MaximumDescriptionSize, "[%s]",
                          Utilities::ToFriendlySerialNumberString( node.UnitGUID(), 6 ) );
    return _descriptionBuffer;
}

const char* SoftwareCompatibilityChecker::GetPackageUpgradeDescription( const DiscoveredNode& node )
{
    PackageVersion updateVersion = GetSoftwareUpdatePackageVersion();
    if ( node.Package.IsRetrieved )
    {
        // Note: No handling of PatchNotFitted for the Update Version, as this feature is
        // only in Packages introduced after patching was enabled.
        if ( node.Package.IsFitted() )
        {
            if ( node.Package.PatchIsFitted() )
            {
                StringHelper::Format( _descriptionBuffer, _MaximumDescriptionSize, "%u.%u->%u.%u",
                                      node.Package.Set, node.Package.Patch,
                                      updateVersion.Set, updateVersion.Patch );
            }
            else
            {
                StringHelper::Format( _descriptionBuffer, _MaximumDescriptionSize, "%u->%u.%u",
                                      node.Package.Set,
                                      updateVersion.Set, updateVersion.Patch );
            }
        }
        else
        {
            StringHelper::Format( _descriptionBuffer, _MaximumDescriptionSize, "None->%u.%u",
                                  updateVersion.Set, updateVersion.Patch );
        }
    }
    else
    {
        StringHelper::Format( _descriptionBuffer, _MaximumDescriptionSize, "Unknown->%u.%u",
                              updateVersion.Set, updateVersion.Patch );
    }

    return _descriptionBuffer;
}

void SoftwareCompatibilityChecker::RecordSoftwareUpdateFailed()
{
    _softwareUpdateFailureNodeCount++;
}

bool SoftwareCompatibilityChecker::MatchingNetwork( const DiscoveredNode & node, const NetworkPortReference & matchingNetwork )
{
    return ( node.FirstSeenNetwork == matchingNetwork );
}

void SoftwareCompatibilityChecker::SendNextDiscoveryPing()
{
    // Empty Blob...
    Blob blob;
    HJProtocol::BootMessage command( BootMessageID::CommandPingBoot, _sequenceNumber.Value(), &blob );
    NetworkService::Send( &command );
    _sequenceNumber.Increment();
}

void SoftwareCompatibilityChecker::MoveToCheckingNextNode()
{
    _commandSendCount = 0;
    if ( ++_nodeTableTargetIndex >= _nodeTable.Count() )
    {
        // All done populating the Node Table
        DetermineResult();
    }
}

void SoftwareCompatibilityChecker::SendPackageVersionCheck()
{
    if ( _nodeTableTargetIndex < _nodeTable.Count() )
    {
        DiscoveredNode& targetNode = *( _nodeTable.Item( _nodeTableTargetIndex ) );
        uint8_t data[HJProtocol::BootMessage::DataCapacity];
        HamJet::Data::Utilities::Packer packer( data, HJProtocol::BootMessage::DataCapacity );
        packer.AddUInt32( targetNode.NodeGUID );

        targetNode.LastCommandSequenceNumber = _sequenceNumber.Value();

        Blob blob;
        blob.Set( data, HJProtocol::BootMessage::DataCapacity );
        HJProtocol::BootMessage command( BootMessageID::CommandGetPackageVersion, _sequenceNumber.Value(), &blob );
        NetworkService::Send( &command );
        _sequenceNumber.Increment();
    }
}

void SoftwareCompatibilityChecker::DetermineResult()
{
    PackageVersion leaderPackage = GetLeaderPackageVersion();
    PackageVersion softwareUpdatePackage = GetSoftwareUpdatePackageVersion();

    // If we can't retrieve the package version from our leader,
    // just trust ourselves. The release note restrictions we put
    // in place 'should' make sure we always have the correct version.
    const PackageVersion& trustedPackage = leaderPackage.IsRetrieved ? leaderPackage : softwareUpdatePackage;

    // Remove all compatible Nodes from the table, we no longer need to worry about them:
    if ( trustedPackage.IsRetrieved )
    {
        // List shuffles down all items after the one that is removed
        // Take this into account to safely iterate while removing
        uint32_t nodeCount = _nodeTable.Count();
        uint32_t removedCount = 0;
        for ( uint32_t i = 0; i < nodeCount; i++ )
        {
            DiscoveredNode* pnode = _nodeTable.Item( i - removedCount );
            if ( pnode->Package == trustedPackage )
            {
                _nodeTable.RemoveAt( i - removedCount );
                removedCount++;
            }
        }
    }

    bool allNodesAreCompatibleWithLeader = ( _nodeTable.Count() == 0 );
    if ( allNodesAreCompatibleWithLeader )
    {
        // Very easy, nothing more to do.
        _state = State::UpdateNotRequired;
    }
    else
    {
        // See what we can do about the mismatch
        // Check package version match ONLY if we have retrieved the packager version from leader
        if ( ( leaderPackage.IsRetrieved && ( softwareUpdatePackage == leaderPackage ) ) ||
             ( !leaderPackage.IsRetrieved && trustedPackage.IsRetrieved ) )
        {
            _state = State::AutomaticUpdateRequired;
            if ( _Trace )
            {
                Trace::WriteLine( "Automatic software update full list %u nodes: ", _nodeTable.Count() );
                for ( uint32_t i = 0; i < _nodeTable.Count(); i++ )
                {
                    Trace::WriteLine( "UnitGUID: %u, Node Number: %u, Network: %u",
                                       _nodeTable.Item( i )->UnitGUID().BaseValue(),
                                       HJTypes::Convert::ToNodeNumber( _nodeTable.Item( i )->NodeGUID ).BaseValue(),
                                       _nodeTable.Item( i )->FirstSeenNetwork );
                }
            }
        }
        else
        {
            // Unmatched package version between ourselves and the leader.
            // We shouldn't get here if procedure has been followed as per Release Note.
            //
            // We can also reach here if we can't find a trusted package version.
            // Nothing we can do about this...
            _state = State::AutomaticUpdateNotAllowed;

        }
    }
}

SoftwareCompatibilityChecker::DiscoveredNode* SoftwareCompatibilityChecker::Find( HamJet::Types::HJTypes::GUID32 nodeGUID )
{
    for ( uint32_t i = 0; i < _nodeTable.Count(); i++ )
    {
        DiscoveredNode* pnode = _nodeTable.Item( i );
        if ( pnode->NodeGUID == nodeGUID )
        {
            return pnode;
        }
    }
    return nullptr;
}

SoftwareCompatibilityChecker::PackageVersion SoftwareCompatibilityChecker::GetLeaderPackageVersion()
{
    PackageVersion leaderPackage{ 0, 0, 0, false };
    // Use the Remote Election Monitor so even if we're the replacement we can still pick the best Leader
    const Node* pnode = RemoteElectionMonitor::TrustworthyRightfulLeaderNode();
    if ( pnode != nullptr )
    {
        GUID32 leaderNodeGUID = HamJet::Types::HJTypes::Convert::ToNodeGUID( pnode->BaseUnit().UnitGUID(), pnode->NodeNumber() );
        DiscoveredNode* pleaderNode = Find( leaderNodeGUID );
        if ( pleaderNode != nullptr )
        {
            leaderPackage = pleaderNode->Package;
        }
    }

    return leaderPackage;
}

SoftwareCompatibilityChecker::PackageVersion SoftwareCompatibilityChecker::GetSoftwareUpdatePackageVersion()
{
    // Assume that there is always a Software Update available (of the same Package Version) if we're running Packaged Software.
    // Always trust what we get from NodeIdentity, we want this to behave identically to the CommonCommandHandler.
    PackageVersion softwareUpdatePackage{ 0, 0, 0, false };
    Identity::PackageVersion packageVersion = Identity::NodeIdentity::PackageVersion();
    // We "only" get 20 bits of Build number from the other Nodes, but we can get larger than that from
    // our own identity in theory. So replicate that limit in the same way here...
    softwareUpdatePackage.Build = packageVersion.Build & 0xFFFFF;
    softwareUpdatePackage.Set = packageVersion.Set;
    softwareUpdatePackage.Patch = packageVersion.Patch;
    softwareUpdatePackage.IsRetrieved = true;

    return softwareUpdatePackage;
}
