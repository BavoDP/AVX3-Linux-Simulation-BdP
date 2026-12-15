/// CANBridgedRingDriverCommon
///   This is intended for common objects, definitions that BridgeRingDriver uses and platform independent

#pragma once

// Includes
#include <stdint.h>
#include "ISO11783Protocol/CANFrame.h"

// Defines

// Types

namespace HamJet {
namespace Drivers {
namespace CANBridgeRingDriverCommon
{
    // AddressBuffer keeps a collection of CAN addresses. These are the address on the same CAN bus for
    //  this node app and the other micro node app.
    struct AddressBuffer
    {
        void AppendAddress( HamJet::Protocols::ISO11783Protocol::Address address )
        {
            if ( !IsAddressPresent( address ) )
            {
                // Add this to the list of address.
                Push( address );
            }
        }

        bool IsAddressPresent( HamJet::Protocols::ISO11783Protocol::Address address) const
        {
            for ( auto storedAddress : _addresses )
            {
                if ( storedAddress == address )
                {
                    return true;
                }
            }
            return false;
        }

    private:
        void Push( HamJet::Protocols::ISO11783Protocol::Address address )
        {
            // Currently implemented such that if buffer is full, it will 'wrap' and start overwriting from  the address in index = 0;
            _addresses[_next++] = address;
            _next %= _MaxAddresses;
        }

        static constexpr uint_fast8_t _MaxAddresses = 2;

        HamJet::Protocols::ISO11783Protocol::Address _addresses[_MaxAddresses] = { HamJet::Protocols::ISO11783Protocol::Address::AddressNull,
                                                                                   HamJet::Protocols::ISO11783Protocol::Address::AddressNull };
        uint8_t _next = 0;
    };
}
}
}
