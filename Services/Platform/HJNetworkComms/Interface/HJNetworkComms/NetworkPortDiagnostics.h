///
/// Diagnostics interface for a NetworkPort
///
#pragma once

// Includes
#include <stdint.h>


// Defines

namespace HamJet {
namespace Comms {
namespace Network
{
class NetworkPortDiagnostics
{
public:
    /// Supply the default values for initialisation and for the default instance returned
    /// when this diagnostic isn't supported.
    ///
    NetworkPortDiagnostics() :
        _pdusFetched( 0 ),
        _pdusSent( 0 ),
        _pdusUnsent( 0 ),
        _addressClashes( 0 )
    {
    }

    /// Total number of PDUs that have been successfully Fetched from the Port's PDU Forge.
    ///
    uint32_t PDUsFetched() const { return _pdusFetched; }

    /// Total number of PDUs that have been successfully Sent via this Port's PDU Forge.
    ///
    uint32_t PDUsSent() const { return _pdusSent; }

    /// Total number of transmit PDUs that couldn't be sent due to the PDUForge failing to
    /// process them.
    ///
    uint16_t PDUsUnsent() const { return _pdusUnsent; }

    /// Total number of received PDUs that were dropped due to not having anywhere
    /// to store them.
    /// UINT16_MAX if not supported
    ///
    virtual uint16_t PDUsUnfetched() const { return UINT16_MAX; }

    /// Total number of times this Port detected a Frame from the FrameBuffer Port that had the
    /// same address as this Port
    ///
    uint16_t AddressClashes() const { return _addressClashes; }

protected:
    uint32_t _pdusFetched;
    uint32_t _pdusSent;
    uint16_t _pdusUnsent;
    uint16_t _addressClashes;
};

// Global data

// Macros

// Functions

}
}
}
