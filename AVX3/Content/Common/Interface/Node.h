/// A base class for Nodes.
///

#pragma once

// Includes
#include "LeaderUnitHeap.h"
#include "SupportUnitHeap.h"
#include "SystemModelManager.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Math/Random.h"
#include "HamRTime/Diagnostics/Error.h"
#include "HJDataUtilities/IPackable.h"


namespace AVX3
{
    // Types
    class Node : private HamJet::RTE::Patterns::Highlander<Node>
    {
    public:
        /// Attempt to Load the latest Node Record from the Node Data Manager.
        /// Called during Main Task initialisation and by the System Membership when a new Node Record has been retrieved from our glorious Leader.
        ///
        /// Once this is called it will process the NodeRecord and eventually call its own internal 'HandleNewNodeRecord()' function, and then the
        /// global 'NewNodeRecordLoaded' Trigger.
        ///
        /// If the NodeRecord was found but had an incorrect version, NodeRecordExists will return false,
        /// and NodeRecordVersionFaultIsPresent will return true.
        /// If the NodeRecord was found but could not be loaded (invalid or another error while loading), NodeRecordExists will still return false,
        /// and NodeRecordContentFaultIsPresent will return true.
        /// If there was no NodeRecord found at all, NodeRecordExists will return false but neither Fault will be present.
        /// In all of these cases the Node Record will be unusable and classes should return to their defaults.
        ///
        /// Finally if the NodeRecord was found, has the correct version, and is valid, NodeRecordExists will return true and neither Fault will be present.
        /// The Node Record will be usable, and classes should ensure they get the latest values.
        ///
        static void LoadNodeRecord();

        /// Check the status of the last attempt to load a Node Record
        /// @return     true if the Node Record loaded and validated successfully
        ///             false if it did not
        ///
        /// If this returns false, all of the Section accessors will return nullptr
        /// Otherwise, all of the Section accessors are guaranteed to return a valid pointer
        ///
        /// This must be checked before accessing any Node Record data.
        ///
        static bool NodeRecordExists();

        /// Check the status of the last attempt to load a Node Record
        /// @return     true if the Node Record was loaded but had an incorrect version.
        ///             false if a Node Record with the correct version loaded, or no Node Record could be loaded at all.
        ///
        /// This should not be used to check whether the Node Record Sections should be accessed or not.
        /// NodeRecordExists serves that purpose.
        ///
        static bool NodeRecordVersionFaultIsPresent();

        /// Check the status of the last attempt to load a Node Record
        /// @return     true if certain errors occurred while loading the Node Record, or it was loaded but failed validation.
        ///             false if there was no Node Record found, or a Node Record with an incorrect version was found.
        ///
        /// If this returns true, NodeRecordContentFailedCheckDescription may contain a useful diagnostic.
        ///
        /// This should not be used to check whether the Node Record Sections should be accessed or not.
        /// NodeRecordExists serves that purpose.
        ///
        static bool NodeRecordContentFaultIsPresent();

        /// Implemented on a per Node basis, the System Constraints have been exceeded if any Heap or Table related to modeling
        /// or tracking the System (and therefore sized by the System Constraints) has failed to acquire.
        /// Note that this is about the actual System exceeding the Constraints at runtime and does not replace
        /// the checks (static and otherwise) on the Node Record against the System Constraints.
        ///
        static bool SystemConstraintsExceeded() { return Instance().SystemConstraintsExceededImplementation(); }

        /// Translate NodeIdentity::NodeNumber() data into the correct form for use by the NodeDataManager.
        /// A/B Pairs of Nodes both have the same Node Record so the NodeDataManager will treat both as 0.
        ///
        static HamJet::Types::HJTypes::NodeNumber NodeDataNodeNumber();

        /// Get the Binding Design Reference that applies to this Node (may be 'None')
        ///
        static HamJet::Types::AVX3Types::DesignReference GetBindingDesignReference();

        /// Get the text description for the status of the last attempt to load and validate the Node Record.
        /// Intended to be used when the NodeRecordContent Fault is present.
        /// Will be "Unknown" if no Node Record has been attempted to be loaded, "OK" if a valid Node Record is loaded, or
        /// some hint as to why it's Invalid or failed to load, otherwise.
        ///
        static const char* NodeRecordContentFailedCheckDescription();

        /// Initialise anything that requires the Network Stack to exist to be initialised successfully.
        ///
        virtual void NetworkStackDependentInit() {};

        /// Get the Node Record Version for this Node
        ///
        uint8_t NodeRecordVersion() const { return _NodeRecordVersion; }

        /// Get whether this Node is part of an A/B pair.
        /// A/B pairs share the same Node Record.
        ///
        bool IsPartOfABPair() const { return _IsPartOfABPair; }

        /// Get whether this Node is a Registration Node.
        /// This means it will request the CRUD and Registration Code after receiving its Node Record and Member List.
        ///
        bool IsRegistrationNode() const { return _IsRegistrationNode; }

    protected:
        static constexpr bool _Trace = true;

        /// Construct the Node
        /// Protected as it is intended that this is only instantiated by an inheriting class.
        ///
        Node( HamJet::Types::AVX3Types::Group memberGroup,
              uint8_t nodeRecordVersion = 0, bool isPartOfABPair = false,
              const HamJet::RTE::Patterns::Function<bool>* pisOverrideable = nullptr,
              HamJet::Types::AVX3Types::Group groupToLead = HamJet::Types::AVX3Types::Group::None,
              HamJet::Types::AVX3Types::Group localGroup = HamJet::Types::AVX3Types::Group::None );

        virtual void LoadAndCheckNodeRecord() { _nodeRecordStatus = {}; }

        virtual HamJet::Types::AVX3Types::DesignReference BindingDesignReference() { return HamJet::Types::AVX3Types::DesignReference::None; }

        /// Checks if a node record has valid content.
        /// Should not be called if no Node Record has been loaded.
        ///
        /// Sets _nodeRecordStatus as a side-effect.
        /// PENDING: Could have no side-effects and instead return an Error for a cleaner interface, but a larger scope of change.
        ///
        /// @return  True if a node record has been loaded and has valid content
        ///          False if a node record has been loaded and has invalid content
        ///
        virtual bool CheckNodeRecordContent() = 0;

        /// Inheriting classes must implement this to give the base class access to their Node Record Structure.
        ///
        virtual HamJet::Data::Utilities::IPackable& NodeRecordStructure() = 0;

        /// Read the Vessel Key from the Node Record (if it exists AND if it includes
        /// a Vessel Key).
        /// Default is to return '0' which is interpreted as 'None' (same as System Key).
        ///
        virtual HamJet::Types::HJTypes::Key32 NodeRecordVesselKey() { return HamJet::Types::HJTypes::Key32::None; }

        /// Do any Node specific re-initialisation when a new Node Record is loaded.
        /// Called before the global NewNodeRecordLoaded trigger.
        /// Does nothing unless an override is specified.
        ///
        /// NOTE that this is ALWAYS called whenever we try to Load a Node Record (i.e. during Main Task initialisation AND by the System Membership
        /// when a new Node Record has been retrieved from our glorious Leader) - regardless of the validity or correctness of that Node Record, or
        /// even of its very existence.
        /// This is to give any dependent classes a chance to revert to defaults if the Node Record is missing or in some way invalid.
        /// Use NodeRecordExists() and/or NodeRecordContentIsValid() to check the status of the Node Record where necessary.
        ///
        virtual void HandleNewNodeRecord() {}

        virtual void UpdateSystemModel() {}

        /// The specific implementation of SystemConstraintsExceeded.
        /// Implementations are all provided by inheriting classes in this file,
        /// at whichever level of the hierarchy that is responsible for constructing the NodeTable and
        /// the Unit Heap/System Model for each kind of Node.
        ///
        virtual bool SystemConstraintsExceededImplementation() = 0;

        /// Get a pointer to the Binding Section of this node's NodeRecord.
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetBinding()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).Binding ) )
                                          : nullptr;
        }

        /// Get a pointer to the Configuration Section of this node's NodeRecord
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetConfiguration()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).Configuration ) )
                                          : nullptr;
        }

        /// Get a pointer to the Context Section of this node's NodeRecord
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetContext()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).Context ) )
                                          : nullptr;
        }

        /// Get a pointer to the Parameters Section of this node's NodeRecord
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetParameters()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).Parameters ) )
                                          : nullptr;
        }

        /// Get a pointer to the ExpectedUnits Section of this node's NodeRecord
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetExpectedUnits()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).ExpectedUnits ) )
                                          : nullptr;
        }

        /// Get a pointer to the ExpectedSystemRingBusCrossSegmentUnits Section of this node's NodeRecord
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetSystemRingBusCrossSegmentUnits()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).SystemRingBusCrossSegmentUnits ) )
                                          : nullptr;
        }

        /// Get a pointer to the ExpectedExtensionBusUnits Section of this node's NodeRecord
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetExpectedExtensionBusUnits()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).ExpectedExtensionBusUnits ) )
                                          : nullptr;
        }

        /// Get a pointer to the ExpectedPropulsionLineBusUnits Section of this node's NodeRecord
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetExpectedPropulsionLineBusUnits()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).ExpectedPropulsionLineBusUnits ) )
                                          : nullptr;
        }

        /// Get a pointer to the ExpectedLocalBusUnits Section of this node's NodeRecord
        /// Will be nullptr if no valid Node Record exists.
        ///
        template<typename NodeRecordT, typename SectionT>
        static SectionT* GetExpectedLocalBusUnits()
        {
            return ( NodeRecordExists() ) ? ( &( static_cast<NodeRecordT&>( Instance().NodeRecordStructure() ).ExpectedLocalBusUnits ) )
                                          : nullptr;
        }

        /// A convenience function for custom Node Record Content Checks
        ///
        static void PerformNodeRecordContentCheck( bool& isValid, bool check, const char* const pdiagnostic )
        {
            if ( isValid && !check )
            {
                isValid = false;
                Instance()._nodeRecordStatus = { ErrorNo::ErrorInvalid, pdiagnostic };
                HamJet::RTE::Diagnostics::Debug::WriteLine( "Node Record Invalid: %s", pdiagnostic );
            }
        }

        /// A convenience function for custom Node Record Content Checks that return nullptr on success,
        /// and a helpful diagnostic string on failure.
        ///
        static void PerformNodeRecordContentCheck( bool& isValid, const char* const pdiagnostic )
        {
            if ( isValid && ( pdiagnostic != nullptr ) )
            {
                isValid = false;
                Instance()._nodeRecordStatus = { ErrorNo::ErrorInvalid, pdiagnostic };
                HamJet::RTE::Diagnostics::Debug::WriteLine( "Node Record Invalid: %s", pdiagnostic );
            }
        }

        /// A convenience function for Nodes that need to check for consistency of their RemoteModel
        /// Node Record Section against the System Constraints.
        /// Relies on identical naming conventions in the Node Record.
        ///
        template<typename RemoteModelT>
        static bool RemoteModelIsValid( const RemoteModelT& remoteModel )
        {
            using HamJet::Models::SystemModels::AVX3::SystemConstraints;
            bool isValid = true;

            // Check that the maximum Operating Position count per Control Station is obeyed
            for ( uint_fast8_t i = 0; (i < remoteModel.OperatingPositionCount) && isValid; i++ )
            {
                auto& context = remoteModel.OperatingPosition[i].Context;
                uint_fast8_t count = 1;

                // Add up ALL the Operating Positions that share this Context
                for ( uint_fast8_t j = (i + 1); (j < remoteModel.OperatingPositionCount); j++ )
                {
                    if ( (remoteModel.OperatingPosition[j].Context.AreaIndex == context.AreaIndex) &&
                        (remoteModel.OperatingPosition[j].Context.ControlStationIndex == context.ControlStationIndex) )
                    {
                        count++;
                    }
                }
                isValid &= (count <= SystemConstraints::MaximumOperatingPositionsPerControlStation);
            }

            // Check that the minimum Standard Control Set count is obeyed
            isValid &= (remoteModel.StandardControlSetCount > 0);
            // Check that the total Remote Control Set count is obeyed
            isValid &= ((remoteModel.StandardControlSetCount + remoteModel.ThreeAxisControlSetCount) <= SystemConstraints::MaximumRemoteControlSets);

            // Check that the total Remote Control Set count per Operating Position is obeyed
            for ( uint_fast8_t i = 0; (i < remoteModel.StandardControlSetCount) && isValid; i++ )
            {
                auto& context = remoteModel.StandardControlSet[i].Context;
                uint_fast8_t count = 1;

                // Add up ALL the Control Sets that share this Context
                for ( uint_fast8_t j = (i + 1); (j < remoteModel.StandardControlSetCount); j++ )
                {
                    if ( (remoteModel.StandardControlSet[j].Context.AreaIndex == context.AreaIndex) &&
                        (remoteModel.StandardControlSet[j].Context.ControlStationIndex == context.ControlStationIndex) &&
                        (remoteModel.StandardControlSet[j].Context.OperatingPositionIndex == context.OperatingPositionIndex) )
                    {
                        count++;
                    }
                }
                for ( uint_fast8_t j = 0; (j < remoteModel.ThreeAxisControlSetCount); j++ )
                {
                    if ( (remoteModel.ThreeAxisControlSet[j].Context.AreaIndex == context.AreaIndex) &&
                        (remoteModel.ThreeAxisControlSet[j].Context.ControlStationIndex == context.ControlStationIndex) &&
                        (remoteModel.ThreeAxisControlSet[j].Context.OperatingPositionIndex == context.OperatingPositionIndex) )
                    {
                        count++;
                    }
                }
                isValid &= (count <= SystemConstraints::MaximumRemoteControlSetsPerOperatingPosition);
            }
            // Repeat for Three Axis Control Sets on their own (just in case there's 11 all on one Operating Position with no
            // Standard Control Sets)
            for ( uint_fast8_t i = 0; (i < remoteModel.ThreeAxisControlSetCount) && isValid; i++ )
            {
                auto& context = remoteModel.ThreeAxisControlSet[i].Context;
                uint_fast8_t count = 1;

                // Add up ALL the Control Sets that share this Context
                for ( uint32_t j = (i + 1); (j < remoteModel.ThreeAxisControlSetCount); j++ )
                {
                    if ( (remoteModel.ThreeAxisControlSet[j].Context.AreaIndex == context.AreaIndex) &&
                        (remoteModel.ThreeAxisControlSet[j].Context.ControlStationIndex == context.ControlStationIndex) &&
                        (remoteModel.ThreeAxisControlSet[j].Context.OperatingPositionIndex == context.OperatingPositionIndex) )
                    {
                        count++;
                    }
                }
                isValid &= (count <= SystemConstraints::MaximumThreeAxisControlSetsPerOperatingPosition);
            }

            return isValid;
        }

        /// Dummy Node Record for use by Nodes that don't have a Node Record
        class DummyNodeRecord : public HamJet::Data::Utilities::IPackable
        {
            uint32_t EncodedSize() const override { return 0uL; }
            int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const override { return 0; }
            bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) override { return true; }
        };

        HamJet::RTE::Diagnostics::Error _nodeRecordStatus;

        /// Trigger classes in this node to handle when a new NodeRecord is loaded,
        /// valid or not.
        ///
        /// @attribute Trigger(NewNodeRecordLoaded, Function)
        ///
        static void NewNodeRecordLoaded();

        /// Trigger classes in this node to handle when a new Vessel is detected (either the
        /// first ever, or a change of Vessel).
        /// NOTE:- This is called BEFORE the Trigger for 'NewNodeRecordLoaded', and only for
        /// valid Node Records.
        ///
        /// @attribute Trigger(NewVesselKeyDetected, Function)
        ///
        static void NewVesselKeyDetected();

    private:
        // Information set by the derived class at construction
        const uint8_t _NodeRecordVersion;
        const bool _IsPartOfABPair;
        const bool _IsRegistrationNode;
    };


    template <uint32_t MaximumTrackedNodes,
              HamJet::Types::AVX3Types::Group MembershipGroup = HamJet::Types::AVX3Types::Group::None,
              typename UnitHeapT = VesselLeaderUnitHeap>
    class UnboundNode : public Node
    {
    protected:
        /// Construct the Node
        /// Protected as it is intended that this is only instantiated by an inheriting class.
        ///
        UnboundNode() :
            Node( MembershipGroup )
        {
            static HamJet::RTE::Collections::ReferenceVector<HamJet::Models::SystemModels::AVX3::Node, MaximumTrackedNodes> nodeTable;
            HamJet::SystemAccess::AVX3::NodeTracker::Init( _unitHeap, nodeTable );
        }

        /// The Unit Heap may fail to acquire or the Node Tracker may fail to track when the System Constraints are exceeded.
        ///
        bool SystemConstraintsExceededImplementation() final
        {
            return ( _unitHeap.FailedToAcquire() ||
                     HamJet::SystemAccess::AVX3::NodeTracker::FailedToTrack() );
        }

    private:
        UnitHeapT _unitHeap;

    };

    class BoundNode : public Node
    {
    protected:
        /// Construct the Node
        /// Protected as it is intended that this is only instantiated by an inheriting class.
        ///
        BoundNode( HamJet::Types::AVX3Types::Group memberGroup,
                   uint8_t nodeRecordVersion, bool isPartOfABPair,
                   uint32_t dataRetrievalStandoffTime = 0,
                   const HamJet::RTE::Patterns::Function<bool>* pisOverrideable = nullptr,
                   HamJet::Types::AVX3Types::Group groupToLead = HamJet::Types::AVX3Types::Group::None,
                   HamJet::Types::AVX3Types::Group localGroup = HamJet::Types::AVX3Types::Group::None );

        void LoadAndCheckNodeRecord() override;

        HamJet::Types::AVX3Types::DesignReference BindingDesignReference() override;
    };


    /// A System Node is a Bound Node that has a SystemModel (and therefore a Highlander SystemModelManager).
    /// Both Leader and Follower Nodes are System Nodes.
    /// It is recommended to inherit from either Leader or Follower to enforce the correct Initialisation of Leadership.
    ///
    template<uint32_t MaximumTrackedNodes, typename SystemModelManagerT, typename DiagnosticsT>
    class SystemNode : public BoundNode
    {
    protected:
        /// Protected constructor as it is intended that this is only instantiated by an inheriting class.
        ///
        SystemNode( HamJet::Types::AVX3Types::Group memberGroup,
                    uint8_t nodeRecordVersion, bool isPartOfABPair,
                    uint32_t dataRetrievalStandoffTime,
                    const HamJet::RTE::Patterns::Function<bool>* pisOverrideable,
                    HamJet::Types::AVX3Types::Group groupToLead = HamJet::Types::AVX3Types::Group::None,
                    HamJet::Types::AVX3Types::Group localGroup = HamJet::Types::AVX3Types::Group::None ) :
            BoundNode( memberGroup, nodeRecordVersion, isPartOfABPair,
                       dataRetrievalStandoffTime, pisOverrideable,
                       groupToLead, localGroup )
        {
            static SystemModelManagerT systemModelManager;
            static HamJet::RTE::Collections::ReferenceVector<HamJet::Models::SystemModels::AVX3::Node, MaximumTrackedNodes> nodeTable;
            HamJet::SystemAccess::AVX3::NodeTracker::Init( systemModelManager.UnitHeap(), nodeTable, &( systemModelManager.SystemModel() ) );
            DiagnosticsT::SetSystemModel( systemModelManager.SystemModel() );
        }

        /// (Re)Build the SystemModel when a new Node Record is loaded
        ///
        void UpdateSystemModel() override
        {
            // NOTE that Highlander::Instance() will _TRACE_ASSERT_ if we haven't actually been set-up yet
            SystemModelManager::Instance().UpdateSystemModel();
        }

        /// The System Model Heaps may fail to acquire or the Node Tracker may fail to track when the System Constraints are exceeded.
        ///
        bool SystemConstraintsExceededImplementation() override
        {
            return ( SystemModelManager::Instance().FailedToAcquire() ||
                     HamJet::SystemAccess::AVX3::NodeTracker::FailedToTrack() );
        }

    };

    /// An infrastructure Node is a Bound Node that does not have a System Model.
    /// Note it may or may not have Diagnostics, but it does not have to initialise
    /// them due to not having a System Model.
    /// It is currently assumed that all Infrastructure Nodes belong to the Remote System,
    /// and are always override-able.
    ///
    template <uint32_t MaximumTrackedNodes, typename UnitHeapT = VesselLeaderUnitHeap>
    class InfrastructureNode : public BoundNode
    {
    protected:
        /// Protected constructor as it is intended that this is only instantiated by an inheriting class.
        ///
        InfrastructureNode( uint8_t nodeRecordVersion, bool isPartOfABPair, HamJet::Types::AVX3Types::Group memberGroup = HamJet::Types::AVX3Types::Group::Vessel ) :
            BoundNode( memberGroup, nodeRecordVersion, isPartOfABPair,
                       // Infrastructure Nodes should request after a random time between 1000 and 1999ms to distribute the infrastructure Nodes
                       // more or less evenly, but after the Leader Nodes.
                       1000 + HamJet::RTE::Math::GlobalRandom.Next( 2000 ) )
        {
            static HamJet::RTE::Collections::ReferenceVector<HamJet::Models::SystemModels::AVX3::Node, MaximumTrackedNodes> nodeTable;
            HamJet::SystemAccess::AVX3::NodeTracker::Init( _unitHeap, nodeTable );
        }

        /// The Unit Heap may fail to acquire or the Node Tracker may fail to track when the System Constraints are exceeded.
        ///
        bool SystemConstraintsExceededImplementation() final
        {
            return (_unitHeap.FailedToAcquire() ||
                HamJet::SystemAccess::AVX3::NodeTracker::FailedToTrack());
        }

    private:
        UnitHeapT _unitHeap;

    };

    /// A Leader Node is a System Node that is a Leader.
    ///
    template<uint32_t MaximumTrackedNodes, typename SystemModelManagerT, typename DiagnosticsT>
    class LeaderNode : public SystemNode<MaximumTrackedNodes, SystemModelManagerT, DiagnosticsT>
    {
    protected:
        /// Protected constructor as it is intended that this is only instantiated by an inheriting class.
        ///
        LeaderNode( HamJet::Types::AVX3Types::Group memberGroup,
                    uint8_t nodeRecordVersion, bool isPartOfABPair,
                    HamJet::Types::AVX3Types::Group groupToLead,
                    HamJet::Types::AVX3Types::Group localGroup = HamJet::Types::AVX3Types::Group::None,
                    const HamJet::RTE::Patterns::Function<bool>* pisOverrideable = nullptr ) :
            SystemNode<MaximumTrackedNodes, SystemModelManagerT, DiagnosticsT>(
                        memberGroup, nodeRecordVersion, isPartOfABPair,
                        // Leader Nodes should request Node Records instantly to minimise startup delay
                        0, pisOverrideable,
                        groupToLead, localGroup )
        { }

    };

    /// A Follower Node is a System Node that is not a Leader.
    ///
    template<uint32_t MaximumTrackedNodes, typename SystemModelManagerT, typename DiagnosticsT>
    class FollowerNode : public SystemNode<MaximumTrackedNodes, SystemModelManagerT, DiagnosticsT>
    {
    protected:
        /// Protected constructor as it is intended that this is only instantiated by an inheriting class.
        ///
        FollowerNode( HamJet::Types::AVX3Types::Group memberGroup,
                      uint8_t nodeRecordVersion, bool isPartOfABPair,
                      HamJet::RTE::Patterns::Function<bool>* pisOverrideable = nullptr ) :
            SystemNode<MaximumTrackedNodes, SystemModelManagerT, DiagnosticsT>(
                        memberGroup, nodeRecordVersion, isPartOfABPair,
                        // Follower Nodes should request Node Records after a random time between 2000 and 4999ms to distribute the follower Nodes
                        // more or less evenly, but after the Infrastructure Nodes.
                        2000 + HamJet::RTE::Math::GlobalRandom.Next( 3000 ),
                        pisOverrideable )
        { }

    };

    /// A Support Node is a Node that is the Leader of the Support Group, and a Member of no Group.
    /// Strictly speaking it is Unbound, but it uses the NodeDataManager to manage the Binding of other Nodes. So we
    /// make it as a Bound Node that never has a Node Record of its own.
    /// It has no SystemModel or Diagnostics.
    /// It is always override-able.
    ///
    template<uint32_t MaximumTrackedNodes>
    class SupportNode : public BoundNode
    {
    protected:
        /// Protected constructor as it is intended that this is only instantiated by an inheriting class.
        ///
        SupportNode() :
            // Support Nodes have no Node Record and therefore no Node Record Version.
            // Even if they request Node Records from an existing System, they don't care about the version.
            BoundNode( HamJet::Types::AVX3Types::Group::None, 0, false,
                       0u, nullptr,
                       HamJet::Types::AVX3Types::Group::Support )
        {
            static HamJet::RTE::Collections::ReferenceVector<HamJet::Models::SystemModels::AVX3::Node, MaximumTrackedNodes> nodeTable;
            HamJet::SystemAccess::AVX3::NodeTracker::Init( _unitHeap, nodeTable );
        }

        /// The Unit Heap may fail to acquire or the Node Tracker may fail to track when the System Constraints are exceeded.
        /// PENDING: The current implementation of the SDUSupport Node does not expose this through a Fault Flag.
        /// This is just included for completeness.
        ///
        bool SystemConstraintsExceededImplementation() final
        {
            return ( _unitHeap.FailedToAcquire() ||
                     HamJet::SystemAccess::AVX3::NodeTracker::FailedToTrack() );
        }

    private:
        SupportUnitHeap _unitHeap;

    };


    // Keeping all the MaximumTrackedNodes in one place for ease of updating:
    constexpr uint32_t SingleNetworkMaximumNodes = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerNetwork;
    constexpr uint32_t DualNetworkMaximumNodes = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerSystem;

    // The XIU is a ram-constrained small processor. As the XIU only needs to track VCU, PCUs and JCUs we reduce the number of tracked nodes here
    constexpr uint32_t XIUExternalInterfaceMaximumNodes = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumVCUs *
                                                                  HamJet::Models::SystemModels::AVX3::SystemConstraints::VCUNodesPerUnit +
                                                          HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPCUs *
                                                                  HamJet::Models::SystemModels::AVX3::SystemConstraints::PCUNodesPerUnit +
                                                          HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumJCUs *
                                                                  HamJet::Models::SystemModels::AVX3::SystemConstraints::JCUNodesPerUnit +
                                                          HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumSTUs *
                                                                  HamJet::Models::SystemModels::AVX3::SystemConstraints::STUNodesPerUnit;

    // 1 BIU per Control Station plus the Support Tool and the PCUBackupControlNode
    constexpr uint32_t BackupNetworkMaximumNodes = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations +
                                                   HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumSTUs + 1;

}
