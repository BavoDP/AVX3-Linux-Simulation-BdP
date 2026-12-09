/// UDP Socket
/// A socket consists of an IP address and a port number.
//

#pragma once

#include <stdint.h>

#include "HamRTime/Utilities/StringHelper.h"
#include "HJTypes/Types.h"

namespace HamJet::Comms::Internet
{

class UDPSocket
{
public:
    using PortNumber = uint16_t;
    static constexpr PortNumber PortInvalid = 0;

    static constexpr uint32_t DescriptionLength = 22;

    HamJet::Types::HJTypes::IPv4Address Address;
    PortNumber Port;

    /// Write a string containing the address of the port into the specified buffer.
    /// For best results the buffer should be of length DescriptionLength.
    ///
    void Description( char* pbuffer, uint32_t bufferLength )
    {
        HamJet::RTE::Utilities::StringHelper::Format( pbuffer, bufferLength, "%d.%d.%d.%d:%d",
            (uint32_t)Address.Address0, (uint32_t)Address.Address1,
            (uint32_t)Address.Address2, (uint32_t)Address.Address3,
            (uint32_t)Port );
    }
};

static bool operator==( const UDPSocket& left, const UDPSocket& right )
{
    return ( ( left.Address == right.Address ) && ( left.Port == right.Port ) );
}

static bool operator!=( const UDPSocket& left, const UDPSocket& right )
{
    return ( !( left == right ) );
}

}
