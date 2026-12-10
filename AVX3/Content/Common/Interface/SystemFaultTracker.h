/// A static class to track all faults in the System.
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Collections/LinkedList.h"


// Defines

// Types

namespace AVX3
{
class SystemFaultTracker
{
public:
    /// Updates the total number of faults
    ///
    /// @attribute Handler(CommandTick, 500)
    ///
    static void UpdateFaultCount();

    static constexpr auto MaximumFaultsPerNode =
        HamJet::Data::Utilities::Enum::Value( HamJet::Types::AVX3Types::GenericFaultFlagID::Count );

    struct FaultyNode : public HamJet::RTE::Collections::LinkedListNode
    {
    public:
        FaultyNode( HamJet::Types::AVX3Types::UnitType unitType,
                    HamJet::Types::HJTypes::GUID28 unitGUID,
                    HamJet::Types::HJTypes::NodeNumber nodeNumber,
                    HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID> faultFlag) :
            UnitType( unitType ),
            NodeNumber( nodeNumber ),
            UnitGUID( unitGUID ),
            FaultFlags( faultFlag )
        { }

        FaultyNode( HamJet::Types::AVX3Types::UnitType unitType,
                    HamJet::Types::HJTypes::GUID28 unitGUID,
                    HamJet::Types::HJTypes::NodeNumber nodeNumber ) :
            UnitType( unitType ),
            NodeNumber( nodeNumber ),
            UnitGUID( unitGUID )
        { }

        HamJet::Types::AVX3Types::UnitType UnitType;
        HamJet::Types::HJTypes::NodeNumber NodeNumber;
        HamJet::Types::HJTypes::GUID28 UnitGUID;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID> FaultFlags;
    };

    struct TimedFaultyNode : public FaultyNode
    {
    public:
        TimedFaultyNode( HamJet::Types::AVX3Types::UnitType unitType,
                         HamJet::Types::HJTypes::GUID28 unitGUID,
                         HamJet::Types::HJTypes::NodeNumber nodeNumber,
                         HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID> faultFlags,
                         HamJet::Types::HJTypes::UnixTime lastedChangedUnixTime,
                         HamJet::Types::HJTypes::CentiSeconds lastedChangedCentiSecond ) :
            FaultyNode( unitType, unitGUID, nodeNumber, faultFlags ),
            LastChangedUnixTime( lastedChangedUnixTime ),
            LastChangedCentiSecond( lastedChangedCentiSecond )
        { }

        TimedFaultyNode( HamJet::Types::AVX3Types::UnitType unitType,
                         HamJet::Types::HJTypes::GUID28 unitGUID,
                         HamJet::Types::HJTypes::NodeNumber nodeNumber ) :
            FaultyNode( unitType, unitGUID, nodeNumber ),
            LastChangedUnixTime( HamJet::Types::HJTypes::UnixTime::Error ),
            LastChangedCentiSecond( HamJet::Types::HJTypes::CentiSeconds::Error )
        { }

        HamJet::Types::HJTypes::UnixTime LastChangedUnixTime;
        HamJet::Types::HJTypes::CentiSeconds LastChangedCentiSecond;
    };


    /// Initialise the tracker with an appropriately sized heap.
    /// If faultCountTrackingIsRequired is false, the faults will not be counted and will always report as zero.
    /// If timeTrackingIsRequired is true, heap must be sized to contain the required number of TimedFaultyNode.
    ///
    /// WARNING! If latchFaults=false, any other classes keeping a pointer to a FaultyNode should subscribe
    /// to the (Timed)FaultyNodeBeingRemoved trigger to keep the pointer pointing to a valid node.
    ///
    static void Init( HamJet::RTE::Memory::Heap& faultyNodeHeap,
                      bool faultCountTrackingIsRequired = false,
                      bool latchFaults = true,
                      bool timeTrackingIsRequired = false );

    /// Clear the existing Snapshot of Faulty Nodes in the System, and take a new Snapshot of
    /// all Faults in the System as they currently are.
    /// The Snapshot can grow if new Faults occur. If latchFaults, it will not shrink as Faults heal.
    ///
    static void Reset();

    /// Get the first Node from the next Faulty Unit in the List of Faulty Nodes.
    ///
    /// Default is to get the FIRST Faulty Unit.
    /// These will be sorted by UnitType (alphabetically), then UnitGUID.
    ///
    /// WARNING! If latchFaults=false, any other classes keeping a pointer to a FaultyNode should subscribe
    /// to the (Timed)FaultyNodeBeingRemoved trigger to keep the pointer pointing to a valid node.
    ///
    static const FaultyNode* FirstNodeFromNextFaultyUnit( const FaultyNode* pprevious =nullptr );

    /// Get the next Timed Faulty Node in the List of Faulty Nodes.
    ///
    /// Default is to get the FIRST Timed Faulty Node
    /// This loops back to the FIRST Timed Faulty Node if previous is last of the list.
    /// If fault tracker is not configured to track time, this will always return nullptr.
    ///
    /// WARNING! If latchFaults=false, any other classes keeping a pointer to a FaultyNode should subscribe
    /// to the (Timed)FaultyNodeBeingRemoved trigger to keep the pointer pointing to a valid node.
    ///
    static const TimedFaultyNode* NextTimedFaultyNode( const TimedFaultyNode* pprevious = nullptr );

    /// Get the previous Timed Faulty Node in the List of Faulty Nodes.
    ///
    /// Default is to get the FIRST Timed Faulty Node
    /// This loops back to the Last Timed Faulty Node if the given node is last of the list.
    /// If fault tracker is not configured to track time, this will always return nullptr.
    ///
    /// WARNING! If latchFaults=false, any other classes keeping a pointer to a FaultyNode should subscribe
    /// to the (Timed)FaultyNodeBeingRemoved trigger to keep the pointer pointing to a valid node.
    ///
    static const TimedFaultyNode* PreviousTimedFaultyNode( const TimedFaultyNode* pnode = nullptr );

    /// Get the next Faulty Node from the specified Unit in the List of Faulty Nodes.
    /// Returns nullptr if the given node is last node from the specified Unit.
    ///
    /// Default is to get the FIRST Faulty Node from the specified Unit.
    /// These will be sorted by NodeNumber.
    ///
    /// WARNING! If latchFaults=false, any other classes keeping a pointer to a FaultyNode should subscribe
    /// to the (Timed)FaultyNodeBeingRemoved trigger to keep the pointer pointing to a valid node.
    ///
    static const FaultyNode* NextFaultyNode( HamJet::Types::HJTypes::GUID28 unitGUID, const FaultyNode* pprevious =nullptr );

    /// Get the current Fault Flags for a given Node in a given Unit according to the Snapshot.
    ///
    static HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID>
                                        NodeFaults( HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::HJTypes::NodeNumber nodeNumber );


    /// Gets the total number of faults on all nodes
    ///
    static uint32_t FaultCount() { return _faultCount; }


    /// Handle a change in a Node's Faults
    ///
    /// @attribute Handler(NodeFaultsChanged, Function)
    ///
    static void HandleNodeFaultsChanged( const HamJet::Models::SystemModels::AVX3::Node& node );

    /// Get the text description of a Fault seen on a node
    ///
    static const char* GetFaultDescription( uint8_t faultID, HamJet::Types::AVX3Types::NodeType nodeType );

    /// Get the Node Type and whether it is redundant from a Unit Type and Node Number.
    ///
    static HamJet::Types::AVX3Types::NodeType GetFaultyNodeType( bool& nodeIsRedundant,
                                                                 HamJet::Types::AVX3Types::UnitType unitType,
                                                                 HamJet::Types::HJTypes::NodeNumber nodeNumber );

    /// Update the time of the faults that received before time is known.
    ///
    static void UpdateUnknownFaultyTime();

private:
    inline static uint32_t _faultCount = 0;
    inline static bool _faultCountTrackingIsRequired = false;
    inline static bool _latchFaults = true;
    inline static bool _timeTrackingIsRequired = false;

    static HamJet::RTE::Memory::Heap _faultyNodeHeap;
    static HamJet::RTE::Collections::LinkedList<FaultyNode> _faultyNodeList;
    static HamJet::RTE::Collections::LinkedList<FaultyNode> _healthyNodeList;

    /// Find the Node with the given UnitGUID and NodeNumber (optional) in the given list of nodes.
    static FaultyNode* FindNode( HamJet::RTE::Collections::LinkedList<SystemFaultTracker::FaultyNode> nodes,
                                 HamJet::Types::HJTypes::GUID28 unitGUID,
                                 HamJet::Types::HJTypes::NodeNumber nodeNumber =HamJet::Types::HJTypes::NodeNumber::Invalid );

    /// Add a new Faulty Node to the list
    static void AddFaultyNode( FaultyNode& node );

    /// Notify the change of a faulty node
    ///
    /// @attribute Trigger(FaultyNodeUpdated, Function)
    ///
    static void FaultyNodeUpdated( const FaultyNode& node );

    /// Notify the upcoming removal of a fault node
    ///
    /// @attribute Trigger(FaultyNodeBeingRemoved, Function)
    ///
    static void FaultyNodeBeingRemoved( const FaultyNode& node );

    /// Notify the change of a timed faulty node
    ///
    /// @attribute Trigger(TimedFaultyNodeUpdated, Function)
    ///
    static void TimedFaultyNodeUpdated( const TimedFaultyNode& node );

    /// Notify the upcoming removal of a timed faulty node
    ///
    /// @attribute Trigger(TimedFaultyNodeBeingRemoved, Function)
    ///
    static void TimedFaultyNodeBeingRemoved( const TimedFaultyNode& node );
};
}
