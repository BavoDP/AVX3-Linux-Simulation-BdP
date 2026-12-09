/// Test the Bus Status class
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "BusStatus.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Collections/Vector.h"
#include "AVX3SystemModel/Physical/Units/JetControlUnit.h"
#include "AVX3SystemModel/Physical/Units/SupportToolUnit.h"
#include "AVX3SystemModel/Physical/Units/StationDisplayUnit.h"

using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;

using namespace HamJet::Models::SystemModels::AVX3;


class TestBusStatus : public testing::Test
{
public:
    TestBusStatus() :
        _GetAddressesFunction( &GetRecordedAddresses ),
        _FindNodeFunction( &FindNode )
    {
    }

    void TearDown()
    {
        // This is a ReferenceVector to things on the stack of each test.
        // So clear here to avoid using dangling pointers.
        _presentUnits.Clear();
    }

    static uint8_t GetRecordedAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        HamJet::Comms::Network::NetworkPortReference networkPortReference = NetworkStack::NetworkReference( _NetworkPortID );
        uint8_t recordedAddressesCount = 0;
        for ( const auto& iterator : _presentUnits )
        {
            auto& unit = iterator.Item();
            Node* pnode = nullptr;
            for ( uint32_t i = 0; ( pnode = unit.NodeByNumber( i ) ) != nullptr; i++ )
            {
                const NodeNetworkInfo* pnodeNetworkInfo = nullptr;
                for ( uint32_t j = 0; ( pnodeNetworkInfo = pnode->NetworkInfo( j ) ) != nullptr; j++ )
                {
                    if ( ( pnodeNetworkInfo->NetworkID == networkPortReference ) &&
                         ( pnodeNetworkInfo->Assigned() ) &&
                         ( pnodeNetworkInfo->Present ) )
                    {
                        recordedAddresses[recordedAddressesCount++] = pnodeNetworkInfo->Address;
                    }
                }
            }

            if ( recordedAddressesCount >= SystemConstraints::MaximumNodeAddressesPerBus )
            {
                break;
            }
        }

        return recordedAddressesCount;
    }

    static Node* FindNode( Address address, NetworkPortReference network )
    {
        for ( const auto& iterator : _presentUnits )
        {
            auto& unit = iterator.Item();
            Node* pnode = nullptr;
            for ( uint32_t i = 0; ( pnode = unit.NodeByNumber( i ) ) != nullptr; i++ )
            {
                const NodeNetworkInfo* pnodeNetworkInfo = nullptr;
                for ( uint32_t j = 0; ( pnodeNetworkInfo = pnode->NetworkInfo( j ) ) != nullptr; j++ )
                {
                    if ( ( pnodeNetworkInfo->Address == address ) &&
                         ( pnodeNetworkInfo->NetworkID == network ) )
                    {
                        return pnode;
                    }
                }
            }
        }
        return nullptr;
    }

    static SystemContext GetSystemContext( UnitType unitType, HJTypes::GUID28 unitGUID )
    {
        // Mock the context only for the units used in the test
        switch ( unitType )
        {
        case HamJet::Types::AVX3Types::UnitType::SDU:
            return SystemContext::ControlStation0;
        case HamJet::Types::AVX3Types::UnitType::JCU:
            return SystemContext::PortOuter;
        default:
            return SystemContext::None;
        }
    }

protected:
    void PopulateAndAddUnit( JetControlUnit& unit, HJTypes::GUID28 unitGUID, Address address, OperatingCondition operatingCondition )
    {
        AddUnit( unit, unitGUID );
        HamJet::Comms::Network::NetworkPortReference networkPortReference = NetworkStack::NetworkReference( _NetworkPortID );
        PopulateNode( unit.ControlNodeA(), networkPortReference, address, operatingCondition );
    }

    void PopulateAndAddUnit( SupportToolUnit& unit, HJTypes::GUID28 unitGUID, Address address, OperatingCondition operatingCondition )
    {
        AddUnit( unit, unitGUID );
        HamJet::Comms::Network::NetworkPortReference networkPortReference = NetworkStack::NetworkReference( _NetworkPortID );
        PopulateNode( unit.ExternalSupportNode(), networkPortReference, address, operatingCondition );
    }

    void PopulateAndAddUnit( StationDisplayUnit& unit, HJTypes::GUID28 unitGUID,
                             Address addressConsoleA, Address addressAPI, Address addressDisplay,
                             OperatingCondition operatingCondition )
    {
        AddUnit( unit, unitGUID );
        HamJet::Comms::Network::NetworkPortReference networkPortReference = NetworkStack::NetworkReference( _NetworkPortID );
        PopulateNode( unit.ConsoleNodeA(), networkPortReference, addressConsoleA, operatingCondition );
        PopulateNode( unit.APINode(), networkPortReference, addressAPI, operatingCondition );
        PopulateNode( unit.DisplayNode(), networkPortReference, addressDisplay, operatingCondition );

        // Note that the Support Node is optional, so part of the test is that this doesn't flag any failures!
    }

    void AddUnit( Unit& unit, HJTypes::GUID28 unitGUID )
    {
        unit.SetUnitGUID( unitGUID );
        _presentUnits.Add( unit );
    }

    void PopulateNode( Node& node, HamJet::Comms::Network::NetworkPortReference networkPortReference,
                       Address address, OperatingCondition operatingCondition )
    {
        node.UpdateNetwork( 0, networkPortReference, address, true );
        node.SetOperatingCondition( operatingCondition );
    }

    static ReferenceVector<Unit, 100> _presentUnits;
    static const HamJet::Comms::Network::NetworkPortID _NetworkPortID = HamJet::Comms::Network::NetworkPortID(0);

    const BusStatus::GetAddressesFunction _GetAddressesFunction;
    const BusStatus::FindNodeFunction _FindNodeFunction;
    const bool _IsDualNetwork = false;
};

ReferenceVector<Unit, 100> TestBusStatus::_presentUnits;

TEST_F( TestBusStatus, TestAllCorrect )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
        { AVX3Types::UnitType::JCU, 200, SystemContext::PortOuter },
    };

    JetControlUnit jcu100;
    JetControlUnit jcu200;
    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );
    PopulateAndAddUnit( jcu200, 200, static_cast<Address>( 20 ), OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    EXPECT_EQ( 0, status.NotOKUnitCount() );
}

TEST_F( TestBusStatus, TestSTUIsIgnored )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
        { AVX3Types::UnitType::JCU, 200, SystemContext::PortOuter },
    };

    JetControlUnit jcu100;
    JetControlUnit jcu200;
    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );
    PopulateAndAddUnit( jcu200, 200, static_cast<Address>( 20 ), OperatingCondition::FullyOperational );

    SupportToolUnit stu;
    PopulateAndAddUnit( stu, 0x07FFFFFF, static_cast<Address>( 100 ), OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    EXPECT_EQ( 0, status.NotOKUnitCount() );
}


TEST_F( TestBusStatus, TestMissingUnit )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
        { AVX3Types::UnitType::JCU, 200, SystemContext::PortOuter },
    };

    JetControlUnit jcu100;
    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_TRUE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 1, status.NotOKUnitCount() );
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::JCU, unit.UnitType );
        EXPECT_EQ( 200, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::PortOuter, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::Missing, unit.Status );
    }
}

TEST_F( TestBusStatus, TestNotOperational )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
        { AVX3Types::UnitType::JCU, 200, SystemContext::PortOuter },
    };

    JetControlUnit jcu100;
    JetControlUnit jcu200;
    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::NonParticipating );
    PopulateAndAddUnit( jcu200, 200, static_cast<Address>( 20 ), OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_TRUE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 1, status.NotOKUnitCount() );
    {
         AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::JCU, unit.UnitType );
        EXPECT_EQ( 100, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::PortOuter, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::NotOK, unit.Status );
    }
}

TEST_F( TestBusStatus, TestNonParticipatingBecauseStopped )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
        { AVX3Types::UnitType::JCU, 200, SystemContext::PortOuter },
    };

    JetControlUnit jcu100;
    JetControlUnit jcu200;
    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::NonParticipating );
    PopulateAndAddUnit( jcu200, 200, static_cast<Address>( 20 ), OperatingCondition::FullyOperational );

    // If jcu100 is NonParticipating because it's stopped, we don't expect it to be Operational
    jcu100.ControlNodeA().SetIsStopped( true );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 0, status.NotOKUnitCount() );
}

TEST_F( TestBusStatus, TestUnexpected )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
        { AVX3Types::UnitType::JCU, 200, SystemContext::PortOuter },
    };


    JetControlUnit jcu100;
    JetControlUnit jcu200;
    JetControlUnit jcu300;

    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );
    PopulateAndAddUnit( jcu200, 200, static_cast<Address>( 20 ), OperatingCondition::FullyOperational );
    PopulateAndAddUnit( jcu300, 300, static_cast<Address>( 30 ), OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_TRUE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 1, status.NotOKUnitCount() );
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::JCU, unit.UnitType );
        EXPECT_EQ( 300, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::PortOuter, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::Unexpected, unit.Status );
    }
}

TEST_F( TestBusStatus, TestUnexpectedThatIsThenRemoved )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
        { AVX3Types::UnitType::JCU, 200, SystemContext::PortOuter },
    };


    JetControlUnit jcu100;
    JetControlUnit jcu200;
    JetControlUnit jcu300;

    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );
    PopulateAndAddUnit( jcu200, 200, static_cast<Address>( 20 ), OperatingCondition::FullyOperational );
    PopulateAndAddUnit( jcu300, 300, static_cast<Address>( 30 ), OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_TRUE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 1, status.NotOKUnitCount() );
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::JCU, unit.UnitType );
        EXPECT_EQ( 300, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::PortOuter, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::Unexpected, unit.Status );
    }

    jcu300.ControlNodeA().ExpireNetwork( 0 );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 0, status.NotOKUnitCount() );
}

TEST_F( TestBusStatus, TestReplacement )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
        { AVX3Types::UnitType::JCU, 200, SystemContext::PortOuter },
    };


    JetControlUnit jcu100;
    JetControlUnit jcu300;

    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );
    PopulateAndAddUnit( jcu300, 300, static_cast<Address>( 30 ), OperatingCondition::NonParticipating );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_TRUE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_TRUE( status.UnexpectedUnitsSeen() );

    // Note that the ordering here is arbitrary
    ASSERT_EQ( 2, status.NotOKUnitCount() );
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::JCU, unit.UnitType );
        EXPECT_EQ( 300, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::PortOuter, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::Unexpected, unit.Status );
    }
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 1 );
        EXPECT_EQ( AVX3Types::UnitType::JCU, unit.UnitType );
        EXPECT_EQ( 200, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::PortOuter, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::Missing, unit.Status );
    }
}


TEST_F( TestBusStatus, TestMultiNodeUnitAllCorrect )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::SDU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::SDU, 100, SystemContext::ControlStation0 },
    };


    StationDisplayUnit sdu100;

    PopulateAndAddUnit( sdu100, 100, static_cast<Address>( 10 ),
                        static_cast<Address>( 11 ), static_cast<Address>( 12 ),
                        OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::Cross0 );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 0, status.NotOKUnitCount() );
}

TEST_F( TestBusStatus, TestMissingMultiNodeUnit )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::SDU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::SDU, 100, SystemContext::ControlStation1 },
    };

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::Cross0 );
    status.Update();

    EXPECT_TRUE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 1, status.NotOKUnitCount() );
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::SDU, unit.UnitType );
        EXPECT_EQ( 100, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::Cross0, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::Missing, unit.Status );
    }
}

TEST_F( TestBusStatus, TestMissingNodeFromMultiNodeUnit )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::SDU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::SDU, 100, SystemContext::ControlStation2 },
    };

    StationDisplayUnit sdu100;

    // Missing Display, NonParticipating API
    AddUnit( sdu100, 100 );
    HamJet::Comms::Network::NetworkPortReference networkPortReference = NetworkStack::NetworkReference( _NetworkPortID );
    PopulateNode( sdu100.ConsoleNodeA(), networkPortReference, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );
    PopulateNode( sdu100.APINode(), networkPortReference, static_cast<Address>( 11 ), OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::Cross1 );
    status.Update();

    // Even though there is a Missing Node, the whole unit isn't Missing, it's just NotOK
    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_TRUE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 1, status.NotOKUnitCount() );
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::SDU, unit.UnitType );
        EXPECT_EQ( 100, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::Cross1, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::NotOK, unit.Status );
    }
}

TEST_F( TestBusStatus, TestMissingAndNotParticipatingMultiNodeUnit )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::SDU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::SDU, 100, SystemContext::ControlStation0 },
    };

    StationDisplayUnit sdu100;

    // Missing Display, NonParticipating API
    AddUnit( sdu100, 100 );
    HamJet::Comms::Network::NetworkPortReference networkPortReference = NetworkStack::NetworkReference( _NetworkPortID );
    PopulateNode( sdu100.ConsoleNodeA(), networkPortReference, static_cast<Address>( 10 ), OperatingCondition::NonParticipating );
    PopulateNode( sdu100.APINode(), networkPortReference, static_cast<Address>( 11 ), OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::Ring );
    status.Update();

    // Even though there is a Missing Node, the whole unit isn't Missing, it's just NotOK
    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_TRUE( status.ExpectedNodesMissing() );
    EXPECT_TRUE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 1, status.NotOKUnitCount() );
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::SDU, unit.UnitType );
        EXPECT_EQ( 100, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::Ring, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::NotOK, unit.Status );
    }
}

TEST_F( TestBusStatus, TestUnexpectedType )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
    };

    JetControlUnit jcu100;
    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );

    StationDisplayUnit sdu100;

    PopulateAndAddUnit( sdu100, 100, static_cast<Address>( 10 ),
                        static_cast<Address>( 11 ), static_cast<Address>( 12 ),
                        OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 1, status.NotOKUnitCount() );
    {
        AVX3Protocol::UnitStatus& unit = status.NotOKUnitStatus( 0 );
        EXPECT_EQ( AVX3Types::UnitType::SDU, unit.UnitType );
        EXPECT_EQ( 100, unit.UnitGUID );
        EXPECT_EQ( NetworkContext::PortOuter, unit.NetworkContext );
        EXPECT_EQ( AVX3Types::UnitStatus::UnexpectedType, unit.Status );
    }
}

TEST_F( TestBusStatus, TestAllowedType )
{
    const FixedSizeArray<UnitType, 1> ExpectedUnitTypes
    {
        UnitType::JCU
    };
    const FixedSizeArray<UnitType, 1> AllowedUnitTypes
    {
        UnitType::SDU
    };
    BusStatus status( _GetAddressesFunction, _FindNodeFunction, _NetworkPortID, ExpectedUnitTypes, _IsDualNetwork, &AllowedUnitTypes );

    BusStatus::ExpectedUnit expectedUnits[]
    {
        { AVX3Types::UnitType::JCU, 100, SystemContext::PortOuter },
    };

    JetControlUnit jcu100;
    PopulateAndAddUnit( jcu100, 100, static_cast<Address>( 10 ), OperatingCondition::FullyOperational );

    StationDisplayUnit sdu100;

    PopulateAndAddUnit( sdu100, 100, static_cast<Address>( 10 ),
                        static_cast<Address>( 11 ), static_cast<Address>( 12 ),
                        OperatingCondition::FullyOperational );

    status.Configure( expectedUnits, NUM_ELEMS( expectedUnits ), NetworkContext::PortOuter );
    status.Update();

    EXPECT_FALSE( status.ExpectedUnitsMissing() );
    EXPECT_FALSE( status.ExpectedNodesMissing() );
    EXPECT_FALSE( status.ExpectedNodesNotOperational() );
    EXPECT_FALSE( status.UnexpectedUnitsSeen() );

    ASSERT_EQ( 0, status.NotOKUnitCount() );
}
