// In the application, it is up to the System Model to use ModbusSources to create DataItems and interface to the Client/Server.
// This class Mocks the SystemModel in a more direct way for these tests.
// Actual system models can contain a mix of Register data types (uint16_t, uint32_t, uint64_t, float),
// but for these mocks it's a lot simpler to implement using a uniform register data type.

#pragma once

#include <stdint.h>
#include <type_traits>
#include "MockDataItems.h"
#include "ModbusComms/ModbusTCPClient.h"
#include "ModbusComms/ModbusTCPServer.h"

namespace ClientSide
{
    /// Client Side system models create the Data Items, and support Reading and Writing to them.
    /// When a DataItem is written to, it's the Client-side System Model's responsibility to signal
    /// to the client that a write is needed.
    template<typename RegisterT=uint16_t>
    class MockSystemModel : public MockDataItems<true, RegisterT>
    {
    public:
        // For whatever reason, the default template argument fails to work when default constructed,
        // unless we also specify a default constructor here.
        MockSystemModel() = default;

        using MockDataItems<true, RegisterT>::MockDataItems;

        void SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client )
        {
            AddDataItems( client );
            _pclient = &client;
        }

        void WriteCoil( HamJet::Comms::Modbus::DataItemAddress address, bool value )
        {
            auto* pitem = Find( Coils, address );
            if ( pitem != nullptr )
            {
                Write( *pitem, value );
            }
        }

        void WriteHoldingRegister( HamJet::Comms::Modbus::DataItemAddress address, RegisterT value )
        {
            auto* pitem = Find( HoldingRegisters, address );
            if ( pitem != nullptr )
            {
                Write( *pitem, value );
            }
        }

    private:
        void Write( HamJet::Comms::Modbus::WriteableDataValue<bool>& dataItem, bool value )
        {
            if ( dataItem.Write( value ) && _pclient != nullptr )
            {
                _pclient->SetWriteNeeded( dataItem.Table() );
            }
        }

        void Write( HamJet::Comms::Modbus::WriteableDataValue<RegisterT>& dataItem, RegisterT value )
            requires ( !std::is_same_v<RegisterT, bool> )
        {
            // Fitted (and therefore properly configured), writeable, register data values must be Holding Registers.
            if ( dataItem.Write( value ) && _pclient != nullptr )
            {
                _pclient->SetWriteNeeded( dataItem.Table() );
            }
        }

        HamJet::Comms::Modbus::ModbusTCPClient* _pclient = nullptr;

    };
}

namespace ServerSide
{
    /// Server-side SystemModels create the Data Items, but do not need to signal anything to the Server.
    /// The Server simply accesses the DataItems directly when processing requests, and updates them directly when processing writes.
    template<typename RegisterT=uint16_t>
    class MockSystemModel : public MockDataItems<false, RegisterT>
    {
    public:
        using MockDataItems<false, RegisterT>::MockDataItems;

        void SetServer( HamJet::Comms::Modbus::ModbusTCPServer& server )
        {
            AddDataItems( server );
            server.FinaliseDataItems();
        }
    };
}