/// Responsible for ticking Modbus client instances.
/// If Modbus server functionality is implemented this
/// class would also tick those, hence the name is very general.
///

#pragma once

// Includes
#include "HamRTime/Collections/SinglyLinkedList.h"

#include "ModbusComms/ModbusTCPClient.h"


// Defines

// Types
namespace HamJet {
namespace Comms {
namespace Modbus
{
/// Manages all of the modbus clients including ticking, etc.
class ModbusManager
{
public:

    /// Tick every 1ms via the main SystemTick loop
    /// @attribute Handler(MainTick, 1)
    ///
    static void Tick();

    /// Tick every 1000ms via the main SystemTick loop
    /// @attribute Handler(MainTick, 1000)
    ///
    static void UpdateLeakyBuckets();

    static void Add( ModbusTCPClient& client );
    static void Remove( ModbusTCPClient& client );

private:
    static HamJet::RTE::Collections::SinglyLinkedList<ModbusTCPClient>& Clients();

};

}
}
}

