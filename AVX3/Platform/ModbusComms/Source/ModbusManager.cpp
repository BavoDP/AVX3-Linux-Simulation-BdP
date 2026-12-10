/// Responsible for ticking Modbus client instances.
/// If Modbus server functionality is implemented this
/// class would also tick those, hence the name is very general.
///

// Includes
#include "ModbusComms/ModbusManager.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Comms::Modbus;

void ModbusManager::Tick()
{
    ModbusTCPClient* pwalk = Clients().First();
    // Can't use a range based for loop here as
    // timers can remove themselves from the list during iteration
    while ( pwalk != nullptr )
    {
        // Grab the pointer to the next list item now
        // incase the timer removes itself from the list
        // during the Tick callback.
        ModbusTCPClient* pnext = Clients().Next( *pwalk );
        pwalk->Tick();
        pwalk = pnext;
    }
}

void ModbusManager::UpdateLeakyBuckets()
{
    for ( auto& client : Clients() )
    {
        client.UpdateLeakyBuckets();
    }
}

void ModbusManager::Add( ModbusTCPClient& timer )
{
    Clients().AddLast( timer );
}

void ModbusManager::Remove( ModbusTCPClient& timer )
{
    bool found = Clients().Contains( timer );
    if ( found )
    {
        Clients().Remove( timer );
    }
    _DEBUG_ASSERT_( found );
}

HamJet::RTE::Collections::SinglyLinkedList<ModbusTCPClient>& ModbusManager::Clients()
{
    static HamJet::RTE::Collections::SinglyLinkedList<ModbusTCPClient> clients;

    return clients;
}

