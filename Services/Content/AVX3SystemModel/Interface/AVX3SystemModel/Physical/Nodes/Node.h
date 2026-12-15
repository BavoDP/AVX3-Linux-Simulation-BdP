/// A node in the System Model
///
/// @file Node.h
/// @date 16/06/2016
///

#pragma once

// Includes
#include "HamRTime/Collections/Flags.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJDataUtilities/Enum.h"
#include "HJDataUtilities/ByteRepresentation.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of Parent class
    // Necessary as Unit.h #include's this file so we can't #include "Unit.h" from here
    class Unit;

    struct NodeNetworkInfo
    {
    public:
        NodeNetworkInfo() :
            AgeInTicks( 0 ),
            // Set NetworkID to UINT8_MAX as we use 0.AddressNull as the "local" node
            // In AVX3, this needs to hold a HJNetworkComms::NetworkPortReference. This size
            // is checked in AVX3 Common SystemModelManager
            NetworkID( UINT8_MAX ),
            Address( HamJet::Protocols::ISO11783Protocol::Address::AddressNull ),
            Present( false )
        { }

        // The expected Tick Period in ms. Can be used to convert the Age In Ticks to ms.
        // Care should be taken that timeouts are a multiple of this Period to avoid adding extra time unintentionally.
        static constexpr uint32_t TickPeriod = 50;
        // Duplicated in HJNetworkComms, with a static_assert in AVX3 Common SystemModelManager for consistency
        static constexpr uint8_t LocalNetworkID = 0;
        uint8_t AgeInTicks;
        uint8_t NetworkID;
        HamJet::Protocols::ISO11783Protocol::Address Address;
        bool Present;

        bool Assigned() const
        {
            if ( ( NetworkID == LocalNetworkID ) &&
                 ( Address == HamJet::Protocols::ISO11783Protocol::Address::AddressNull ) )
            {
                // Local Node, always assigned
                return true;
            }
            // For everything else, require a valid Address
            return ( Address <= HamJet::Protocols::ISO11783Protocol::Address::AddressLast );
        }
    };

    // This tracked Node has trust with this System if:
    //  - The tracked Node's System Key is Valid AND
    //  - This System's System Key is Valid AND
    //  - The tracked Node's System Key is the same as this System's System Key
    //
    enum class NodeSystemKeyState : uint8_t
    {
        // We haven't seen the System Key from this Node yet - we just don't know...
        IsUnknown = 0,
        // The Node's System Key is valid and matches our own
        IsTrusted,
        // The Node's System Key is valid and DOESN'T match our own
        IsUntrusted,
        // The Node's System Key is invalid - up to you if you want to trust it or not...
        IsInvalid
    };


    /// Base class for a Node in the System Model.
    /// Don't use this class directly - use Single/DualNetworkNode instead.
    ///
    class Node
    {
    public:
        /// The Type of this node. Should be overridden by derived classes.
        ///
        virtual HamJet::Types::AVX3Types::AppType Type() const = 0;

        /// The number of networks this node is on. Usually 1, sometimes 2.
        /// Should be overridden by derived classes.
        ///
        virtual uint32_t NetworkCount() const = 0;

        /// Get a pointer to the Network Info struct for this Node
        /// Should be overridden by derived classes.
        ///
        virtual const NodeNetworkInfo* NetworkInfo( uint32_t index ) const = 0;

        /// Get a pointer to the first Network Info struct that has Present set to true.
        /// Returns nullptr if this Node is not Present on any Network.
        ///
        virtual const NodeNetworkInfo* FirstPresentNetworkInfo() const = 0;

        /// Update the Network Info data for this Node at the given index.
        ///
        virtual void UpdateNetwork( uint32_t index, uint8_t network, HamJet::Protocols::ISO11783Protocol::Address address, bool present ) = 0;

        /// Tick the Network Info data for this Node at the given index
        ///
        virtual void TickNetwork( uint32_t index ) = 0;

        /// Expire the Network Info data for this Node at the given index
        ///
        virtual void ExpireNetwork( uint32_t index ) = 0;

        /// Un-assign the Network Info data for this Node at the given index.
        /// This is different from Expiry as even when Expired the Network Info will remain Assigned.
        /// This needs to be called when another Node takes over and this Node has not claimed another Address.
        ///
        virtual void UnassignNetwork( uint32_t index ) = 0;

        /// Get the Parent Unit for this Node.
        /// We use the convention that BaseUnit returns a reference to the *base* Unit class,
        /// while the derived Node classes have a member function Unit() that returns the
        /// derived unit type.
        ///
        virtual SystemModels::AVX3::Unit& BaseUnit() = 0;
        virtual const SystemModels::AVX3::Unit& BaseUnit() const = 0;

        /// Certain classes of Nodes may override this to set the correct expectation.
        ///
        virtual bool IsAlwaysExpected() const { return true; }

        /// Get the NodeNumber for this node.
        ///
        HamJet::Types::HJTypes::NodeNumber NodeNumber() const { return _NodeNumber; }

        HamJet::Types::HJTypes::GUID32 NodeGUID() const;

        // Node Properties

        bool IsOverridden() const { return _isOverridden; }
        void SetIsOverridden( bool isOverridden ) { _isOverridden = isOverridden; }

        bool IsStopped() const { return _isStopped; }
        void SetIsStopped( bool isStopped ) { _isStopped = isStopped; }

        bool IsOverrideable() const { return _isOverrideable; }
        void SetIsOverrideable( bool isOverrideable ) { _isOverrideable = isOverrideable; }

        HamJet::Types::AVX3Types::LeadershipState LeadershipState() const { return _leadershipState; }
        void SetLeadershipState( HamJet::Types::AVX3Types::LeadershipState leadershipState ) { _leadershipState = leadershipState; }

        HamJet::Types::AVX3Types::OperatingCondition OperatingCondition() const { return _operatingCondition; }
        bool IsOperational() const
        {
            return ( ( _operatingCondition == HamJet::Types::AVX3Types::OperatingCondition::FullyOperational ) ||
                     ( _operatingCondition == HamJet::Types::AVX3Types::OperatingCondition::OperationalWithNonCriticalFaults ) );
        }
        void SetOperatingCondition( HamJet::Types::AVX3Types::OperatingCondition operatingCondition ) { _operatingCondition = operatingCondition; }

        /// Determine if this Node has the Mux or not. Someone ALWAYS has it - we may not be able to see them, but someone MUST have it.
        /// Recommend checking for Network presence (i.e. with `FirstPresentNetworkInfo()`).
        ///
        bool HasMux() const;

        /// This tracked Node has trust with this System if:
        ///  - The tracked Node's System Key is Valid AND
        ///  - This System's System Key is Valid AND
        ///  - The tracked Node's System Key is the same as this System's System Key
        ///
        void SetSystemKeyState( NodeSystemKeyState state ) { _systemKeyState = state; }
        NodeSystemKeyState SystemKeyState() const { return _systemKeyState; }

        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID> Faults() const
        {
            return _faults;
        }

        bool SetFaults( uint64_t faults )
        {
            const auto full = HamJet::Data::Utilities::ByteRepresentation( faults );
            const auto first = full.Slice<4>( 0 ).Cast<uint32_t>();
            const auto second = full.Slice<4>( 4 ).Cast<uint32_t>();

            bool changed = ( ( first != _faults.BaseValue<0>() ) ||
                             ( second != _faults.BaseValue<1>() ) );

            _faults.SetBaseValue<0>( first );
            _faults.SetBaseValue<1>( second );

            return changed;
        }

        bool SetExtendedFaults( uint64_t extendedFaults )
        {
            const auto full = HamJet::Data::Utilities::ByteRepresentation( extendedFaults );
            const auto first = full.Slice<4>( 0 ).Cast<uint32_t>();
            const auto second = full.Slice<4>( 4 ).Cast<uint32_t>();

            bool changed = ( ( first != _faults.BaseValue<2>() ) ||
                             ( second != _faults.BaseValue<3>() ) );

            _faults.SetBaseValue<2>( first );
            _faults.SetBaseValue<3>( second );

            return changed;
        }

        /// Check if a Fault is present.
        /// If the type of the Fault Flag is not the correct one for this Node Type,
        /// it will safely return false.
        ///
        template<typename FaultFlagIDT>
        bool FaultIsPresent( const HamJet::RTE::Collections::Flags<FaultFlagIDT>& faults ) const
        {
            if ( FaultFlagIDIsRelevant<FaultFlagIDT>() )
            {
                return _faults.Cast<FaultFlagIDT>().ContainsAny( faults );
            }
            return false;
        }

        template<typename FaultFlagIDT>
        bool FaultIsPresent( FaultFlagIDT fault ) const
        {
            if ( FaultFlagIDIsRelevant<FaultFlagIDT>() )
            {
                return _faults.Cast<FaultFlagIDT>().Contains( fault );
            }
            return false;
        }

        /// Returns true if the node trusts the caller based on this system's System Key
        ///
        bool HasTrust() const { return _systemKeyState == NodeSystemKeyState::IsTrusted; }

        /// Refreshes the last seen age for network
        ///
        void RefreshNetworkAge( uint32_t index )
        {
            const NodeNetworkInfo* pnetworkInfo = NetworkInfo( index );
            if ( pnetworkInfo != nullptr )
            {
                // Update network age ONLY!
                UpdateNetwork( index, pnetworkInfo->NetworkID, pnetworkInfo->Address, pnetworkInfo->Present );
            }
        }

    protected:
        /// Construct a new Node that is part of a Unit.
        /// NodeNumber cannot be changed after construction.
        /// Constructor is 'protected' as this should only be constructed by inheriting classes.
        ///
        Node( HamJet::Types::HJTypes::NodeNumber nodeNumber ) :
            _NodeNumber( nodeNumber ),
            _isOverrideable( false ),
            _leadershipState( HamJet::Types::AVX3Types::LeadershipState::Uninitialised ),
            _operatingCondition( HamJet::Types::AVX3Types::OperatingCondition::NonFunctional ),
            _systemKeyState( NodeSystemKeyState::IsUnknown )
        { }

        const HamJet::Types::HJTypes::NodeNumber _NodeNumber;

    private:
        // Properties
        bool _isOverridden;
        bool _isStopped;
        bool _isOverrideable;
        HamJet::Types::AVX3Types::LeadershipState _leadershipState;
        HamJet::Types::AVX3Types::OperatingCondition _operatingCondition;
        NodeSystemKeyState _systemKeyState;
        HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::GenericFaultFlagID> _faults;

        // Delete the default constructor - MUST be built with a Node Number and Unit
        Node() = delete;

        /// Check the Type of this Node and compare it to the corresponding AppType(s) that the FaultFlagID Type is compatible with.
        /// Requires an implementation in the .cpp for each Node Type/FaultFlagID combination.
        /// If the implementation is missing any program that attempts to use this will safely fail to link.
        ///
        template<typename FaultFlagIDT>
        bool FaultFlagIDIsRelevant() const;
    };


    /// A Node in the System Model that only ever appears on ONE Network (e.g. CIUConsoleNode,
    /// JCUControlNode, etc.)
    /// Unit and NodeNumber cannot be changed after construction.
    /// 'UnitT' is expected to be derived from SystemModels::AVX3::Unit.
    ///
    template<class UnitT, HamJet::Types::AVX3Types::AppType AppT>
    class SingleNetworkNode : public Node
    {
    public:
        SingleNetworkNode( UnitT& unit, HamJet::Types::HJTypes::NodeNumber nodeNumber ) :
            Node( nodeNumber ),
            _unitT( unit )
        { }

        UnitT& Unit() const { return _unitT; }

        /// @see Node::BaseUnit()
        SystemModels::AVX3::Unit& BaseUnit() override { return _unitT; }
        const SystemModels::AVX3::Unit& BaseUnit() const override { return _unitT; }

        /// @see Node::Type()
        HamJet::Types::AVX3Types::AppType Type() const override { return AppT; }

        /// @see Node::NetworkCount()
        uint32_t NetworkCount() const override { return 1; }

        /// @see Node::NetworkInfo()
        const NodeNetworkInfo* NetworkInfo( uint32_t index ) const override
        {
            if ( index == 0 )
            {
                return &_networkInfo;
            }
            else
            {
                return nullptr;
            }
        }

        /// @see Node::FirstPresentNetworkInfo()
        const NodeNetworkInfo* FirstPresentNetworkInfo() const override
        {
            return ( _networkInfo.Present ) ? &_networkInfo : nullptr;
        }

        /// @see Node::UpdateNetwork()
        void UpdateNetwork( uint32_t index, uint8_t network, HamJet::Protocols::ISO11783Protocol::Address address, bool present ) override
        {
            _DEBUG_ASSERT_( index == 0 );
            if ( index == 0 )
            {
                _networkInfo.NetworkID = network;
                _networkInfo.Address = address;
                _networkInfo.Present = present;
                _networkInfo.AgeInTicks = 0;
            }
        }

        /// @see Node::TickNetwork()
        void TickNetwork( uint32_t index ) override
        {
            _DEBUG_ASSERT_( index == 0 );
            if ( index == 0 )
            {
                if (_networkInfo.AgeInTicks < UINT8_MAX)
                {
                    _networkInfo.AgeInTicks++;
                }
            }
        }

        /// @see Node::ExpireNetwork()
        void ExpireNetwork( uint32_t index ) override
        {
            _DEBUG_ASSERT_( index == 0 );
            if ( index == 0 )
            {
                _networkInfo.Present = false;
            }
        }

        /// @see Node::UnassignNetwork()
        void UnassignNetwork(uint32_t index) override
        {
            _DEBUG_ASSERT_(index == 0);
            if (index == 0)
            {
                _networkInfo.NetworkID = UINT8_MAX;
                _networkInfo.Address = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;
                _networkInfo.Present = false;
            }
        }

    private:
        UnitT& _unitT;
        NodeNetworkInfo _networkInfo;

        // Delete the default constructor - MUST be built with a Node Number and Unit
        SingleNetworkNode() = delete;
    };

    /// A Node in the System Model that appears on TWO Networks (e.g. VCUControlNode,
    /// PCUPropulsionLineNode, etc.)
    /// Unit and NodeNumber cannot be changed after construction.
    /// 'UnitT' is expected to be derived from SystemModels::AVX3::Unit.
    ///
    template<class UnitT, HamJet::Types::AVX3Types::AppType AppT>
    class DualNetworkNode : public Node
    {
    public:
        DualNetworkNode( UnitT& unit, HamJet::Types::HJTypes::NodeNumber nodeNumber ) :
            Node( nodeNumber ),
            _unitT( unit )
        { }

        UnitT& Unit() const { return _unitT; }

        /// @see Node::BaseUnit()
        SystemModels::AVX3::Unit& BaseUnit() override { return _unitT; }
        const SystemModels::AVX3::Unit& BaseUnit() const override { return _unitT; }

        /// @see Node::Type()
        HamJet::Types::AVX3Types::AppType Type() const override { return AppT; }

        /// @see Node::NetworkCount()
        uint32_t NetworkCount() const override { return _MaxNumNetworks; }

        /// @see Node::NetworkInfo()
        const NodeNetworkInfo* NetworkInfo( uint32_t index ) const override
        {
            if ( index < _MaxNumNetworks )
            {
                return &_networkInfo[index];
            }
            else
            {
                return nullptr;
            }
        }

        /// @see Node::FirstPresentNetworkInfo()
        const NodeNetworkInfo* FirstPresentNetworkInfo() const override
        {
            for ( uint32_t i = 0; i < _MaxNumNetworks; i++ )
            {
                if ( _networkInfo[i].Present )
                {
                    return &_networkInfo[i];
                }
            }
            return nullptr;
        }

        /// @see Node::UpdateNetwork()
        void UpdateNetwork( uint32_t index, uint8_t network, HamJet::Protocols::ISO11783Protocol::Address address, bool present ) override
        {
            _DEBUG_ASSERT_( index < _MaxNumNetworks );
            if ( index < _MaxNumNetworks )
            {
                _networkInfo[index].NetworkID = network;
                _networkInfo[index].Address = address;
                _networkInfo[index].Present = present;
                _networkInfo[index].AgeInTicks = 0;
            }
        }

        /// @see Node::TickNetwork()
        void TickNetwork( uint32_t index ) override
        {
            _DEBUG_ASSERT_( index < _MaxNumNetworks );
            if ( index < _MaxNumNetworks )
            {
                if ( _networkInfo[index].AgeInTicks < UINT8_MAX )
                {
                    _networkInfo[index].AgeInTicks++;
                }
            }
        }

        /// @see Node::ExpireNetwork()
        void ExpireNetwork( uint32_t index ) override
        {
            _DEBUG_ASSERT_( index < _MaxNumNetworks );
            if ( index < _MaxNumNetworks )
            {
                _networkInfo[index].Present = false;
            }
        }

        /// @see Node::UnassignNetwork()
        void UnassignNetwork( uint32_t index ) override
        {
            _DEBUG_ASSERT_( index < _MaxNumNetworks );
            if ( index < _MaxNumNetworks )
            {
                _networkInfo[index].NetworkID = UINT8_MAX;
                _networkInfo[index].Address = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;
                _networkInfo[index].Present = false;
            }
        }

    private:
        UnitT& _unitT;
        static const uint32_t _MaxNumNetworks = 2;
        NodeNetworkInfo _networkInfo[_MaxNumNetworks];

        // Delete the default constructor - MUST be built with a Node Number and Unit
        DualNetworkNode() = delete;
    };

    /// Support Nodes are just DualNetworkNodes, but they can come and go as they please.
    ///
    template<class UnitT, HamJet::Types::AVX3Types::AppType AppT>
    class SupportNode : public DualNetworkNode<UnitT, AppT >
    {
    public:
        SupportNode( UnitT& unit, HamJet::Types::HJTypes::NodeNumber nodeNumber ) :
            DualNetworkNode<UnitT, AppT>( unit, nodeNumber )
        {}

        /// Override to allow for the special behaviour of these Nodes.
        ///
        bool IsAlwaysExpected() const override { return false; }

    private:
        // Delete the default constructor - MUST be built with a Node Number and Unit
        SupportNode() = delete;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
