/// Defines ISO11783 Node Address - which encompasses both Network and Address.
///

#pragma once

// Includes
#include <stdint.h>
#include "ISO11783Protocol/ProtocolDefinitions.h"


// Types

namespace HamJet {
namespace Protocols {
namespace ISO11783Protocol
{
    /// Struct for storing Network ID and Network Address
    ///
    struct NodeAddress
    {
    public:
        /// Create uninitialised Node Address
        ///
        NodeAddress() :
            NetworkID( 0 ),
            Address( Address::AddressNull )
        { }

        /// Create new Node Address
        ///
        NodeAddress( uint_fast8_t networkID, Address address ) :
            NetworkID( networkID ),
            Address( address )
        { }

        /// Network ID
        ///
        uint8_t NetworkID;

        /// Network Address
        ///
        HamJet::Protocols::ISO11783Protocol::Address Address;
    };

}
}
}
// namespace HamJet::Protocols::ISO11783Protocol
