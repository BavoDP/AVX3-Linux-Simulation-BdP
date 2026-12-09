/// TCP Socket
/// A socket consists of an IP address and a port number.
//

#pragma once

#include <stdint.h>

#include "HamRTime/Utilities/StringHelper.h"
#include "HJTypes/Types.h"

namespace HamJet::Comms::Internet
{

class TCPSocket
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

static bool operator==( const TCPSocket& left, const TCPSocket& right )
{
    return ( ( left.Address == right.Address ) && ( left.Port == right.Port ) );
}

static bool operator!=( const TCPSocket& left, const TCPSocket& right )
{
    return ( !( left == right ) );
}

static bool operator<( const TCPSocket& left, const TCPSocket& right )
{
    // Order by address bytes from left to right, then finally by port.
    // The result is lexographical ordering for the usual A.B.C.D:P format.
    if ( left.Address.Address0 != right.Address.Address0 )
    {
        return ( left.Address.Address0 < right.Address.Address0 );
    }
    if ( left.Address.Address1 != right.Address.Address1 )
    {
        return ( left.Address.Address1 < right.Address.Address1 );
    }
    if ( left.Address.Address2 != right.Address.Address2 )
    {
        return ( left.Address.Address2 < right.Address.Address2 );
    }
    if ( left.Address.Address3 != right.Address.Address3 )
    {
        return ( left.Address.Address3 < right.Address.Address3 );
    }
    // Addresses are equal, so compare ports:
    return ( left.Port < right.Port );
}

}
