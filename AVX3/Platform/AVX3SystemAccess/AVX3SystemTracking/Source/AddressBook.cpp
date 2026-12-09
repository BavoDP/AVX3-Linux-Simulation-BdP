/// A high performance, high cost lookup of Nodes by Address.
/// This is an optimisation for the case where the number of Nodes is very high,
/// so that the lookup in the Node Table has a measureable impact on processing time.
///
/// It costs about the same amount of memory as increasing the PDU Pool + Queue Capacity by ~42 PDUs, so if
/// the added performance results in that much lower Maximum PDU Pool usage (through quicker clearing
/// of the queue by the Command Task), it's paying for itself.
///
/// Required to be injected into the Node Tracker as it may not be the right choice for all Node Apps.
///

#include "AVX3SystemTracking/AddressBook.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Comms::Network;
using namespace  HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Models::SystemModels::AVX3;

AddressBook::AddressBook( NetworkPortReference network0, NetworkPortReference network1 ) :
    _Network0( network0 ),
    _Network1( network1 )
{
    Clear();
}

void AddressBook::Clear()
{
    for ( auto& network : _nodeLookup )
    {
        for ( auto& node : network )
        {
            node = nullptr;
        }
    }
}

void AddressBook::RecordNodeAddress( Node& node, Address address, NetworkPortReference network )
{
    uint32_t networkIndex = NetworkIndex( network );
    if ( ( networkIndex < _NetworkCapacity ) &&
         ( address < _AddressCapacity ) )
    {
        _nodeLookup[networkIndex][address] = &node;
    }
}

void AddressBook::RecordNodeAddressChanged( Node& node,
                                            Address priorAddress,
                                            NetworkPortReference priorNetwork,
                                            Address currentAddress,
                                            NetworkPortReference currentNetwork )
{
    // Clear out the prior record before recording the current Address:
    {
        uint32_t networkIndex = NetworkIndex( priorNetwork );
        if ( ( networkIndex < _NetworkCapacity ) &&
            ( priorAddress < _AddressCapacity ) )
        {
            _nodeLookup[networkIndex][priorAddress] = nullptr;
        }
    }

    RecordNodeAddress( node, currentAddress, currentNetwork );
}

void AddressBook::RemoveNodeAddress( Address address, NetworkPortReference network )
{
    uint32_t networkIndex = NetworkIndex( network );
    if ( ( networkIndex < _NetworkCapacity ) &&
         ( address < _AddressCapacity ) )
    {
        _nodeLookup[networkIndex][address] = nullptr;
    }
}

bool AddressBook::Contains( NetworkPortReference network )
{
    return ( network == _Network0 ||
             network == _Network1 );
}

Node* AddressBook::Lookup( Address address, NetworkPortReference network )
{
    uint32_t networkIndex = NetworkIndex( network );
    if ( ( networkIndex < _NetworkCapacity ) &&
         ( address < _AddressCapacity ) )
    {
        return _nodeLookup[networkIndex][address];
    }
    _DEBUG_ASSERT_INFO_( false, "Lookup not available for network" );
    return nullptr;
}

uint32_t AddressBook::NetworkIndex( NetworkPortReference network )
{
    if ( network == _Network0 )
    {
        return 0;
    }
    else if ( network == _Network1 )
    {
        return 1;
    }
    else
    {
        // It is valid to try and record Addresses that aren't supported by the Address Book
        // (in fact we want to encourage it as if a Node moves to a Network we aren't tracking we
        // still want to clear it out). So the DEBUG_ASSERT is reserved for the Lookup case only.
        return _NetworkCapacity;
    }
}

