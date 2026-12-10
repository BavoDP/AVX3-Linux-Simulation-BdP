/// Ethernet driver interface
//

#pragma once

#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "EthernetDriverDiagnostics.h"
#include "EthernetInterfaceConfig.h"

namespace HamJet {
namespace Drivers {

class EthernetDriver : public EthernetDriverDiagnostics
{
public:

    /// Bit-flags of hardware configuration options. Presented as an Enum.
    ///
    enum HardwareConfig : uint32_t
    {
        // Media interface: MII or RMII
        MediaInterfaceMII       = 0x00000000,
        MediaInterfaceRMII      = 0x00000001,
        MediaInterface          = 0x00000001,

        InvalidHardwareConfig  = 0x80000000,
        DefaultHardwareConfig = MediaInterfaceMII
    };

    /// Constructor
    ///
    EthernetDriver() = default;

    /// Start initialisation.
    /// If auto-negotiation is disabled, initialisation will be complete when
    /// this function returns. If auto-negotiation is enabled, initialisation
    /// will continue when autonegotiation completes, driven by an interrupt
    ///
    /// @param interfaceConfig   InterfaceConfig enum specifying auto-negotiation
    ///                          on/off, and link speed and duplex (if auto-negotiation disabled)
    /// @param macAddressHigh    Highest 16 bits of the 48-bit MAC address
    /// @param macAddressLow     Lowest 32 bits of the 48-bit MAC address
    ///
    /// @returns    ErrorOK if initilisation completed OK.
    ///             Note that this does NOT necessarily imply that the link is
    ///             up and ready to use - check LinkIsUp to determine that.
    ///
    virtual ErrorNo Init( EthernetInterfaceConfig interfaceConfig, uint16_t macAddressHigh, uint32_t macAddressLow ) = 0;

    /// Must be called periodically to update status
    ///
    virtual void Tick() = 0;

    /// Advertise the maximum frame that can be sent at a time
    /// Implemented as a virtual method as is implementation dependent
    ///
    virtual uint32_t MaxTxFrameSize() = 0;

    /// Get the next available Tx buffer
    ///
    /// @param  bufferLength   Will be set to the length of the returned buffer
    ///
    /// @returns               Pointer to the buffer, or nullptr if not available
    ///
    virtual uint8_t* NextTxBuffer( uint32_t& bufferLength ) = 0;

    /// Send the frame contained in the tx buffer
    ///
    /// @param  frameLength   Length of the frame to transmit
    ///
    /// @returns   An error number representing the success or failure
    ///
    virtual ErrorNo StartTransmit( uint32_t frameLength ) = 0;

    /// Get the total length of the next received frame
    /// Call RxFrame with a buffer of the appropriate length to read the frame
    ///
    /// @returns   Length of the next recieved frame, or zero if there are no new frames
    ///
    virtual uint32_t RxFrameLength() = 0;

    /// Get a pointer to the rx frame with a given offset
    /// Frames may be spread over multiple buffers. bufferLength
    /// specified how many bytes may be read from the returned pointer
    /// Call this function multiple times until all bytes have been read
    ///
    /// @param   offset        Desired sffset into the frame of the returned pointer
    /// @param   bufferLength  Will be set to how many bytes can be read using the
    ///                        returned pointer.
    /// @returns   Pointer to frame data with the specified offset
    ///
    virtual uint8_t* RxFrame( uint32_t offset, uint32_t& bufferLength ) = 0;

    /// Signal to the driver that the current Rx frame has been read by the application
    /// and that the buffer(s) may be re-used.
    ///
    virtual void RxFrameFetched() = 0;

    /// Prints counters for testing purposes
    ///
    virtual void DumpCounters() = 0;

};

}
}
