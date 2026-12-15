///
/// Interop helpers for AddressClaim 
///

#pragma once

// Includes
#include "ISO11783Comms/AddressClaimSTM.h"

#include <stdint.h>


namespace HamJet {
namespace Comms {
namespace ISO11783
{
    // Functions

    class AddressClaimInterop
    {
    public:
        /// Helper to create AddressClaimNameData in C#.
        /// We don't SWIG the types, so can't create HJTypes / ISO11783Types objects that can be used with a SWIGGED interface.
        /// Instead here we pass in bytes corresponding to enum values.
        /// This could originate from Code-Gen'ed protocol.
        static AddressClaimNameData MakeAddressClaimNameData( uint32_t id, uint8_t ecuInstance, uint8_t function,
                                                              uint8_t device = (uint8_t)HamJet::Types::ISO11783Types::DeviceClass::SystemTools )
        {
            return AddressClaimNameData{ static_cast<HamJet::Types::HJTypes::GUID28>( id ),
                                         static_cast<HamJet::Types::HJTypes::NodeNumber>( ecuInstance ),
                                         static_cast<HamJet::Types::HJTypes::AppType>( function ),
                                         static_cast<HamJet::Types::ISO11783Types::DeviceClass>( device ) };
        }
    };

}
}
}
// namespace HamJet::Comms::Network
