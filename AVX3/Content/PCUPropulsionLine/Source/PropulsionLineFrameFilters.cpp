/// Functions used for filtering frames on the Propulsion Line's Bus Bridge
///

#include "PropulsionLineFrameFilters.h"
#include "Generated/HWMap.h"
#include "PCUPropulsionLine.h"

#include "HJIdentity/NodeIdentity.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Identity;


// We need to pass AddressClaimed and at least one broadcast PGN to the LocalControl Node so that Address contention between LocalControl Nodes can
// be resolved. It is the reception of a PG from a Node with the same Address as the local Address that kicks off the Address Claim resolution.
// The Heartbeat PG can not be passed to the LocalControl node as it is only expecting Heartbeats from its PCUPropulsion-Line Node and the Nodes on
// its Propulsion-Line bus. These tell it which nodes it can retrieve Diagnostics from.
// Instead the SystemCredentials PG has been chosen.
// NOTE: THIS ARRAY *MUST* BE ARRANGED IN ASCENDING ORDER!!!
static constexpr uint32_t _LocalBusWhiteList[] = { (uint32_t)ISO11783Protocol::PGNumber::PGNAddressClaimed,
                                                   (uint32_t)AVX3Protocol::PGNumber::PGNSystemCredentials,
                                                   (uint32_t)HJProtocol::PGNumber::PGNBootMessage
                                                 };

// We need to pass AddressClaimed and at least one broadcast PGN to the JCUControl Node so that address contention between JCUControl Nodes can
// be resolved. It is the reception of a PG from a Node with the same Address as the local Address that kicks off the Address Claim resolution.
// We have chosen SystemCredentials for consistency with the Local Bus above.
// NOTE: THIS ARRAY *MUST* BE ARRANGED IN ASCENDING ORDER!!!
static constexpr uint32_t _JetBusWhiteList[] = { (uint32_t)ISO11783Protocol::PGNumber::PGNAddressClaimed,
                                                 (uint32_t)AVX3Protocol::PGNumber::PGNVesselParameterStatus,
                                                 (uint32_t)AVX3Protocol::PGNumber::PGNSystemCredentials,
                                                 (uint32_t)AVX3Protocol::PGNumber::PGNParametersBackupStatus,
                                                 (uint32_t)HJProtocol::PGNumber::PGNBootMessage
                                               };

// List of high-priority (priority <= 4) messages allowed to be bridged from the Jet Bus to the Ring Bus
// The JetFeedback and ElectricMachineFeedback messages are the ONLY high-priority (Fast-Rate) message that should go out from the Propulsion-Line Bus...
// We also allow high-priority messages that are being sent to a specific address though. This is mainly to cover command messages.
// NOTE: THIS ARRAY *MUST* BE ARRANGED IN ASCENDING ORDER!!!
static constexpr uint32_t _SystemRingWhiteList[] = { (uint32_t)AVX3Protocol::PGNumber::PGNElectricMachineFeedback,
                                                     (uint32_t)AVX3Protocol::PGNumber::PGNLinearJetFeedback,
                                                   };

// If not for the LCU or the Propulsion-Line Bus or the System Ring FROM the Propulsion-Line Bus...
// - Block Jet-Bus-only messages from our peer. We don't want them to be on the System Ring Bus.
// - Block boot messages from our peer. Otherwise we will see both PropulsionLine nodes on one network when doing system discovery.
// NOTE: THIS ARRAY *MUST* BE ARRANGED IN ASCENDING ORDER!!!
static constexpr uint32_t _PeerMicroLinkBlackList[] = { (uint32_t)AVX3Protocol::PGNumber::PGNPropulsionLineExtendedOutput,
                                                        (uint32_t)AVX3Protocol::PGNumber::PGNDirectPropulsionControlFeedback,
                                                        (uint32_t)AVX3Protocol::PGNumber::PGNPropulsionControlSync,
                                                        (uint32_t)HJProtocol::PGNumber::PGNBootMessage,
                                                      };

inline bool SortedListContains( uint32_t pgn, HamJet::RTE::Collections::Span<const uint32_t*> list )
{
    for ( uint32_t item : list )
    {
        if ( pgn == item )
        {
            return true;
        }
        if ( pgn < item )
        {
            break;
        }
    }
    return false;
}

static bool BridgeThisFrameToNonSystemBus( HWMap::CANPort sourcePortID, ISO11783Protocol::Address destination, bool allOtherPrivateBusesAreBridged )
{
    bool result = false;
    // If target is a Private bus and source is the Peer PCUPropulsion-Line micro...
    if ( ( (NodeIdentity::NodeNumber() == 0) && (sourcePortID == HWMap::CANPort::PeerMicroLinkTunnelA) ) ||
         ( (NodeIdentity::NodeNumber() == 1) && (sourcePortID == HWMap::CANPort::PeerMicroLinkTunnelB) ) )
    {
        // ...Pass on EVERYTHING - only our Peer sends on this Port
        result = true;
    }
    // If target is a Private bus and source is System or Local...
    else if ( ( sourcePortID == HWMap::CANPort::SystemRing ) || ( sourcePortID == HWMap::CANPort::LocalMicroLink ) )
    {
        // ...Block all broadcast messages
        result = ( destination != ISO11783Protocol::Address::AddressGlobal );
    }
    // All other sources (either Backup or Propulsion-Line Bus)...
    else
    {
        result = allOtherPrivateBusesAreBridged;
    }
    return result;
}


bool PropulsionLineFrameFilters::System0BusBridgeFrameIsBridged( const ISO11783Protocol::CANFrame& frame,
                                                                 HWMap::CANPort sourcePortID,
                                                                 HWMap::CANPort targetPortID )
{
    const uint32_t pgn = frame.PGN();

    if ( targetPortID == HWMap::CANPort::LocalMicroLink )
    {
        // Target is the Local Bus - while Unbound we block all Heartbeats, but pass on ALL other PGs
        if ( !PCUPropulsionLine::NodeRecordExists() )
        {
            return ( pgn != (uint32_t)AVX3Protocol::PGNHeartbeat );
        }
        // While Bound - block anything not necessary for Local Control...
        // PGN White-list - If PGN is in the white-list, pass it on
        // For the Local Bus we pass on everything from our Peer; anything non-broadcast from the System Bus;
        //  AND all PGs from the Backup and Propulsion-Line Buses
        return SortedListContains( pgn, _LocalBusWhiteList ) || BridgeThisFrameToNonSystemBus( sourcePortID, frame.Destination(), true );
    }
    else if ( targetPortID == HWMap::CANPort::PropulsionLine )
    {
        // Target is the Propulsion-Line Bus - block anything not necessary for Propulsion-Line control...
        // PGN White-list - If PGN is in the white-list, pass it on
        // For the Propulsion-Line Bus we pass on everything from our Peer; anything non-broadcast from the System and the Local Buses;
        //  BUT we BLOCK all PGs from the Backup bus
        return SortedListContains( pgn, _JetBusWhiteList ) || BridgeThisFrameToNonSystemBus( sourcePortID, frame.Destination(), false );
    }
    else if ( (targetPortID == HWMap::CANPort::SystemRing) && (sourcePortID == HWMap::CANPort::PropulsionLine) )
    {
        // Target is the Ring Bus. We allow:
        //    * All low priority messages (priority > 4)
        //    * White-listed high-priority messages
        //    * High-priority messages that are being sent to a specific address though. This is mainly to cover command messages.
        if ( frame.Priority() <= 4 )
        {
            return ( ( frame.Destination() != ISO11783Protocol::Address::AddressGlobal ) ||
                     SortedListContains( pgn, _SystemRingWhiteList ) );
        }
        else
        {
            // Pass on all other messages, except PGNLocalUnitIdentity (under PropulsionLine Bus short conditions, we
            // have observed one node sending the PGNLocalUnitIdentity and it being routed to the Ring bus (and other
            // PropulsionLine buses) by the other node. This really screws with the ability of PropulsionLineMembership
            // to determine the propulsion line leader and creates all sorts of undesirable behaviour!
            // see http://hamctl-reviewboard/reviews/r/5176/)
            return ( pgn != AVX3Protocol::PGNumber::PGNLocalUnitIdentity );
        }
    }
    else
    {
        // Not for the LCU or the Propulsion-Line Bus or the System Ring FROM the Propulsion-Line Bus...
        // Check messages from our peer, block if blacklisted...
        if ( ( (NodeIdentity::NodeNumber() == 0) && (sourcePortID == HWMap::CANPort::PeerMicroLinkTunnelA) ) ||
             ( (NodeIdentity::NodeNumber() == 1) && (sourcePortID == HWMap::CANPort::PeerMicroLinkTunnelB) ) )
        {
            if ( SortedListContains( pgn, _PeerMicroLinkBlackList ) )
            {
                return false;
            }
        }
        // Pass on all other messages.
        return true;
    }
}

// List of messages to not send to the Ring Bus
// NOTE: THIS ARRAY *MUST* BE ARRANGED IN ASCENDING ORDER!!!
static constexpr uint32_t _SystemRingSendBlackList[] = { (uint32_t)AVX3Protocol::PGNumber::PGNLocalUnitIdentity,
                                                         (uint32_t)AVX3Protocol::PGNumber::PGNPropulsionLineExtendedOutput,
                                                         (uint32_t)AVX3Protocol::PGNumber::PGNDirectPropulsionControlFeedback,
                                                         (uint32_t)AVX3Protocol::PGNumber::PGNPropulsionControlSync
                                                       };

bool PropulsionLineFrameFilters::System0BusBridgeFrameIsSent( const ISO11783Protocol::CANFrame& frame,
                                                              HWMap::CANPort targetPortID )
{
    if ( targetPortID == HWMap::CANPort::SystemRing )
    {
        const uint32_t pgn = frame.PGN();

        // Block these messages on System Ring.
        // We want to keep them in the "private network"
        if ( SortedListContains( pgn, _SystemRingSendBlackList ) )
        {
            return false;
        }
    }
    return true;
}