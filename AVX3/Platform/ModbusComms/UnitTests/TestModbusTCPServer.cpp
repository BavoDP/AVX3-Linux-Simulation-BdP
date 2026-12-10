///
/// Test the ModbusTCPServer class.
///

// Includes

#include <map>
#include <stdint.h>
#include <type_traits>
#include <vector>
#include "Dummies/MockDataItems.h"
#include "Dummies/MockModbusSystemModels.h"
#include "Dummies/MockRemoteModbusClient.h"
#include "gtest/gtest.h"
#include "gtest/gtest-typed-test.h"
#include "gtest/internal/gtest-type-util.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJInternetComms/Dummies/ServerSideMockTCPService.h"
#include "HJInternetComms/FixedSizeTCPServer.h"
#include "HJInternetComms/TCPSocket.h"
#include "HJTypes/Types.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/ExceptionCode.h"
#include "ModbusComms/FunctionCode.h"
#include "ModbusComms/ModbusTCPServer.h"
#include "ModbusComms/PrimaryTable.h"
#include "ModbusComms/Protocol.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms::Modbus;
using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Data::Utilities;

namespace
{
    // Arbitrary limit for the number of clients that can connect to a TCP Server in these tests
    static constexpr uint32_t MaximumClientCount = 5;

    // Group together the Modbus TCP Server and the raw TCP Server lifetimes,
    // so that construction and destruction happen cleanly and in the right order.
    // PENDING: This technique could be used in production code as well,
    // but we don't yet know exactly how that will look yet.
    struct FixedSizeModbusTCPServer
    {
        FixedSizeModbusTCPServer( TCPSocket::PortNumber port, ModbusTCPServer::AddressSpaceConfiguration addressSpace ) :
            _tcpServer( port ),
            _modbus( _tcpServer, addressSpace )
        {}

        ModbusTCPServer& Get() { return _modbus; }

    private:
        FixedSizeTCPServer<MaximumClientCount> _tcpServer;
        ModbusTCPServer _modbus;
    };

    // Conveniently create remote sockets for clients based on their instance on a "default" subnet:
    const IPv4Address Subnet{ 192, 168, 1, 0 };

    TCPSocket ClientSocket( uint8_t instance )
    {
        auto ip = Subnet;
        ip.Address3 = instance;

        // Create an arbitrary remote socket port:
        TCPSocket::PortNumber port = 4000 + instance;
        return { ip, port };
    }

    class ModbusTCPTestFixture : public testing::Test
    {
    public:
        FixedSizeModbusTCPServer CreateServer( ModbusTCPServer::AddressSpaceConfiguration addressSpace )
        {
            return { _ModbusServerPort, addressSpace };
        }

        template<typename RegisterT = uint16_t>
        MockRemoteModbusClient<RegisterT> CreateRemoteClient( const ClientSide::MockSystemModel<RegisterT>& model,
                                                        TCPSocket socket, uint16_t maximumRequestGap = 0 )
        {
            MockRemoteModbusClient<RegisterT> client( socket, model, maximumRequestGap );
            (void)_tcpService.TryAcceptClient( socket, _ModbusServerPort );
            // We don't bother calling CleanUpNotAcceptedClients if a connection isn't accepted.
            // We allow the client to continue to exist so that the test can assert that it has connected.
            // None of the tests here attempt to re-try a failed connection.
            // All connections are cleaned up at the end of every test, due to the TCPService being destroyed.
            return client;
        }

    private:
        static constexpr TCPSocket::PortNumber _ModbusServerPort = 502;

        // The Mock TCP service and client(s) will be created and destroyed automatically for each test
        ServerSideMockTCPService _tcpService;
    };

    class TestBasicConnection : public ModbusTCPTestFixture
    {
    };
}

// Basic tests:
namespace TestModbusTCPServer
{
    // Test at construction all items have Status NeverUpdated and LastUpdated 0
    TEST_F( TestBasicConnection, TestInitialStatus )
    {
        ASSERT_TRUE( true );

        auto server = CreateServer( ModbusTCPServer::AddressSpaceConfiguration::Sparse );
        ServerSide::MockSystemModel<uint16_t> model;
        model.SetServer( server.Get() );

        EXPECT_EQ( DefaultDiscreteInputCount, model.DiscreteInputs.size() );
        for ( auto& discreteInput : model.DiscreteInputs )
        {
            EXPECT_EQ( discreteInput.Value(), false );
        }

        EXPECT_EQ( DefaultCoilCount, model.Coils.size() );
        for ( auto& coil : model.Coils )
        {
            EXPECT_EQ( coil.Value(), false );
        }

        EXPECT_EQ( DefaultHoldingRegisterCount, model.HoldingRegisters.size() );
        for ( auto& holdingReg : model.HoldingRegisters )
        {
            EXPECT_EQ( holdingReg.Value(), 0 );
        }

        EXPECT_EQ( DefaultInputRegisterCount, model.InputRegisters.size() );
        for ( auto& inputReg : model.InputRegisters )
        {
            EXPECT_EQ( inputReg.Value(), 0 );
        }
    }

    /// Test that we can connect a client (at all).
    /// More thorough testing of the TCPServer aspect is covered by
    /// dedicated tests in HJInternetComms.
    TEST_F( TestBasicConnection, TestConnectClient )
    {
        auto server = CreateServer( ModbusTCPServer::AddressSpaceConfiguration::Sparse );
        ServerSide::MockSystemModel<uint16_t> model;
        model.SetServer( server.Get() );

        auto client = CreateRemoteClient<uint16_t>( {}, ClientSocket( 0 ) );
        EXPECT_TRUE( client.IsConnected() );
        EXPECT_EQ( 1, server.Get().ConnectedClientCount() );
    }
}

// More extensive test fixtures:
namespace
{
    template<FunctionCode F>
    class EmptyTestFixture : public ModbusTCPTestFixture
    {
    public:
        static constexpr FunctionCode Function = F;
        FixedSizeModbusTCPServer Server = CreateServer( ModbusTCPServer::AddressSpaceConfiguration::Sparse );
        MockRemoteModbusClient<uint16_t> Client = CreateRemoteClient<uint16_t>( {}, ClientSocket( 0 ) );
    };

    /// Each of these test fixtures uses a common pattern: A Model with only a single table
    ///
    template<FunctionCode F, typename ServerR = uint16_t, typename ClientR=ServerR>
    class SingleTableTestFixture : public ModbusTCPTestFixture
    {
    public:
        static constexpr FunctionCode Function = F;
        // Throwing an exception at compile time results in a compiler error, so this will detect improper FunctionCodes.
        static constexpr PrimaryTable Table = TargetTable( F ).value();

        static constexpr bool IsDiscrete = ( ( Table == PrimaryTable::Coil ) ||
                                             ( Table == PrimaryTable::DiscreteInput ) );

        static constexpr uint16_t MaximumRequestQuantity = Request::MaximumRequestQuantity( F );
        // We want a good number of items so that test cases that involve multiple consecutive requests actually are exercised.
        // This sets a minumum bound on the RequestCountToCoverEntireModel
        static constexpr uint32_t ModelSizeFactor = 2;

        // Test fixtures that use a 16-bit client and a 32-bit server need some extra tweaks to align the addresses.
        static constexpr bool FixtureIs32BitVia16Bit =
            std::is_same_v<ClientR, uint16_t>&&
            std::is_same_v<ServerR, uint32_t>;

        template<typename R>
        struct Config
        {
            using ValueT = std::conditional_t<IsDiscrete, bool, R>;
            static constexpr uint16_t LocationCount = RequiredLocationCount<ValueT>();
            static constexpr auto GapValue = ( IsDiscrete ) ? DiscreteGapFiller : RegisterGapFiller<R>;

            // For Read/Write Registers the Maximum Quantities are 125/123.
            // For a 16-bit Model, this means that there will be 250/246 items able to be read/written in two requests.
            // For 32-bit Models, there will be 125/123 32-bit items, covering the same number of addresses.
            // Because this is an odd number of items, each request can only target 62.5/61.5 Items.
            // A Client that has a 32-bit model will round down to 62/61 items per transaction, so we need to limit the ItemCount
            // to 124/122 so that it can cover the whole model in 2 requests.
            // However a Client that has a 16-bit model is able to request the extra "half" an item per Request,
            // so in these cases we need to ensure we don't round down the item count.
            // In both cases the MaximumItemsInSingle Request will be rounded:
            static constexpr uint16_t MaximumItemsInSingleRequest = MaximumRequestQuantity / RequiredLocationCount<ValueT>();
            // Rounded up if the Client is uint16_t and the server is uin32_t:
            static constexpr bool RoundUp = FixtureIs32BitVia16Bit && ( MaximumRequestQuantity % RequiredLocationCount<ValueT>() ) != 0;
            static constexpr uint16_t ItemCount = ModelSizeFactor * MaximumItemsInSingleRequest + static_cast<uint16_t>( RoundUp );
            static constexpr uint32_t RequestCountToCoverEntireModel = ( ItemCount / MaximumItemsInSingleRequest ) + static_cast<uint16_t>( RoundUp );
        };

        using ServerConfig = Config<ServerR>;
        using ClientConfig = Config<ClientR>;

        SingleTableTestFixture() :
            Server( CreateServer( ModbusTCPServer::AddressSpaceConfiguration::Sparse ) ),
            Model( Table, ServerConfig::ItemCount ),
            Client( CreateRemoteClient<ClientR>( { Table, ClientConfig::ItemCount }, ClientSocket( 0 ) ) )
        {
            Model.SetServer( Server.Get() );
            Model.PopulateWithMockData( Table );
        }

        void RemoveAllDataItemsFromServer()
        {
            Server.Get().ClearDataItems();
            Model = { Table, 0 };
            Model.SetServer( Server.Get() );
        }

        void AddExtraItemToClientOnly()
        {
            const auto& clientItems = ClientDataItems();
            const auto lastAddress = LastAddressOnClient();
            Client.Model.AddDataItem( Table, ( lastAddress != InvalidDataItemAddress ) ? lastAddress + 1  : 0 );
            Client.SynchroniseToModel();
        }

        /// Gaps are created on a server by defining a count of contiguous data items, and a count of gaps.
        /// For example, starting with a fully populated server:
        /// 5 contiguous items with a gap of 10 means 0, 1, 2, 3, 4 are left populated,
        /// but 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 are removed, with the pattern repeating from 15.
        /// However, we never remove the last item on the server, to avoid creating a trailing gap and reducing the total span of the model.
        static bool IsGapOnServer( const DataItem& item, uint32_t contiguousCount, uint32_t gapCount, DataItemAddress lastAddressOnServer )
        {
            auto addressOnServer = item.Address();
            if constexpr ( FixtureIs32BitVia16Bit )
            {
                // Allow common tests to work properly even though the client data item may be located halfway through a server item.
                addressOnServer = ( addressOnServer / 2 ) * 2;
            }

            const auto contiguousAddressCount = contiguousCount * ServerConfig::LocationCount;
            auto gapAddressCount = gapCount * ServerConfig::LocationCount;

            const auto period = contiguousAddressCount + gapAddressCount;
            return ( addressOnServer != lastAddressOnServer ) && ( addressOnServer % period ) >= contiguousAddressCount;
        }

        DataItemAddress LastAddressOnServer()
        {
            auto& items = ServerDataItems();
            return items.empty() ? InvalidDataItemAddress : items.back().Address();
        }

        DataItemAddress LastAddressOnClient()
        {
            auto& items = ClientDataItems();
            return items.empty() ? InvalidDataItemAddress : items.back().Address();
        }

        // Remove items from the table on the Server, but not the client, to create a "gappy" Server model.
        void CreateGapsInServerDataItems( uint32_t contiguousCount, uint32_t gapCount )
        {
            Server.Get().ClearDataItems();
            auto& items = ServerDataItems();
            DataItemAddress last = LastAddressOnServer();
            std::erase_if( items, [=]( const auto& item ) { return IsGapOnServer( item, contiguousCount, gapCount, last ); } );
            Model.SetServer( Server.Get() );
        }

        auto& ServerDataItems()
        {
            return Model.DataItems<Table>();
        }

        // Get the value from the server, but in terms of the client's register type.
        ClientConfig::ValueT ServerDataValue( DataItemAddress address ) const
        {
            if constexpr ( FixtureIs32BitVia16Bit )
            {
                // Allow common tests that compare server and client data values to work properly even though the register types are different.
                if ( address % 2 == 0 )
                {
                    return Model.GetDataItemLocationValue<Table>( address, 0 );
                }
                else
                {
                    return Model.GetDataItemLocationValue<Table>( address - 1, 1 );
                }
            }
            else
            {
                return Model.GetDataItemValue<Table>( address );
            }
        }

        const auto& ClientDataItems() const
        {
            return Client.Model.DataItems<Table>();
        }

        void InvertClientDataValue( DataItemAddress address )
            requires ( Table == PrimaryTable::Coil )
        {
            // Make it the inverse of what's currently on the server, to force a mismatch
            auto value = Model.GetCoilValue( address );
            // Use the logical NOT to invert the bool value
            Client.Model.WriteCoil( address, !value );
        }

        void InvertClientDataValue( DataItemAddress address )
            requires ( Table == PrimaryTable::HoldingRegister )
        {
            // Make it the inverse of what's currently on the server, to force a mismatch
            auto value = Model.GetHoldingRegisterValue( address );
            if constexpr ( std::is_same_v<ClientR, bool> )
            {
                // Use the logical NOT to invert the bool value
                Client.Model.WriteHoldingRegister( address, !value );
            }
            else
            {
                // Use the bitwise NOT to invert the register value
                Client.Model.WriteHoldingRegister( address, ~value );
            }
        }

        void InvertAllClientDataValues()
        {
            Client.Model.PopulateWithMockData( Table );
            for ( auto& item : ClientDataItems() )
            {
                InvertClientDataValue( item.Address() );
            }
        }

        DataItemAddress ClientLastAddress() const { return ClientDataItems().back().Address(); }

        FixedSizeModbusTCPServer Server;
        ServerSide::MockSystemModel<ServerR> Model;
        MockRemoteModbusClient<ClientR> Client;
    };
}

// Test Fixtures for templated tests.
// The contents of the tests for each Function Code within a set (Read/Write/Unsupported) are effectively identical.
// Any differences have been abstracted away by the above test fixture templates, and we can use Google Test's "typed tests"
// feature so that we can write a single test function for each scenario and then apply it to each of the Function Codes.
// This saves a lot of duplication for these tests, and it is still possible to write specific tests if needed using the usual TEST_F syntax.
//
// Intellisense does struggle with this technique, but this can be mitigated by temporarily converting a specific test to use the fixture directly,
// by replacing TYPED_TEST with TEST_F, and the typed test case name (e.g. TestRead) with the desired fixture name (e.g. ReadCoils).
// E.G.: TYPED_TEST( TestRead, TestReadFirst )
// becomes:
// TEST_F( ReadCoils, TestReadFirst )
//
// These are here, in the global namespace, because it makes the displayed test names shorter.

// A helper function object to generate nicer Test suite names, for tests using the templated fixtures.
// All templated test fixtures should create a static name field that is unique, which will become part of the name of the test.
struct TestFixtureName
{
    template <typename T>
    static std::string GetName( int index )
    {
        // The Visual Studio Test Explorer gets confused if the name doesn't start with an index:
        return std::to_string( index ) + "_" + T::Name;
    }
};

/// Test cases and descriptions taken from Conformance Test Specification for Modbus TCP
/// Version 3.0
/// https://www.modbus.org/file/secure/tcpconformancetestspecv3.0.pdf
/// and then edited to consolidate/de-duplicate.
///
/// For nice display in the Test Explorer, the Test Fixtures are defined at file scope,
/// and the test cases are defined in the TestModbusTCPServer namespace.
/// This is a bit awkward, but the result is:
/// TestModbusTCPServer
///    - TestRead/0_ReadCoils
///        - TestReadFirst<ReadCoils>
/// ...
/// Putting the fixtures in the namespace results in TestReadFirst<TestModbusTCPServer::ReadCoils> instead.
/// Not having a namespace means that each of these test cases sit alongside the ADUMaker/ModbusTCPClient tests rather
/// than being grouped as belonging to the set of Modbus TCP Server tests.

/// Read Function Codes:

/// Function Code 1, Read Coils
///
class ReadCoils : public SingleTableTestFixture<FunctionCode::ReadCoils>
{
public:
    static constexpr const auto& Name = "ReadCoils";
};

/// Function Code 2, Read Discrete Inputs
///
class ReadDiscreteInputs : public SingleTableTestFixture<FunctionCode::ReadDiscreteInputs>
{
public:
    static constexpr const auto& Name = "ReadDiscreteInputs";
};

/// Function Code 3, Read Multiple Holding Registers
///
class ReadHoldingRegisters : public SingleTableTestFixture<FunctionCode::ReadHoldingRegisters>
{
public:
    static constexpr const auto& Name = "ReadHoldingRegisters";
};

class ReadHoldingRegisters1Bit : public SingleTableTestFixture<FunctionCode::ReadHoldingRegisters, bool>
{
public:
    static constexpr const auto& Name = "ReadHoldingRegisters1Bit";
};

class ReadHoldingRegisters8Bit : public SingleTableTestFixture<FunctionCode::ReadHoldingRegisters, uint8_t>
{
public:
    static constexpr const auto& Name = "ReadHoldingRegisters8Bit";
};

class ReadHoldingRegisters32Bit : public SingleTableTestFixture<FunctionCode::ReadHoldingRegisters, uint32_t>
{
public:
    static constexpr const auto& Name = "ReadHoldingRegisters32Bit";
};

class ReadHoldingRegisters32BitVia16Bit : public SingleTableTestFixture<FunctionCode::ReadHoldingRegisters, uint32_t, uint16_t>
{
public:
    static constexpr const auto& Name = "ReadHoldingRegisters32BitVia16Bit";
};

/// Function Code 4, Read Input Registers
///
class ReadInputRegisters : public SingleTableTestFixture<FunctionCode::ReadInputRegisters>
{
public:
    static constexpr const auto& Name = "ReadInputRegisters";
};

class ReadInputRegisters1Bit : public SingleTableTestFixture<FunctionCode::ReadInputRegisters, bool>
{
public:
    static constexpr const auto& Name = "ReadInputRegisters1Bit";
};

class ReadInputRegisters8Bit : public SingleTableTestFixture<FunctionCode::ReadInputRegisters, uint8_t>
{
public:
    static constexpr const auto& Name = "ReadInputRegisters8Bit";
};

class ReadInputRegisters32Bit : public SingleTableTestFixture<FunctionCode::ReadInputRegisters, uint32_t>
{
public:
    static constexpr const auto& Name = "ReadInputRegisters32Bit";
};

class ReadInputRegisters32BitVia16Bit : public SingleTableTestFixture<FunctionCode::ReadInputRegisters, uint32_t, uint16_t>
{
public:
    static constexpr const auto& Name = "ReadInputRegisters32BitVia16Bit";
};

using TestReadFixtures = ::testing::Types<
    ReadCoils,
    ReadDiscreteInputs,
    ReadHoldingRegisters,
    ReadHoldingRegisters1Bit,
    ReadHoldingRegisters8Bit,
    ReadHoldingRegisters32Bit,
    ReadHoldingRegisters32BitVia16Bit,
    ReadInputRegisters,
    ReadInputRegisters1Bit,
    ReadInputRegisters8Bit,
    ReadInputRegisters32Bit,
    ReadInputRegisters32BitVia16Bit>;

namespace TestModbusTCPServer
{
    /// The supplier provides a list of the supported number of references:
    /// 0x (Coil)
    /// 1x (Discrete Input)
    /// 3x (Input Register)
    /// 4x (Holding Register)
    ///
    /// Unless otherwise noted, the test assumes that the references start with reference no. 1
    /// ( which is specified as 0 in the protocol ).
    /// All valid references should supply valid responses. The DUT should be able to support read requests of:
    /// qty - 1 to qty - 2000 (Coils/Discrete Inputs)
    /// qty - 1 to qty - 125 (Input/Holding Registers)
    /// (unless otherwise noted in the product specification ).
    /// Any request for responses involving a reference outside the valid range should result in the proper exception response.
    ///
    /// The DUT needs to respond positively with data to a valid request for the first reference address,
    /// the last reference address, and the largest supported block of valid reference addresses.
    ///
    /// This Function Code should provide an exception / error message for an invalid request,
    /// which could include either an illegal number of coils or an illegal reference address.
    ///
    /// Pass Criteria : Device responds with the correct number of references to a valid request
    /// and responds with the correct exception code in the event of an invalid request.
    template<typename T>
    class TestRead : public T {};
    TYPED_TEST_CASE( TestRead, TestReadFixtures, TestFixtureName );

    TYPED_TEST( TestRead, TestReadFirst )
    {
        ASSERT_TRUE( Client.IsConnected() );

        bool success = Client.SendSingleRequest( Function, 0, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        const auto& item = ClientDataItems().front();
        const auto clientValue = item.Value();
        const auto serverValue = ServerDataValue( item.Address() );
        EXPECT_EQ( clientValue, serverValue );
        EXPECT_EQ( item.Status(), DataItemStatus::OK );
    }

    TYPED_TEST( TestRead, TestReadLast )
    {
        ASSERT_TRUE( Client.IsConnected() );

        bool success = Client.SendSingleRequest( Function, ClientLastAddress(), ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        const auto& item = ClientDataItems().back();
        EXPECT_EQ( item.Value(), ServerDataValue( item.Address() ) );
        EXPECT_EQ( item.Status(), DataItemStatus::OK );
    }

    TYPED_TEST( TestRead, TestReadEntireModel )
    {
        ASSERT_TRUE( Client.IsConnected() );
        bool success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        for ( const auto& item : ClientDataItems() )
        {
            ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) );
            ASSERT_EQ( item.Status(), DataItemStatus::OK );
        }
    }

    TYPED_TEST( TestRead, TestReadMaximumQuantity )
    {
        ASSERT_TRUE( Client.IsConnected() );

        bool success = Client.SendSingleRequest( Function, 0, MaximumRequestQuantity );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        uint16_t i = 0;
        for ( const auto& item : ClientDataItems() )
        {
            if ( i++ < ClientConfig::MaximumItemsInSingleRequest )
            {
                ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::OK );
            }
            else
            {
                ASSERT_EQ( item.Status(), DataItemStatus::NeverUpdated );
            }
        }
    }

    TYPED_TEST( TestRead, TestReadInvalidAddress )
    {
        ASSERT_TRUE( Client.IsConnected() );

        // Configure the Client to request an Address the Server doesn't provide:
        AddExtraItemToClientOnly();

        bool success = Client.SendSingleRequest( Function, ClientLastAddress(), ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalDataAddress ) );

        const auto& item = ClientDataItems().back();
        EXPECT_EQ( item.Status(), DataItemStatus::NeverUpdated );
    }

    TYPED_TEST( TestRead, TestReadFromEmptyServer )
    {
        // This time, create an empty model:
        RemoveAllDataItemsFromServer();

        bool success = Client.SendSingleRequest( Function, 0, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalDataAddress ) );

        const auto& item = ClientDataItems().front();
        EXPECT_EQ( item.Status(), DataItemStatus::NeverUpdated );
    }

    TYPED_TEST( TestRead, TestReadQuantityZero )
    {
        ASSERT_TRUE( Client.IsConnected() );

        // Try and request zero items (the Mock TCP Client deliberately allows the test to try this):
        bool success = Client.SendSingleRequest( Function, 0, 0 );
        ASSERT_TRUE( success );

        // The server should see the invalid request and reply with an Exception:
        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalDataValue, Client.LastException );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalDataValue ) );

        for ( const auto& item : ClientDataItems() )
        {
            ASSERT_EQ( item.Status(), DataItemStatus::NeverUpdated );
        }
    }

    TYPED_TEST( TestRead, TestReadQuantityTooLarge )
    {
        ASSERT_TRUE( Client.IsConnected() );

        const uint16_t maximumNumberForSingleRequest = MaximumRequestQuantity;

        // Try and request one more than we are allowed (the Mock TCP Client deliberately allows the test to try this):
        const auto tooLargeRequest = maximumNumberForSingleRequest + 1;
        bool success = Client.SendSingleRequest( Function, 0, tooLargeRequest );
        ASSERT_TRUE( success );

        // The server should see the invalid request and reply with an Exception:
        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalDataValue, Client.LastException );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalDataValue ) );

        for ( const auto& item : ClientDataItems() )
        {
            ASSERT_EQ( item.Status(), DataItemStatus::NeverUpdated );
        }
    }

    /// Additional tests for Reading a Model with gaps.
    /// The expected results depending on the specific nature of the gaps and AddressSpaceConfiguration of the server.
    template<typename T>
    class TestReadGaps : public T {};
    TYPED_TEST_CASE( TestReadGaps, TestReadFixtures, TestFixtureName );

    TYPED_TEST( TestReadGaps, TestReadSparseModel )
    {
        // We expect reads that hit any gaps to fail, even if there are valid DataItems covered.
        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Sparse );

        // Create a model where there are a small number of contiguous items, surrounded by large gaps.
        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 50;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Limit the number of items requested at once to 5.
        const uint32_t RequestedItemCount = 5;
        constexpr uint32_t RequestedAddressCount = RequestedItemCount * ServerConfig::LocationCount;

        DataItemAddress startAddress = 0;
        bool moreToDo = true;
        uint32_t i = 0;
        while ( startAddress < LastAddressOnServer() )
        {
            bool success = Client.SendSingleRequest( Function, startAddress, RequestedAddressCount );
            ASSERT_TRUE( success );

            startAddress += RequestedAddressCount;

            EXPECT_EQ( i + 1, Client.SentReadRequestCount( Table ) );
            EXPECT_EQ( Client.SentReadRequestCount( Table ),
                       Server.Get().ReceivedReadRequestCount( Table ) );
            // We expect only 1 Request to succeed, followed by 10 failures:
            EXPECT_EQ( ( i / 11 ) + 1, Client.ReceivedExpectedADUCount ) << "At: " << i;
            i++;
        }

        // We can also manually target the very last address, which won't be successfully Read
        // by the above due to it being inside a gap:
        // Note that when accessing 32 bit Server via a 16-bit client, this requires writing from the last two DataItems on the client.
        bool success = Client.SendSingleRequest( Function, LastAddressOnServer(), ServerConfig::LocationCount );
        ASSERT_TRUE( success );

        for ( const auto& item : ClientDataItems() )
        {
            if ( IsGapOnServer( item, contiguousCount, gapCount, LastAddressOnServer() ) )
            {
                ASSERT_EQ( item.Status(), DataItemStatus::NeverUpdated );
            }
            else
            {
                ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) ) << "At: " << item.Address();
                ASSERT_EQ( item.Status(), DataItemStatus::OK );
            }
        }
    }

    TYPED_TEST( TestReadGaps, TestReadPermissiveReadsOnlyModel )
    {
        // For this test, the Server Model needs to have gaps that the Client side model attempts to read
        // We expect reads that start and end on fitted items to succeed, even if they span internal gaps (which will be filled with GapFiller).
        // We expect reads that start or end on a gap to fail.
        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::PermissiveReadsOnly );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Test reading starting and ending on fitted items, spanning an internal gap (should succeed)
        constexpr uint32_t RequestedAddressCount = ( contiguousCount + gapCount + 1 ) * ServerConfig::LocationCount;
        bool success = Client.SendSingleRequest( Function, 0, RequestedAddressCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        // Test reading starting on a gap (should fail)
        Client.ClearIndicators();
        const DataItemAddress gapStartAddress = contiguousCount * ServerConfig::LocationCount;
        success = Client.SendSingleRequest( Function, gapStartAddress, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 2, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );
        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );

        // Test reading starting on fitted item but ending on a gap (should fail)
        Client.ClearIndicators();
        const DataItemAddress endsOnGapCount = ( contiguousCount + 1 ) * ServerConfig::LocationCount;
        success = Client.SendSingleRequest( Function, 0, endsOnGapCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 3, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );
        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );

        // Read the entire model - some requests will succeed, others will fail
        Client.ClearIndicators();
        success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        for ( const auto& item : ClientDataItems() )
        {
            if ( item.Status() == DataItemStatus::OK )
            {
                // Items that were successfully read should have correct values
                if ( IsGapOnServer( item, contiguousCount, gapCount, LastAddressOnServer() ) )
                {
                    ASSERT_EQ( item.Value(), ClientConfig::GapValue ) << "at " << item.Address();
                }
                else
                {
                    ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) ) << "at " << item.Address();
                }
            }
            else
            {
                // Items that were part of failed requests remain NeverUpdated
                ASSERT_EQ( item.Status(), DataItemStatus::NeverUpdated );
            }
        }
    }

    TYPED_TEST( TestReadGaps, TestReadPermissiveModel )
    {
        // For Reads, Permissive and PermissiveReadsOnly behave the same, so this test is a copy of TestReadPermissiveReadsOnlyModel.
        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Permissive );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Test reading starting and ending on fitted items, spanning an internal gap (should succeed)
        constexpr uint32_t RequestedAddressCount = ( contiguousCount + gapCount + 1 ) * ServerConfig::LocationCount;
        bool success = Client.SendSingleRequest( Function, 0, RequestedAddressCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        // Test reading starting on a gap (should fail)
        Client.ClearIndicators();
        const DataItemAddress gapStartAddress = contiguousCount * ServerConfig::LocationCount;
        success = Client.SendSingleRequest( Function, gapStartAddress, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 2, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );
        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );

        // Test reading starting on fitted item but ending on a gap (should fail)
        Client.ClearIndicators();
        const DataItemAddress endsOnGapCount = ( contiguousCount + 1 ) * ServerConfig::LocationCount;
        success = Client.SendSingleRequest( Function, 0, endsOnGapCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 3, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );
        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );

        // Read the entire model - some requests will succeed, others will fail
        Client.ClearIndicators();
        success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        for ( const auto& item : ClientDataItems() )
        {
            if ( item.Status() == DataItemStatus::OK )
            {
                // Items that were successfully read should have correct values
                if ( IsGapOnServer( item, contiguousCount, gapCount, LastAddressOnServer() ) )
                {
                    ASSERT_EQ( item.Value(), ClientConfig::GapValue ) << "at " << item.Address();
                }
                else
                {
                    ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) ) << "at " << item.Address();
                }
            }
            else
            {
                // Items that were part of failed requests remain NeverUpdated
                ASSERT_EQ( item.Status(), DataItemStatus::NeverUpdated );
            }
        }
    }

    TYPED_TEST( TestReadGaps, TestReadContiguousModel )
    {
        // For this test, the Server Model needs to have gaps that the Client side model attempts to read
        // We expect all reads to succeed, but for the result for all not fitted items to be the GapFillerValue.
        // We expect reads that overflow the end of the table to fail.
        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Contiguous );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        bool success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.SentReadRequestCount( Table ) );
        EXPECT_EQ( Client.SentReadRequestCount( Table ),
                   Server.Get().ReceivedReadRequestCount( Table ) );
        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        for ( const auto& item : ClientDataItems() )
        {
            if ( IsGapOnServer( item, contiguousCount, gapCount, LastAddressOnServer() ) )
            {
                ASSERT_EQ( item.Value(), ClientConfig::GapValue ) << "at " << item.Address();
            }
            else
            {
                ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) ) << "at " << item.Address();
            }

            ASSERT_EQ( item.Status(), DataItemStatus::OK );
        }
    }
}

/// Write Multiple Function Codes:

/// Function Code 15, Write Multiple Coils
///
class WriteMultipleCoils : public SingleTableTestFixture<FunctionCode::WriteMultipleCoils>
{
public:
    static constexpr const auto& Name = "WriteMultipleCoils";
};

/// Function Code 16, Write Multiple Registers
///
class WriteMultipleHoldingRegisters : public SingleTableTestFixture<FunctionCode::WriteMultipleRegisters>
{
public:
    static constexpr const auto& Name = "WriteMultipleHoldingRegisters";
};

class WriteMultipleHoldingRegisters1Bit : public SingleTableTestFixture<FunctionCode::WriteMultipleRegisters, bool>
{
public:
    static constexpr const auto& Name = "WriteMultipleHoldingRegisters1Bit";
};

class WriteMultipleHoldingRegisters8Bit : public SingleTableTestFixture<FunctionCode::WriteMultipleRegisters, uint8_t>
{
public:
    static constexpr const auto& Name = "WriteMultipleHoldingRegisters8Bit";
};

class WriteMultipleHoldingRegisters32Bit : public SingleTableTestFixture<FunctionCode::WriteMultipleRegisters, uint32_t>
{
public:
    static constexpr const auto& Name = "WriteMultipleHoldingRegisters32Bit";
};

class WriteMultipleHoldingRegisters32BitVia16Bit : public SingleTableTestFixture<FunctionCode::WriteMultipleRegisters, uint32_t, uint16_t>
{
public:
    static constexpr const auto& Name = "WriteMultipleHoldingRegisters32BitVia16Bit";
};

using TestWriteMultipleFixtures = ::testing::Types<
    WriteMultipleCoils,
    WriteMultipleHoldingRegisters,
    WriteMultipleHoldingRegisters1Bit,
    WriteMultipleHoldingRegisters8Bit,
    WriteMultipleHoldingRegisters32Bit,
    WriteMultipleHoldingRegisters32BitVia16Bit
>;

using TestWritePartialFixtures = ::testing::Types<
    WriteMultipleHoldingRegisters32BitVia16Bit
>;

namespace TestModbusTCPServer
{
    /// The supplier provides a list of the supported number of references:
    /// 0x (Coil)
    /// 4x (Holding Register)
    ///
    /// Unless otherwise noted, the test assumes that the references start with reference no. 1
    /// ( which is specified as 0 in the protocol ).
    ///
    /// All valid references should supply valid responses. The DUT should be able to support write requests of:
    /// qty - 1 to qty - 1968 (Coils)
    /// qty - 1 to qty - 123 (Holding Registers)
    /// ( unless otherwise noted in the product specification ).
    /// Any request to write data to a block which includes a reference outside the valid range should result in the correct exception response.
    ///
    /// The DUT needs to respond positively with a valid response to a write to the first reference address,
    /// the last reference address, and the largest supported block of valid reference addresses.
    ///
    /// This Function Code should provide an exception / error message for an invalid request,
    /// which could include either an illegal number of coils/holding registers or an illegal reference address( memory location ).
    ///
    /// Pass Criteria : DUT responds with the correct number of references to a valid write command and
    /// responds with the proper exception code in the event of an invalid command.
    ///
    template<typename T>
    class TestWriteMultiple : public T {};
    TYPED_TEST_CASE( TestWriteMultiple, TestWriteMultipleFixtures, TestFixtureName );

    TYPED_TEST( TestWriteMultiple, TestWriteFirst )
    {
        ASSERT_TRUE( Client.IsConnected() );
        const DataItemAddress address = 0;
        // Make sure we have a mismatch and a pending write:
        {
            InvertClientDataValue( address );
            const auto& item = ClientDataItems().front();
            ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
            EXPECT_EQ( item.Status(), DataItemStatus::WriteNeeded ) << " Last:" << item.LastUpdated() << "Now:" << SystemTick::GetTickCount();

            ASSERT_TRUE( item.WriteNeeded() );
        }

        bool success = Client.SendSingleRequest( Function, address, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        const auto& item = ClientDataItems().front();

        EXPECT_EQ( item.Value(), ServerDataValue( item.Address() ) );
        ASSERT_EQ( item.Status(), DataItemStatus::OK );
        ASSERT_FALSE( item.WriteNeeded() );
    }

    TYPED_TEST( TestWriteMultiple, TestWriteLast )
    {
        ASSERT_TRUE( Client.IsConnected() );
        const DataItemAddress address = ClientLastAddress();
        // Make sure we have a mismatch and a pending write:
        {
            InvertClientDataValue( address );
            const auto& item = ClientDataItems().back();
            ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
            ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
            ASSERT_TRUE( item.WriteNeeded() );
        }

        bool success = Client.SendSingleRequest( Function, address, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        const auto& item = ClientDataItems().back();
        EXPECT_EQ( item.Value(), ServerDataValue( item.Address() ) );
        ASSERT_EQ( item.Status(), DataItemStatus::OK );
        ASSERT_FALSE( item.WriteNeeded() );
    }

    TYPED_TEST( TestWriteMultiple, TestWriteEntireModel )
    {
        ASSERT_TRUE( Client.IsConnected() );
        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        bool success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        for ( const auto& item : ClientDataItems() )
        {
            ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) );
            ASSERT_EQ( item.Status(), DataItemStatus::OK );
        }
    }

    TYPED_TEST( TestWriteMultiple, TestWriteMaximumQuantity )
    {
        ASSERT_TRUE( Client.IsConnected() );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        bool success = Client.SendSingleRequest( Function, 0, MaximumRequestQuantity );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        uint16_t i = 0;
        for ( const auto& item : ClientDataItems() )
        {
            if ( i++ < ClientConfig::MaximumItemsInSingleRequest )
            {
                ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::OK );
            }
            else
            {
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
            }
        }
    }

    TYPED_TEST( TestWriteMultiple, TestWriteInvalidAddress )
    {
        ASSERT_TRUE( Client.IsConnected() );

        // Configure the Client to request an Address the Server doesn't provide:
        AddExtraItemToClientOnly();

        const DataItemAddress address = ClientLastAddress();
        // Make sure we have a mismatch and a pending write:
        {
            InvertClientDataValue( address );
            const auto& item = ClientDataItems().back();
            ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
            ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
            ASSERT_TRUE( item.WriteNeeded() );
        }

        bool success = Client.SendSingleRequest( Function, ClientLastAddress(), ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalDataAddress ) );

        const auto& item = ClientDataItems().back();
        EXPECT_EQ( item.Status(), DataItemStatus::WriteFailed );
    }

    TYPED_TEST( TestWriteMultiple, TestWriteQuantityZero )
    {
        ASSERT_TRUE( Client.IsConnected() );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        // Try and request zero items (the Mock TCP Client deliberately allows the test to try this):
        bool success = Client.SendSingleRequest( Function, 0, 0 );
        ASSERT_TRUE( success );

        // The server should see the invalid request and reply with an Exception:
        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalDataValue, Client.LastException );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalDataValue ) );
    }

    TYPED_TEST( TestWriteMultiple, TestWriteQuantityTooLarge )
    {
        ASSERT_TRUE( Client.IsConnected() );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        // Try and request one more than we are allowed (the Mock TCP Client deliberately allows the test to try this):
        const uint16_t maximumNumberForSingleRequest = MaximumRequestQuantity;
        const auto tooLargeRequest = maximumNumberForSingleRequest + 1;
        bool success = Client.SendSingleRequest( Function, 0, tooLargeRequest );
        ASSERT_TRUE( success );

        // The server should see the invalid request and reply with an Exception:
        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalDataValue, Client.LastException );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalDataValue ) );

        uint16_t i = 0;
        for ( const auto& item : ClientDataItems() )
        {
            if ( i++ < ClientConfig::MaximumItemsInSingleRequest + 1 )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteFailed );
            }
            else
            {
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
            }
        }
    }

    /// Additional tests for Writing to 32-bit DataItems using a 16-bit Client.
    /// In this configuration a Client may attempt to write only one of the two locations at a time.
    template<typename T>
    class TestWritePartial : public T {};
    TYPED_TEST_CASE( TestWritePartial, TestWritePartialFixtures, TestFixtureName );

    TYPED_TEST( TestWritePartial, TestWriteStartOnly )
    {
        // Partial writes are independent of AddressSpaceConfiguration: this isn't a gap in the Model.
        ASSERT_TRUE( Client.IsConnected() );
        const DataItemAddress address = 0;
        // Make sure we have a mismatch and a pending write:
        {
            InvertClientDataValue( address );
            const auto& item = ClientDataItems().front();
            ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
            EXPECT_EQ( item.Status(), DataItemStatus::WriteNeeded ) << " Last:" << item.LastUpdated() << "Now:" << SystemTick::GetTickCount();

            ASSERT_TRUE( item.WriteNeeded() );
        }

        bool success = Client.SendSingleRequest( Function, address, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        const auto& item = ClientDataItems().front();
        EXPECT_EQ( item.Value(), ServerDataValue( item.Address() ) );
        ASSERT_EQ( item.Status(), DataItemStatus::OK );
        ASSERT_FALSE( item.WriteNeeded() );
    }

    TYPED_TEST( TestWritePartial, TestWriteEndOnly )
    {
        // Partial writes are independent of AddressSpaceConfiguration: this isn't a gap in the Model.
        ASSERT_TRUE( Client.IsConnected() );
        const DataItemAddress address = 1;
        // Make sure we have a mismatch and a pending write:
        {
            InvertClientDataValue( address );
            const auto& item = ClientDataItems()[1];
            ASSERT_EQ( item.Address(), address );
            ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
            EXPECT_EQ( item.Status(), DataItemStatus::WriteNeeded ) << " Last:" << item.LastUpdated() << "Now:" << SystemTick::GetTickCount();

            ASSERT_TRUE( item.WriteNeeded() );
        }

        bool success = Client.SendSingleRequest( Function, address, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        const auto& item = ClientDataItems()[1];
        EXPECT_EQ( item.Value(), ServerDataValue( item.Address() ) );
        ASSERT_EQ( item.Status(), DataItemStatus::OK );
        ASSERT_FALSE( item.WriteNeeded() );
    }

    /// Additional tests for Writing a Model with gaps.
    /// The expected results depending on the specific nature of the gaps and AddressSpaceConfiguration of the server.
    template<typename T>
    class TestWriteMultipleGaps : public T {};
    TYPED_TEST_CASE( TestWriteMultipleGaps, TestWriteMultipleFixtures, TestFixtureName );

    TYPED_TEST( TestWriteMultipleGaps, TestWriteSparseModel )
    {
        // For this test, the Server Model needs to have gaps that the Client side model attempts to write.
        // We expect any request with these writes to fail.
        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Sparse );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        bool success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );
        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );
        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Server.Get().ExceptionCount( ExceptionCode::IllegalDataAddress ) );

        for ( const auto& item : ClientDataItems() )
        {
            ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) ) << "at:" << item.Address();
            ASSERT_EQ( item.Status(), DataItemStatus::WriteFailed );
        }

        // Respecting the gaps on the other hand will succeed:
        Client.ClearIndicators();

        uint32_t quantity = ServerConfig::ItemCount * ServerConfig::LocationCount;
        uint32_t contiguousQuantity = contiguousCount * ServerConfig::LocationCount;
        constexpr uint32_t gapPeriod = ( contiguousCount + gapCount ) * ServerConfig::LocationCount;
        for ( uint32_t address = 0; address < quantity; address += gapPeriod )
        {
            success = Client.SendSingleRequest( Function, address, contiguousQuantity );
            ASSERT_TRUE( success );
        }

        // We can also manually target the very last address, which won't be hit by the above due to it
        // being inside a gap:
        success = Client.SendSingleRequest( Function, LastAddressOnServer(), ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        for ( const auto& item : ClientDataItems() )
        {
            if ( !IsGapOnServer( item, contiguousCount, gapCount, LastAddressOnServer() ) )
            {
                ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) ) << "at:" << item.Address();
                ASSERT_EQ( item.Status(), DataItemStatus::OK );
            }
        }
    }

    TYPED_TEST( TestWriteMultipleGaps, TestWritePermissiveReadsOnlyModel )
    {
        // This test is the same as for Sparse, because the behaviour should be the same when Writing to a PermissiveReadsOnly address space.
        // For this test, the Server Model needs to have gaps that the Client side model attempts to write.
        // We expect any request with these writes to fail.
        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::PermissiveReadsOnly );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        bool success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );
        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );
        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Server.Get().ExceptionCount( ExceptionCode::IllegalDataAddress ) );

        for ( const auto& item : ClientDataItems() )
        {
            ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) ) << "at:" << item.Address();
            ASSERT_EQ( item.Status(), DataItemStatus::WriteFailed );
        }

        // Respecting the gaps on the other hand will succeed:
        Client.ClearIndicators();

        uint32_t quantity = ServerConfig::ItemCount * ServerConfig::LocationCount;
        uint32_t contiguousQuantity = contiguousCount * ServerConfig::LocationCount;
        constexpr uint32_t gapPeriod = ( contiguousCount + gapCount ) * ServerConfig::LocationCount;
        for ( uint32_t address = 0; address < quantity; address += gapPeriod )
        {
            success = Client.SendSingleRequest( Function, address, contiguousQuantity );
            ASSERT_TRUE( success );
        }

        // We can also manually target the very last address, which won't be hit by the above due to it
        // being inside a gap:
        success = Client.SendSingleRequest( Function, LastAddressOnServer(), ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        for ( const auto& item : ClientDataItems() )
        {
            if ( !IsGapOnServer( item, contiguousCount, gapCount, LastAddressOnServer() ) )
            {
                ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) ) << "at:" << item.Address();
                ASSERT_EQ( item.Status(), DataItemStatus::OK );
            }
        }
    }

    TYPED_TEST( TestWriteMultipleGaps, TestWritePermissiveModelSpansGaps )
    {
        // For this test, the Server Model needs to have gaps that the Client side model attempts to write.
        // We expect writes that start and end on fitted items to succeed, even if they span internal gaps,
        // but for these writes to not interfere with the actual DataItems.
        // We expect writes that start or end on a gap to fail.

        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Permissive );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        // Test writing starting and ending on fitted items, spanning an internal gap (should succeed)
        constexpr uint32_t RequestedAddressCount = ( contiguousCount + gapCount + 1 ) * ServerConfig::LocationCount;
        bool success = Client.SendSingleRequest( Function, 0, RequestedAddressCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( 1, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );
    }

    TYPED_TEST( TestWriteMultipleGaps, TestWritePermissiveModelFailsOnLeadingGap )
    {
        // For this test, the Server Model needs to have gaps that the Client side model attempts to write.
        // We expect writes that start and end on fitted items to succeed, even if they span internal gaps,
        // but for these writes to not interfere with the actual DataItems.
        // We expect writes that start or end on a gap to fail.

        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Permissive );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        // Test writing starting on a gap (should fail)
        Client.ClearIndicators();
        const DataItemAddress gapStartAddress = contiguousCount * ServerConfig::LocationCount;
        bool success = Client.SendSingleRequest( Function, gapStartAddress, ClientConfig::LocationCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );
        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );
    }

    TYPED_TEST( TestWriteMultipleGaps, TestWritePermissiveModelFailsOnTrailingGap )
    {
        // For this test, the Server Model needs to have gaps that the Client side model attempts to write.
        // We expect writes that start and end on fitted items to succeed, even if they span internal gaps,
        // but for these writes to not interfere with the actual DataItems.
        // We expect writes that start or end on a gap to fail.

        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Permissive );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        // Test writing starting on fitted item but ending on a gap (should fail)
        Client.ClearIndicators();
        const DataItemAddress endsOnGapCount = ( contiguousCount + 1 ) * ServerConfig::LocationCount;
        bool success = Client.SendSingleRequest( Function, 0, endsOnGapCount );
        ASSERT_TRUE( success );

        EXPECT_EQ( 1, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );
        EXPECT_EQ( ExceptionCode::IllegalDataAddress, Client.LastException );
    }

    TYPED_TEST( TestWriteMultipleGaps, TestWriteEntirePermissiveModel )
    {
        // For this test, the Server Model needs to have gaps that the Client side model attempts to write.
        // We expect writes that start and end on fitted items to succeed, even if they span internal gaps,
        // but for these writes to not interfere with the actual DataItems.
        // We expect writes that start or end on a gap to fail.

        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Permissive );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        // Write the entire model - some requests will succeed, others will fail
        Client.ClearIndicators();
        bool success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        for ( const auto& item : ClientDataItems() )
        {
            if ( !IsGapOnServer( item, contiguousCount, gapCount, LastAddressOnServer() ) )
            {
                // Items that are not gaps should have been written successfully
                if ( item.Status() == DataItemStatus::OK )
                {
                    ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) ) << "at " << item.Address();
                }
            }
            else
            {
                // Gap items should not have been affected
                // Their status will vary depending on whether they were part of successful or failed requests
                if ( item.Status() != DataItemStatus::OK )
                {
                    ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) ) << "at " << item.Address();
                }
            }
        }
    }

    TYPED_TEST( TestWriteMultipleGaps, TestWriteContiguousModel )
    {
        // For this test, the Server Model needs to have gaps that the Client side model attempts to write.
        // We expect these writes to succeed from the Client's point of view, but for these writes to not
        // interfere with the actual DataItems.
        ASSERT_TRUE( Client.IsConnected() );

        Server.Get().SetAddressSpaceConfiguration( ModbusTCPServer::AddressSpaceConfiguration::Contiguous );

        const uint32_t contiguousCount = 5;
        const uint32_t gapCount = 5;
        CreateGapsInServerDataItems( contiguousCount, gapCount );

        // Make sure we have all mismatched and pending write:
        {
            InvertAllClientDataValues();
            for ( const auto& item : ClientDataItems() )
            {
                ASSERT_NE( item.Value(), ServerDataValue( item.Address() ) );
                ASSERT_EQ( item.Status(), DataItemStatus::WriteNeeded );
                ASSERT_TRUE( item.WriteNeeded() );
            }
        }

        bool success = Client.SendMultipleRequests( Function );
        ASSERT_TRUE( success );

        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.SentWriteRequestCount( Table ) );
        EXPECT_EQ( Client.SentWriteRequestCount( Table ),
                   Server.Get().ReceivedWriteRequestCount( Table ) );
        EXPECT_EQ( ClientConfig::RequestCountToCoverEntireModel, Client.ReceivedExpectedADUCount );
        EXPECT_TRUE( Client.AllRepliesAsExpected() );

        for ( const auto& item : ClientDataItems() )
        {
            if ( !IsGapOnServer( item, contiguousCount, gapCount, LastAddressOnServer() ) )
            {
                ASSERT_EQ( item.Value(), ServerDataValue( item.Address() ) ) << "at:" << item.Address();
            }
            ASSERT_EQ( item.Status(), DataItemStatus::OK );
        }
    }
}

/// PENDING: No support for WriteSingle Function Codes yet, so these could be grouped with TestNotSupported.
/// However, defining this fixture gives a better place to put the comment and extend later, if needed.

/// Function Code 5, Write Single Coil
///
class WriteSingleCoil : public SingleTableTestFixture<FunctionCode::WriteSingleCoil>
{
public:
    static constexpr const auto& Name = "WriteSingleCoil";
};

/// Function Code 6, Write Single Register
///
class WriteSingleHoldingRegister : public SingleTableTestFixture<FunctionCode::WriteSingleRegister>
{
public:
    static constexpr const auto& Name = "WriteSingleHoldingRegister";
};

using TestWriteSingleFixtures = ::testing::Types<
    WriteSingleCoil,
    WriteSingleHoldingRegister
>;

namespace TestModbusTCPServer
{
    /// The supplier provides a list of the supported number of 4x references.Unless otherwise
    /// noted, the test assumes that the references start with reference no.“40001”( which is
    /// specified as 0 in the protocol ). Any valid reference should supply a valid response. Any
    /// write command to a reference outside the valid range should result in the proper
    /// exception response.
    ///
    /// The DUT needs to respond positively with a valid write to the first reference address, the
    /// last reference address, and any reference in the supported range of valid reference
    /// addresses. This Function Code should provide an exception / error message for an invalid
    /// write request, which could include an illegal or out of range reference address.
    ///
    /// Pass Criteria : DUT responds with the correctly formatted response to a valid request
    /// and responds with the proper exception code in the event of an invalid request.
    ///
    /// The supplier provides a list of the supported number of 0x references. Unless otherwise
    /// noted, the test assumes that the references start with reference no.“00001”( which is
    /// specified as 0 in the protocol ). All valid references should supply valid responses. Any
    /// request for responses from a reference outside the valid range should result in the correct
    /// exception response.
    ///
    /// The DUT needs to respond positively to a valid request for the reference address, the last
    /// reference address, and any specific valid reference address. This Function Code should
    /// provide an exception / error message for an invalid request, which could include an illegal
    /// or out - of - range reference address.
    ///
    /// Pass Criteria : DUT responds with the correctly formatted response to a valid request
    /// and responds with the proper exception code in the event of an invalid request.
    template<typename T>
    class TestWriteSingle : public T {};
    TYPED_TEST_CASE( TestWriteSingle, TestWriteSingleFixtures, TestFixtureName );

    // Identical to TestNotSupported: TestUnsupportedFunction
    TYPED_TEST( TestWriteSingle, TestUnsupportedFunction )
    {
        ASSERT_TRUE( Client.IsConnected() );

        bool success = Client.SendRawRequest( this->Function, {} );
        ASSERT_TRUE( success );

        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalFunction, Client.LastException );
        EXPECT_EQ( this->Function, Server.Get().LastIllegalFunction() );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalFunction ) );
    }

    /// PENDING: No support for Read Write Multiple Holding Registers Function Code yet, so this could be grouped with TestNotSupported.
    /// However, defining this fixture gives a better place to put the comment and extend later, if needed.
    /// This is a unique function code, so is implemented using the usual TEST_F pattern.
    ///
    /// Function Code 23, Read / Write Multiple Registers
    ///
    /// The supplier provides a list of the supported number of 4x references. Unless otherwise
    /// noted, the test assumes that the references start with reference no.“40001”( which is
    /// specified as 0 in the protocol ). All valid references should supply valid responses. The
    /// DUT should be able to support read requests of qty - 1 to qty - 125 and write requests of
    /// qty - 1 to qty - 121 ( unless otherwise noted in the product specification ). Any request for
    /// responses from a reference outside the valid range should result in the correct exception
    /// response.
    ///
    /// The DUT needs to respond positively with a valid request for the first reference address,
    /// the last reference address, and the largest supported block of valid reference addresses.
    /// This Function Code should provide an exception / error message for an invalid request,
    /// which could include either an illegal number of holding registers or an illegal reference
    /// address( memory location ).
    ///
    /// Pass Criteria : DUT responds with the correct number of references to a valid request
    /// and responds with the proper exception code in the event of an invalid command.
    /// Currently not supported:
    ///
    class TestReadWriteMultipleHoldingRegisters : public SingleTableTestFixture<FunctionCode::ReadWriteMultipleRegisters>
    {
    };

    // Identical to TestNotSupported: TestUnsupportedFunction
    TEST_F( TestReadWriteMultipleHoldingRegisters, TestUnsupportedFunction )
    {
        ASSERT_TRUE( Client.IsConnected() );

        bool success = Client.SendRawRequest( this->Function, {} );
        ASSERT_TRUE( success );

        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalFunction, Client.LastException );
        EXPECT_EQ( this->Function, Server.Get().LastIllegalFunction() );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalFunction ) );
    }

}

/// Unsupported Function Codes:

/// Function Code 7, Read Exception Status
///
class ReadExceptionStatus : public EmptyTestFixture<FunctionCode::ReadExceptionStatus>
{
public:
    static constexpr const auto& Name = "ReadExceptionStatus";
};

/// Function Code 8, Diagnostics
///
/// The supplier provides a list of supported diagnostic sub - codes. Any request for diagnostic
/// information using a sub - code is expected to respond with the proper sub - code as an echo.
/// The actual diagnostic information returned is not validated. This Function Code should
/// provide an exception / error message for an unsupported sub - code.
/// Pass Criteria : DUT responds with the correct sub - code to a valid request and responds
/// with the proper exception code in the event of an invalid or unsupported request.
/// Currently not supported:
/// PENDING: Define the Diagnostics we support, if any, out of the following set:
/// Fun. Desc.
/// 7    Read Exception Status
/// 8    Diagnostics (has subcode field here too)
/// 11   Get Com Event Counter
/// 12   Get Com Event Log
/// 17   Report Slave ID (Slave is another word for Server)
///
class Diagnostic : public EmptyTestFixture<FunctionCode::Diagnostic>
{
public:
    static constexpr const auto& Name = "Diagnostic";
};

/// Not mentioned in the test list, but we also could implement and test for our response to the following unsupported Function Codes:
/// Fun.    Subcode     Desc.                               Category
/// 20                  Read File                           Record File
/// 21                  Write File                          Record File
/// 22                  Mask Write Register                 Holding Register
/// 24                  Read FIFO Queue                     Holding Register
/// 43      13          CANopen Interface Transport         Other
/// 43      14          Read Device ID                      Other

using TestNotSupportedFixtures = ::testing::Types<
    ReadExceptionStatus,
    Diagnostic
>;

namespace TestModbusTCPServer
{
    template<typename T>
    class TestNotSupported : public T {};
    TYPED_TEST_CASE( TestNotSupported, TestNotSupportedFixtures, TestFixtureName );

    TYPED_TEST( TestNotSupported, TestUnsupportedFunction )
    {
        ASSERT_TRUE( Client.IsConnected() );

        bool success = Client.SendRawRequest( this->Function, {} );
        ASSERT_TRUE( success );

        EXPECT_EQ( 0, Client.ReceivedExpectedADUCount );
        EXPECT_FALSE( Client.AllRepliesAsExpected() );

        EXPECT_EQ( ExceptionCode::IllegalFunction, Client.LastException );
        EXPECT_EQ( this->Function, Server.Get().LastIllegalFunction() );
        EXPECT_EQ( 1, Server.Get().ExceptionCount( ExceptionCode::IllegalFunction ) );
    }
}