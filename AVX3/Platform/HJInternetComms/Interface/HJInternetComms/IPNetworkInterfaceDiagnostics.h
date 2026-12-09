///
/// Diagnostics interface for an IP Network Interface
///
#pragma once

// Includes
#include <stdint.h>


// Defines

namespace HamJet::Comms::Internet
{
class IPNetworkInterfaceDiagnostics
{
public:
    /// Supply the default values for initialisation and for the default instance returned
    /// when this diagnostic isn't supported.
    ///
    IPNetworkInterfaceDiagnostics() :
        _fetchedFrames( 0 ),
        _sentFrames( 0 ),
        _unfetchedFrames( 0 ),
        _unsentFrames( 0 )
    {
    }

    /// Total number of frames that have been successfully fetched and passed up the stack
    ///
    uint32_t FetchedFrames() const { return _fetchedFrames; }

    /// Total number of frames that couldn't be fetched or couldn't be passed up the stack
    ///
    uint16_t UnfetchedFrames() const { return _unfetchedFrames; }

    /// Total number of frames sent on the interface
    ///
    uint32_t SentFrames() const { return _sentFrames; }

    /// Total number of times a frame could not be sent on the interface
    ///
    uint16_t UnsentFrames() const { return _unsentFrames; }

    /// The IP address for the interface.
    /// PENDING: This should be of type IPv4Address, but we don't support sending structs via diagnostics
    /// Instead, encode as a uint32, where the LSB is Address0 and MSB is Address3, etc
    ///
    virtual uint32_t IPAddress() const { return 0; }

    /// The gateway IP address for the interface.
    /// PENDING: This should be of type IPv4Address, but we don't support sending structs via diagnostics
    /// Instead, encode as a uint32, where the LSB is Address0 and MSB is Address3, etc
    ///
    virtual uint32_t GatewayIPAddress() const { return 0; }

    /// The network mask for the interface.
    /// PENDING: This should be of type IPv4Address, but we don't support sending structs via diagnostics
    /// Instead, encode as a uint32, where the LSB is Address0 and MSB is Address3, etc
    ///
    virtual uint32_t NetworkMask() const { return 0; }

protected:
    uint32_t _fetchedFrames;
    uint32_t _sentFrames;
    uint16_t _unfetchedFrames;
    uint16_t _unsentFrames;
};

}
