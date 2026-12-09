/// A common utility function to convert HJTypes::IPv4Addresses to lwIP ip_addr_t
///

#pragma once

#include "lwip/ip_addr.h"
#include "HJTypes/Types.h"
#include "HJTypes/Convert.h"

namespace HamJet::Comms::Internet
{
    inline ip_addr_t ConvertToIPAddr( HamJet::Types::HJTypes::IPv4Address address )
    {
        ip_addr_t result;
        IP_ADDR4( &result, address.Address0, address.Address1, address.Address2, address.Address3 );
        return result;
    }

    inline HamJet::Types::HJTypes::IPv4Address ConvertFromIPAddr( const ip_addr_t* paddress )
    {
        // PENDING: Byte ordering?
        uint32_t address = ip4_addr_get_u32( paddress );
        return HamJet::Types::HJTypes::Convert::UInt32ToIPv4Address( address );
    }
}