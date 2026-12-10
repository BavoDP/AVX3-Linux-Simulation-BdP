///
/// Diagnostics interface for a BusPort. 
/// Note this is in addition to the Diagnostics interface it inherits through ICANFrameBufferPort.
///
/// @file   BusPortDiagnostics.h
/// @date   07/06/2017
///

#ifndef __BUSPORTDIAGNOSTICS_H__
#define __BUSPORTDIAGNOSTICS_H__

// Includes
#include <stdint.h>

// Defines & Macros

// Types

namespace HamJet {
namespace Comms {
namespace DataLink
{
class BusPortDiagnostics
{
public:

    /// Supply the default values for initialisation and for the default instance returned
    /// when this diagnostic isn't supported.
    ///
    BusPortDiagnostics() = default;

    /// Current Count of Frames on the Send Queue.
    /// UINT32_MAX if this diagnostic is not supported.
    ///
    virtual uint32_t SendQueueCount() const { return UINT32_MAX; }

    /// The Maximum Count of Frames on the Send Queue.
    /// UINT32_MAX if this diagnostic is not supported.
    ///
    virtual uint32_t SendQueueMaximum() const { return UINT32_MAX; }

    /// The number of frames that have been discarded from the send queue without being sent. A non-zero value
    /// typically indicates that frames are being enqueued more quickly than they can be sent on the interface.
    ///
    virtual uint32_t SendQueueDiscarded() const { return UINT32_MAX; }
};


// Global data

// Macros

// Functions

} // DataLink
} // Comms
} // HamJet

#endif // __BUSPORTDIAGNOSTICS_H__
