/// Test the NodeTracker class.
///
/// These tests were added to help track down and verify the fix for http://hamctl/trac/ticket/9142
/// This is why these are using the ACU and LCU, and the SourceFunctionality/SourceRedundancy Fault aliasing example
/// as the basis for these tests.
/// This is also why these tests don't have exhaustive coverage: These were retrofitted to the existing NodeTracker,
/// which all evidence points to as working pretty well in the real world, and no longer experiences very much churn.
/// Adding exhaustive tests could be advisable before attempting a significant refactor, and may have been able to catch
/// this bug earlier, but are of limited value to add right now.
///

#include "gtest/gtest.h"
#include <algorithm>
#include "AVX3SystemTracking/NodeTracker.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Collections;


namespace
{
    // Mock data:
    constexpr auto ACUGUID = HJTypes::GUID28( 2222699 );
    constexpr auto ACUNodeNumber = HJTypes::NodeNumber( 2 );
    const AVX3Protocol::Heartbeat ACUHeartbeat
    {
        ACUGUID,
        ACUNodeNumber,
        AVX3Types::NodeType::ACUControl,
        HamJet::Types::AVX3Types::OperatingCondition::FullyOperational,
        false, false, false,
        HamJet::Types::AVX3Types::LeadershipState::Uninitialised,
        HamJet::Types::HJTypes::Discrete::NotFitted,
        HamJet::Types::AVX3Types::DesignReference::Invalid
    };

    constexpr auto LCUGUID = HJTypes::GUID28( 23244363 );
    constexpr auto LCUNodeNumber = HJTypes::NodeNumber( 0 );
    const AVX3Protocol::Heartbeat LCUHeartbeat
    {
        LCUGUID,
        LCUNodeNumber,
        AVX3Types::NodeType::LCULocalControl,
        HamJet::Types::AVX3Types::OperatingCondition::FullyOperational,
        false, false, false,
        HamJet::Types::AVX3Types::LeadershipState::Uninitialised,
        HamJet::Types::HJTypes::Discrete::NotFitted,
        HamJet::Types::AVX3Types::DesignReference::Invalid
    };

    // Source Functionality is in the first 64 bits, so we don't need to worry about BigFlags or ExtendedNodeFaults here.
    const AVX3Protocol::NodeFaults LCUSourceFunctionalityFault
    {
        Flags64<AVX3Types::LCULocalControlFaultFlagID>
        {
            AVX3Types::LCULocalControlFaultFlagID::SourceFunctionality
        }.Value()
    };

    constexpr auto SystemKey = HJTypes::Key32::FromConstant( 1234 );
    constexpr auto SingleNetwork = ( 1 << 0 );

    // Helper functions:
    void Tick( uint32_t count )
    {
        for ( uint32_t tick = 0; tick < count; tick++ )
        {
            NodeTracker::Tick();
        }
    }

    constexpr ISO11783Protocol::Address FirstAddress{ 48 };
    constexpr ISO11783Protocol::Address SecondAddress{ 102 };

    bool ACUSourceRedundancyFaultIsPresent()
    {
        // We can't re-use the RemoteFaultCache without also bringing in a requirement to populate the Electrical System Lookup
        // so we just have our own implementation of the fault-checking logic here.
        const auto& nodes = NodeTracker::Nodes();
        return std::any_of( nodes.begin(), nodes.end(),
                            []( const auto& node )
                            {
                                return node.Item().FaultIsPresent( AVX3Types::ACUControlFaultFlagID::SourceRedundancy );
                            } );
    }

    void AddACU()
    {
        NodeTracker::HandleHeartbeat( ACUHeartbeat, SingleNetwork, FirstAddress );
        // We need to trust the ACU (but not the LCU) so that the RemoteFaultCache considers it as a candidate
        NodeTracker::HandleSystemCredentials( { SystemKey, ACUGUID, ACUNodeNumber }, SingleNetwork, FirstAddress );
    }

    void AddClashingUntrustedLCU()
    {
        NodeTracker::HandleHeartbeat( LCUHeartbeat, SingleNetwork, FirstAddress );
    }

    void MoveACUToNewAddress()
    {
        NodeTracker::HandleHeartbeat( ACUHeartbeat, SingleNetwork, SecondAddress );
    }

    void AddLCUSourceFunctionalityFault()
    {
        NodeTracker::HandleNodeFaults( LCUSourceFunctionalityFault, SingleNetwork, FirstAddress );
    }
}
class TestNodeTracker : public testing::Test
{
public:
    TestNodeTracker() :
        _heap( _storage, std::size( _storage ) )
    {
        NodeTracker::Init( _heap, _table, nullptr );
        NodeTracker::HandleSystemKeyUpdated( SystemKey );
    }

    // Unit Heap
    static constexpr uint32_t RequiredSizeOfUnitHeap = HamJet::Models::SystemModels::AVX3::UnitHeap::ACUHeapSize;
    using UnitHeap = HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<HamJet::Models::SystemModels::AVX3::AdvancedControlUnit>;
    // 2 ACUs, 3 Nodes each:
    static constexpr uint32_t NodeTableCapacity = 6;
    using NodeTable = ReferenceVector<HamJet::Models::SystemModels::AVX3::Node, NodeTableCapacity>;

private:
    uint8_t _storage[RequiredSizeOfUnitHeap]{};
    UnitHeap _heap;
    NodeTable _table;
};

class TestNodeTrackerWithAddressBook : public TestNodeTracker
{
public:
    TestNodeTrackerWithAddressBook() :
        _addressBook( SingleNetwork, 0 )
    {
        NodeTracker::EnableAddressBookOptimisation( _addressBook );
    }

private:
    AddressBook _addressBook;
};

TEST_F( TestNodeTracker, TestAddressClashNoTick )
{
    AddACU();
    AddClashingUntrustedLCU();
    EXPECT_EQ( NodeTracker::NodeCount(), 3 );

    MoveACUToNewAddress();
    AddLCUSourceFunctionalityFault();
    EXPECT_FALSE( ACUSourceRedundancyFaultIsPresent() );
}

TEST_F( TestNodeTracker, TestAddressClashTickAddressExpiry )
{
    AddACU();
    AddClashingUntrustedLCU();
    EXPECT_EQ( NodeTracker::NodeCount(), 3 );

    Tick( NodeTracker::AddressExpiryAgeInTicks + 1 );

    MoveACUToNewAddress();
    AddLCUSourceFunctionalityFault();
    EXPECT_FALSE( ACUSourceRedundancyFaultIsPresent() );
}

TEST_F( TestNodeTracker, TestAddressClashTickNodeExpiry )
{
    AddACU();
    AddClashingUntrustedLCU();
    EXPECT_EQ( NodeTracker::NodeCount(), 3 );

    Tick( NodeTracker::ExpiryAgeInTicks + 1 );

    MoveACUToNewAddress();
    AddLCUSourceFunctionalityFault();
    EXPECT_FALSE( ACUSourceRedundancyFaultIsPresent() );
}

TEST_F( TestNodeTrackerWithAddressBook, TestAddressClashNoTick )
{
    AddACU();
    AddClashingUntrustedLCU();
    EXPECT_EQ( NodeTracker::NodeCount(), 3 );

    MoveACUToNewAddress();
    AddLCUSourceFunctionalityFault();
    EXPECT_FALSE( ACUSourceRedundancyFaultIsPresent() );
}

TEST_F( TestNodeTrackerWithAddressBook, TestAddressClashTickAddressExpiry )
{
    AddACU();
    AddClashingUntrustedLCU();
    EXPECT_EQ( NodeTracker::NodeCount(), 3 );

    Tick( NodeTracker::AddressExpiryAgeInTicks + 1 );

    MoveACUToNewAddress();
    AddLCUSourceFunctionalityFault();
    EXPECT_FALSE( ACUSourceRedundancyFaultIsPresent() );
}

TEST_F( TestNodeTrackerWithAddressBook, TestAddressClashTickNodeExpiry )
{
    AddACU();
    AddClashingUntrustedLCU();
    EXPECT_EQ( NodeTracker::NodeCount(), 3 );

    Tick( NodeTracker::ExpiryAgeInTicks + 1 );

    MoveACUToNewAddress();
    AddLCUSourceFunctionalityFault();
    EXPECT_FALSE( ACUSourceRedundancyFaultIsPresent() );
}
