/// A static class to track all faults in the System.
///

// Includes
#include "SystemFaultTracker.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Collections/StaticMap.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "HJHAL/HAL.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Memory;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Drivers;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

Heap SystemFaultTracker::_faultyNodeHeap( nullptr, 0 );
LinkedList<SystemFaultTracker::FaultyNode> SystemFaultTracker::_faultyNodeList;
LinkedList<SystemFaultTracker::FaultyNode> SystemFaultTracker::_healthyNodeList;

// Constant data
using AlphabeticalFactorMap = StaticMap<HamJet::Types::AVX3Types::UnitType, uint32_t>;
static const AlphabeticalFactorMap _AlphabeticalUnitType[] =
{
    { HamJet::Types::AVX3Types::UnitType::ACU,    0 },
    { HamJet::Types::AVX3Types::UnitType::BIU,    1 },
    { HamJet::Types::AVX3Types::UnitType::CCU,    2 },
    { HamJet::Types::AVX3Types::UnitType::DLU,    3 },
    { HamJet::Types::AVX3Types::UnitType::DPIU,   4 },
    { HamJet::Types::AVX3Types::UnitType::ESIU,   5 },
    { HamJet::Types::AVX3Types::UnitType::FFCU,   6 },
    { HamJet::Types::AVX3Types::UnitType::HJU,    7 },
    { HamJet::Types::AVX3Types::UnitType::HRIU,   8 },
    { HamJet::Types::AVX3Types::UnitType::HRJU,   9 },
    { HamJet::Types::AVX3Types::UnitType::HTU,    10 },
    { HamJet::Types::AVX3Types::UnitType::HWU,    11 },
    { HamJet::Types::AVX3Types::UnitType::JCU,    12 },
    { HamJet::Types::AVX3Types::UnitType::LCU,    13 },
    { HamJet::Types::AVX3Types::UnitType::MBU,    14 },
    { HamJet::Types::AVX3Types::UnitType::MJU,    15 },
    { HamJet::Types::AVX3Types::UnitType::NTU,    16 },
    { HamJet::Types::AVX3Types::UnitType::PCU,    17 },
    { HamJet::Types::AVX3Types::UnitType::PCXU,   18 },
    { HamJet::Types::AVX3Types::UnitType::SDU,    19 },
    { HamJet::Types::AVX3Types::UnitType::SMJU,   20 },
    { HamJet::Types::AVX3Types::UnitType::SJU,    21 },
    { HamJet::Types::AVX3Types::UnitType::STU,    22 },
    { HamJet::Types::AVX3Types::UnitType::VCU,    23 },
    { HamJet::Types::AVX3Types::UnitType::VDRIU,  24 },
    { HamJet::Types::AVX3Types::UnitType::XCIU,   25 },
    { HamJet::Types::AVX3Types::UnitType::XIU,    26 },
    { HamJet::Types::AVX3Types::UnitType::Invalid, UINT32_MAX },
    { HamJet::Types::AVX3Types::UnitType::Unknown, UINT32_MAX },
};
static const uint32_t _AlphabeticalUnitTypeCount = NUM_ELEMS( _AlphabeticalUnitType );


// Local Functions

void SystemFaultTracker::UpdateFaultCount()
{
    if ( _faultCountTrackingIsRequired )
    {
        uint32_t faultCount = 0;
        for ( const auto& iterator : NodeTracker::Nodes() )
        {
            faultCount += iterator.Item().Faults().Count();
        }
        _faultCount = faultCount;
    }
}

// Class Implementation
void SystemFaultTracker::Init( HamJet::RTE::Memory::Heap& faultyNodeHeap,
                               bool faultCountTrackingIsRequired /* =false */,
                               bool latchFaults /* =true */,
                               bool timeTrackingIsRequired /* =false */ )
{
    _faultyNodeHeap = faultyNodeHeap;
    _faultCountTrackingIsRequired = faultCountTrackingIsRequired;
    _latchFaults = latchFaults;
    _timeTrackingIsRequired = timeTrackingIsRequired;

    // Bad Init
    _TRACE_ASSERT_( _faultyNodeHeap.Capacity() > 0 );
}


void SystemFaultTracker::Reset()
{
    _faultyNodeList.Clear();
    _faultyNodeHeap.Clear();
    _healthyNodeList.Clear();

    // For ALL Nodes in the System...
    for ( const auto& iterator : NodeTracker::Nodes() )
    {
        // ... See if it has any Faults, and if so...
        const auto& node = iterator.Item();
        if ( !node.Faults().IsEmpty() )
        {
            // ... Create a new Faulty Node from the Heap
            FaultyNode* pfaultyNode = nullptr;
            if ( _timeTrackingIsRequired )
            {
                UnixTime unixTime = UnixTime::Error;
                CentiSeconds centiSeconds = CentiSeconds::Error;
                HAL::Time( unixTime, centiSeconds );
                pfaultyNode = new( _faultyNodeHeap ) TimedFaultyNode( node.BaseUnit().Type(), node.BaseUnit().UnitGUID(),
                                                                      node.NodeNumber(), node.Faults(), unixTime, centiSeconds );
            }
            else
            {
                pfaultyNode = new( _faultyNodeHeap ) FaultyNode( node.BaseUnit().Type(), node.BaseUnit().UnitGUID(),
                                                                 node.NodeNumber(), node.Faults() );
            }

            _DEBUG_ASSERT_( pfaultyNode != nullptr );
            // Add it to the List
            if ( pfaultyNode != nullptr )
            {
                AddFaultyNode( *pfaultyNode );
            }
        }
    }
}

const SystemFaultTracker::FaultyNode* SystemFaultTracker::FirstNodeFromNextFaultyUnit( const FaultyNode* pprevious /*=nullptr*/ )
{
    if ( pprevious == nullptr )
    {
        // Get the VERY FIRST Unit Node (if any)
        return _faultyNodeList.First();
    }
    // Else - Get the next Node that doesn't match the previous Node's UnitGUID
    auto* pnext = _faultyNodeList.Next( *pprevious );
    while ( (pnext != nullptr) && (pnext->UnitGUID == pprevious->UnitGUID) )
    {
        pnext = _faultyNodeList.Next( *pnext );
    }
    return pnext;
}

const SystemFaultTracker::TimedFaultyNode* SystemFaultTracker::NextTimedFaultyNode( const TimedFaultyNode* pprevious /*=nullptr*/ )
{
    FaultyNode* pnext = nullptr;
    if ( _timeTrackingIsRequired )
    {
        if ( pprevious == nullptr )
        {
            // Get the VERY FIRST Unit Node (if any)
            pnext = _faultyNodeList.First();
        }
        else
        {
            // Else - Get the next Node of this unit
            pnext = _faultyNodeList.Next( *pprevious );
            if ( pnext == nullptr )
            {
                // end of the list
                // Get the VERY FIRST Unit Node (if any)
                pnext = _faultyNodeList.First();
            }
        }
    }
    else
    {
        _DEBUG_ASSERT_INFO_( false, "System Fault Tracker is not configured to track time." );
    }

    return static_cast<const SystemFaultTracker::TimedFaultyNode*>( pnext );
}

const SystemFaultTracker::TimedFaultyNode* SystemFaultTracker::PreviousTimedFaultyNode( const TimedFaultyNode* pnode /*=nullptr*/ )
{
    FaultyNode* pprevious = nullptr;
    if ( _timeTrackingIsRequired )
    {
        if ( pnode == nullptr )
        {
            // Get the VERY FIRST Unit Node (if any)
            pprevious = _faultyNodeList.First();
        }
        else
        {
            // Else - Get the previous one of this node
            pprevious = _faultyNodeList.Previous( *pnode );
            if ( pprevious == nullptr )
            {
                // Start of the list
                // Get the last node (if any)
                pprevious = _faultyNodeList.Last();
            }
        }
    }
    else
    {
        _DEBUG_ASSERT_INFO_( false, "System Fault Tracker is not configured to track time." );
    }

    return static_cast<const SystemFaultTracker::TimedFaultyNode*>( pprevious );
}

const SystemFaultTracker::FaultyNode* SystemFaultTracker::NextFaultyNode( GUID28 unitGUID, const FaultyNode* pprevious /*=nullptr*/ )
{
    if ( pprevious == nullptr )
    {
        // Get the VERY FIRST Node (if any)
        return FindNode( _faultyNodeList, unitGUID );
    }
    // Else - Get the next Node IF it has the same UnitGUID as the previous
    auto* pnext = _faultyNodeList.Next( *pprevious );
    if ( (pnext != nullptr) && (pnext->UnitGUID == pprevious->UnitGUID) )
    {
        return pnext;
    }
    // Else - we're done - no more Nodes for this Unit
    return nullptr;
}

HamJet::RTE::Collections::Flags<AVX3Types::GenericFaultFlagID> SystemFaultTracker::NodeFaults( GUID28 unitGUID, NodeNumber nodeNumber )
{
    HamJet::RTE::Collections::Flags<AVX3Types::GenericFaultFlagID> faults;
    FaultyNode* pitem = FindNode( _faultyNodeList, unitGUID, nodeNumber );
    if ( pitem != nullptr )
    {
        faults = pitem->FaultFlags;
    }

    return faults;
}

void SystemFaultTracker::HandleNodeFaultsChanged( const Node& node )
{
    // Is this node already tracked and faulty?
    auto* pitem = FindNode( _faultyNodeList, node.BaseUnit().UnitGUID(), node.NodeNumber() );
    if ( pitem == nullptr )
    {
        // Not found from the faulty list. Is this a previously tracked node and now it becomes faulty?
        pitem = FindNode( _healthyNodeList, node.BaseUnit().UnitGUID(), node.NodeNumber() );
        if ( pitem != nullptr )
        {
            // This tracked node is no longer fault free.
            _healthyNodeList.Remove( *pitem );
            // This node will be added to the faulty list below.
        }
        else
        {
            // Not found from either lists. This node is NOT tracked.
            // Create new one.
            if ( _timeTrackingIsRequired )
            {
                pitem = new( _faultyNodeHeap ) TimedFaultyNode( node.BaseUnit().Type(), node.BaseUnit().UnitGUID(), node.NodeNumber() );
            }
            else
            {
                pitem = new( _faultyNodeHeap ) FaultyNode( node.BaseUnit().Type(), node.BaseUnit().UnitGUID(), node.NodeNumber() );
            }
        }

        // Add it to the Faulty List
        if ( pitem != nullptr )
        {
            AddFaultyNode( *pitem );
        }
    }

    // Now we have a node, update/set the faults
    _DEBUG_ASSERT_( pitem != nullptr );
    if ( pitem != nullptr )
    {
        // Update faults
        if ( _latchFaults )
        {
            pitem->FaultFlags.Add( node.Faults() );
        }
        else
        {
            pitem->FaultFlags = node.Faults();
        }

        // Set time if required
        if ( _timeTrackingIsRequired )
        {
            TimedFaultyNode* ptimedFaultyNode = static_cast< TimedFaultyNode* >( pitem );
            _DEBUG_ASSERT_( ptimedFaultyNode != nullptr );
            if ( ptimedFaultyNode != nullptr )
            {
                UnixTime unixTime = UnixTime::Error;
                CentiSeconds centiSeconds = CentiSeconds::Error;
                HAL::Time( unixTime, centiSeconds );
                ptimedFaultyNode->LastChangedUnixTime = unixTime;
                ptimedFaultyNode->LastChangedCentiSecond = centiSeconds;
            }
        }

        // Notify update!
        if ( _timeTrackingIsRequired )
        {
            TimedFaultyNodeUpdated( *( static_cast<TimedFaultyNode*>( pitem ) ) );
        }
        else
        {
            FaultyNodeUpdated( *pitem );
        }


        if ( node.Faults().IsEmpty() )
        {
            if ( !_latchFaults )
            {
                // Remove the node if it is now fault free.
                // Notify before moving the node!
                if ( _timeTrackingIsRequired )
                {
                    TimedFaultyNodeBeingRemoved( *static_cast<TimedFaultyNode*>( pitem ) );
                }
                else
                {
                    FaultyNodeBeingRemoved( *pitem );
                }

                // Node is now fault free. Remove from the Faulty List if not latching.
                // We still need to keep track of this node - we can't remove/delete it from the heap.
                // We will be re-using it when it becomes faulty again.
                _faultyNodeList.Remove( *pitem );
                _healthyNodeList.AddLast( *pitem );
            }
            // else, latch fault is ON, do nothing.
        }
    }
}

void SystemFaultTracker::UpdateUnknownFaultyTime()
{
    if ( _timeTrackingIsRequired )
    {
        // We have an valid time! Update
        UnixTime unixTime;
        CentiSeconds centiSeconds;
        if ( HAL::Time( unixTime, centiSeconds ) )
        {
            TimedFaultyNode* ptimedFaultyNode = static_cast< TimedFaultyNode* >( _faultyNodeList.First() );
            for ( uint32_t i = 0; i < _faultyNodeList.Count(); i++ )
            {
                if ( ptimedFaultyNode != nullptr )
                {
                    if ( !IsInRange( ptimedFaultyNode->LastChangedUnixTime ) ||
                        !IsInRange( ptimedFaultyNode->LastChangedCentiSecond ) )
                    {
                        ptimedFaultyNode->LastChangedUnixTime = unixTime;
                        ptimedFaultyNode->LastChangedCentiSecond = centiSeconds;
                    }

                    ptimedFaultyNode = static_cast< TimedFaultyNode* >( ptimedFaultyNode->pNext );
                }
            }
        }
    }
}


SystemFaultTracker::FaultyNode* SystemFaultTracker::FindNode( LinkedList<SystemFaultTracker::FaultyNode> nodes,
                                                              GUID28 unitGUID,
                                                              NodeNumber nodeNumber /*=NodeNumber::Invalid*/ )
{
    // NOTE:- We can't use the fancy LinkedList::Find() here as we need to compare TWO things - GUID and NodeNumber
    // You may be thinking we could do it with a lambda, BUT a lambda can only be converted to a function pointer if
    // it DOES NOT CAPTURE - and we would need it to capture unitGUID and nodeNumber...
    FaultyNode* pitem = nodes.First();
    while ( pitem != nullptr )
    {
        if ( (pitem->UnitGUID == unitGUID) &&
            ( (nodeNumber == NodeNumber::Invalid) || (pitem->NodeNumber == nodeNumber) ) )
        {
            // This is the droid you're looking for...
            break;
        }
        pitem = nodes.Next( *pitem );
    }
    return pitem;
}

void SystemFaultTracker::AddFaultyNode( SystemFaultTracker::FaultyNode& newNode )
{
    // Determine where in the List to insert this Node
    uint32_t newNodeAlphaFactor = AlphabeticalFactorMap::Find( _AlphabeticalUnitType, _AlphabeticalUnitTypeCount,
                                                                newNode.UnitType, UINT32_MAX );
    FaultyNode* pitem = _faultyNodeList.First();
    while ( pitem != nullptr )
    {
        uint32_t listItemAlphaFactor = AlphabeticalFactorMap::Find( _AlphabeticalUnitType, _AlphabeticalUnitTypeCount,
                                                                    pitem->UnitType, UINT32_MAX );

        if ( listItemAlphaFactor == newNodeAlphaFactor )
        {
            if ( pitem->UnitGUID == newNode.UnitGUID )
            {
                if ( pitem->NodeNumber > newNode.NodeNumber )
                {
                    // This is the spot - insert before pitem
                    break;
                }
                else
                {
                    // Keep looking...
                    pitem = _faultyNodeList.Next( *pitem );
                }
            }
            else if ( pitem->UnitGUID > newNode.UnitGUID )
            {
                // This is the spot - insert before pitem
                break;
            }
            else
            {
                // Keep looking...
                pitem = _faultyNodeList.Next( *pitem );
            }
        }
        else if ( listItemAlphaFactor > newNodeAlphaFactor )
        {
            // This is the spot - insert before pitem
            break;
        }
        else
        {
            // Keep looking...
            pitem = _faultyNodeList.Next( *pitem );
        }
    }
    _faultyNodeList.AddBefore( pitem, newNode );
}

const char* SystemFaultTracker::GetFaultDescription( uint8_t faultID, NodeType nodeType )
{
    const char* pfaultText = nullptr;
    switch ( nodeType )
    {
    case NodeType::ACUBusGuardian:
        pfaultText = ToString( static_cast<ACUBusGuardianFaultFlagID>(faultID), true );
        break;
    case NodeType::ACUControl:
        pfaultText = ToString( static_cast<ACUControlFaultFlagID>(faultID), true );
        break;
    case NodeType::BIUConsole:
        pfaultText = ToString( static_cast<BIUConsoleFaultFlagID>(faultID), true );
        break;
    case NodeType::CCUControl:
        pfaultText = ToString( static_cast<CCUControlFaultFlagID>(faultID), true );
        break;
    case NodeType::DLUConsole:
        pfaultText = ToString( static_cast<CIUConsoleFaultFlagID>(faultID), true );
        break;
    case NodeType::DPIUExternalInterface:
        pfaultText = ToString( static_cast<DPIUExternalInterfaceFaultFlagID>( faultID ), true );
        break;
    case NodeType::ESIUBusGuardian:
        pfaultText = ToString( static_cast<ESIUBusGuardianFaultFlagID>(faultID), true );
        break;
    case NodeType::ESIUControlInterface:
        pfaultText = ToString( static_cast<ESIUControlInterfaceFaultFlagID>(faultID), true );
        break;
    case NodeType::FFCUConsole:
        pfaultText = ToString( static_cast<FFCUConsoleFaultFlagID>( faultID ), true );
        break;
    case NodeType::HJUConsole:
        pfaultText = ToString( static_cast<CIUConsoleFaultFlagID>( faultID ), true );
        break;
    case NodeType::HRIURemoteInterface:
        pfaultText = ToString( static_cast<HRIURemoteInterfaceFaultFlagID>(faultID), true );
        break;
    case NodeType::HRJUConsole:
        pfaultText = ToString( static_cast<xJUConsoleFaultFlagID>(faultID), true );
        break;
    case NodeType::HTUConsole:
        pfaultText = ToString( static_cast<CIUConsoleFaultFlagID>( faultID ), true );
        break;
    case NodeType::HWUConsole:
        pfaultText = ToString( static_cast<CIUConsoleFaultFlagID>(faultID), true );
        break;
    case NodeType::JCUControl:
        pfaultText = ToString( static_cast<JCUControlFaultFlagID>(faultID), true );
        break;
    case NodeType::LCULocalControl:
        pfaultText = ToString( static_cast<LCULocalControlFaultFlagID>(faultID), true );
        break;
    case NodeType::MBUConsole:
        pfaultText = ToString( static_cast<MBUConsoleFaultFlagID>(faultID), true );
        break;
    case NodeType::MJUConsole:
        pfaultText = ToString( static_cast<xJUConsoleFaultFlagID>(faultID), true );
        break;
    case NodeType::NTUMonitor:
        pfaultText = ToString( static_cast<NTUMonitorFaultFlagID>(faultID), true );
        break;
    case NodeType::PCUBackupControl:
        pfaultText = ToString( static_cast<PCUBackupControlFaultFlagID>(faultID), true );
        break;
    case NodeType::PCUPropulsionLine:
        pfaultText = ToString( static_cast<PCUPropulsionLineFaultFlagID>(faultID), true );
        break;
    case NodeType::PCXUInputOutput:
        pfaultText = ToString( static_cast<PCXUInputOutputFaultFlagID>( faultID ), true );
        break;
    case NodeType::SDUAPI:
        pfaultText = ToString( static_cast<SDUAPIFaultFlagID>(faultID), true );
        break;
    case NodeType::SDUConsole:
        pfaultText = ToString( static_cast<SDUConsoleFaultFlagID>( faultID ), true );
        break;
    case NodeType::SDUDisplay:
        pfaultText = ToString( static_cast<SDUDisplayFaultFlagID>( faultID ), true );
        break;
    case NodeType::SJUConsole:
        pfaultText = ToString( static_cast<xJUConsoleFaultFlagID>( faultID ), true );
        break;
    case NodeType::SMJUConsole:
        pfaultText = ToString( static_cast<xJUConsoleFaultFlagID>(faultID), true );
        break;
    case NodeType::VCUControl:
        pfaultText = ToString( static_cast<VCUControlFaultFlagID>(faultID), true );
        break;
    case NodeType::VCUGateKeeper:
        pfaultText = ToString( static_cast<VCUGateKeeperFaultFlagID>(faultID), true );
        break;
    case NodeType::VDRIUBusGuardian:
        pfaultText = ToString( static_cast<VDRIUBusGuardianFaultFlagID>(faultID), true );
        break;
    case NodeType::VDRIUExternalInterface:
        pfaultText = ToString( static_cast<VDRIUExternalInterfaceFaultFlagID>(faultID), true );
        break;
    case NodeType::XCIUBusGuardian:
        pfaultText = ToString( static_cast<XCIUBusGuardianFaultFlagID>(faultID), true );
        break;
    case NodeType::XCIUControlInterface:
        pfaultText = ToString( static_cast<XCIUControlInterfaceFaultFlagID>( faultID ), true );
        break;
    case NodeType::XIUBusGuardian:
        pfaultText = ToString( static_cast<XIUBusGuardianFaultFlagID>(faultID), true );
        break;
    case NodeType::XIUExternalInterface:
        pfaultText = ToString( static_cast<XIUExternalInterfaceFaultFlagID>(faultID), true );
        break;
    case NodeType::Invalid:
    case NodeType::Support:
    case NodeType::Unknown:
    default:
        // Not supported
        break;
    }

    return pfaultText;
}

NodeType SystemFaultTracker::GetFaultyNodeType( bool& nodeIsRedundant, HamJet::Types::AVX3Types::UnitType unitType, NodeNumber nodeNumber )
{
    NodeType nodeType = NodeType::Unknown;
    // Default NodeIsRedundant to true and set to false if not
    nodeIsRedundant = true;
    switch ( unitType )
    {
    case HamJet::Types::AVX3Types::UnitType::ACU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::ACUBusGuardian;
        }
        else if ( nodeNumber == NodeNumber( 2 ) )
        {
            nodeType = NodeType::ACUControl;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::BIU:
        if ( nodeNumber == NodeNumber( 0 ) )
        {
            nodeType = NodeType::BIUConsole;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::CCU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::CCUControl;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::DLU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::DLUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::DPIU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::DPIUExternalInterface;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::ESIU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::ESIUBusGuardian;
        }
        else if ( nodeNumber == NodeNumber( 2 ) )
        {
            nodeType = NodeType::ESIUControlInterface;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::FFCU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::FFCUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::HJU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::HJUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::HRIU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::HRIURemoteInterface;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::HRJU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::HRJUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::HTU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::HTUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::HWU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::HWUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::JCU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::JCUControl;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::LCU:
        if ( nodeNumber == NodeNumber( 0 ) )
        {
            nodeType = NodeType::LCULocalControl;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::MBU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ))
        {
            nodeType = NodeType::MBUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::MJU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::MJUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::NTU:
        if ( nodeNumber == NodeNumber( 0 ) )
        {
            nodeType = NodeType::NTUMonitor;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::PCU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ))
        {
            nodeType = NodeType::PCUPropulsionLine;
        }
        else if ( nodeNumber == NodeNumber( 2 ) )
        {
            nodeType = NodeType::PCUBackupControl;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::PCXU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::PCXUInputOutput;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::SDU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::SDUConsole;
        }
        else if ( nodeNumber == NodeNumber( 2 ) )
        {
            nodeType = NodeType::SDUDisplay;
            nodeIsRedundant = false;
        }
        else if ( nodeNumber == NodeNumber( 3 ) )
        {
            nodeType = NodeType::SDUAPI;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;
    case HamJet::Types::AVX3Types::UnitType::SMJU:
        if ( (nodeNumber == NodeNumber( 0 )) || (nodeNumber == NodeNumber( 1 )) )
        {
            nodeType = NodeType::SMJUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;
    case HamJet::Types::AVX3Types::UnitType::SJU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::SJUConsole;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;
    case HamJet::Types::AVX3Types::UnitType::VCU:
        if ( nodeNumber == NodeNumber( 0 ) )
        {
            nodeType = NodeType::VCUControl;
            nodeIsRedundant = false;
        }
        else if ( nodeNumber == NodeNumber( 1 ) )
        {
            nodeType = NodeType::VCUGateKeeper;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::VDRIU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::VDRIUBusGuardian;
        }
        else if ( nodeNumber == NodeNumber( 2 ) )
        {
            nodeType = NodeType::VDRIUExternalInterface;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::XCIU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::XCIUBusGuardian;
        }
        else if ( nodeNumber == NodeNumber( 2 ) )
        {
            nodeType = NodeType::XCIUControlInterface;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::XIU:
        if ( ( nodeNumber == NodeNumber( 0 ) ) || ( nodeNumber == NodeNumber( 1 ) ) )
        {
            nodeType = NodeType::XIUBusGuardian;
        }
        else if ( nodeNumber == NodeNumber( 2 ) )
        {
            nodeType = NodeType::XIUExternalInterface;
            nodeIsRedundant = false;
        }
        else
        {
            // Unsupported
            _DEBUG_ASSERT_( false );
        }
        break;

    case HamJet::Types::AVX3Types::UnitType::STU:
    case HamJet::Types::AVX3Types::UnitType::Invalid:
    case HamJet::Types::AVX3Types::UnitType::Unknown:
    default:
        _DEBUG_ASSERT_( false );
        // Unsupported
        break;
    }

    return nodeType;
}
