///
/// Diagnostics interface definition for FramePort classes that send and fetch CAN frames.
///
/// @file   CANFrameBufferPortDiagnostics.h
/// @date   07/06/2017
///

#ifndef __CANFRAMEBUFFERPORTDIAGNOSTICS_H__
#define __CANFRAMEBUFFERPORTDIAGNOSTICS_H__

// Includes
#include <stdint.h>

namespace HamJet {
namespace Comms {
namespace DataLink
{

struct CANFrameBufferPortDiagnostics
{

    /// Supply the default values for initialisation and for the default instance returned
    /// when this diagnostic isn't supported.
    ///
    CANFrameBufferPortDiagnostics() = default;

    /// Total number of FrameBuffers that have been successfully Fetched from the physical layer.
    /// UINT32_MAX if this diagnostic is not supported.
    ///
    virtual uint32_t FramesFetched() const { return UINT32_MAX; }

    /// Total number of FrameBuffers that have been successfully Sent on the physical layer.
    /// UINT32_MAX if this diagnostic is not supported.
    ///
    virtual uint32_t FramesSent() const { return UINT32_MAX; }

    /// Total number of transmit Frames that couldn't be sent due to not having anywhere
    /// to store them.
    /// UINT16_MAX if this diagnostic is not supported.
    ///
    virtual uint16_t FramesUnsent() const { return UINT16_MAX; }

    /// Total number of received Frames that were dropped due to not having anywhere
    /// to store them.
    /// UINT16_MAX if this diagnostic is not supported.
    ///
    virtual uint16_t FramesUnfetched() const { return UINT16_MAX; }

};

} // DataLink
} // Comms
} // HamJet

// Global data

// Macros

// Functions

#endif // __CANFRAMEBUFFERPORTDIAGNOSTICS_H__
