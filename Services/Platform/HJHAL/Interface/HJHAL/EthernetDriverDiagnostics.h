/// Ethernet driver diagnostics interface
////

#pragma once

#include <stdint.h>
#include "HamRTime/ErrorNo.h"

#include "EthernetInterfaceConfig.h"

namespace HamJet {
namespace Drivers {

class EthernetDriverDiagnostics
{
public:
    EthernetDriverDiagnostics() :
        ReceivedAndQueued(0),
        FramesWithErrors(0),
        Transmitted(0),
        TransmitErrors(0),
        BusErrors(0),
        RxOverruns(0),
        LinkUps(0),
        RemoteFaults(0),
        PHYCommsErrors(0)
    {
    }

    /// The high level status of this driver. Used to report initialisation
    /// and run-time errors.
    ///
    /// @return             Status of the driver
    ///
    virtual ErrorNo Status() const { return ErrorDefaulted; }

    /// Is a device fault present? Device faults include any fault with the MAC or PHY
    /// or communication between the two
    ///
    virtual bool HasDeviceFault() const { return false; }

    /// Is a communications fault present? Will be masked if the link is not up
    ///
    virtual bool HasCommunicationsFault() const { return false; }

    /// The currently used interface config. Note that if the driver supports
    /// autonegotiation the expectation is that the Interface Config will be
    /// updated with the speed and mode settings, and that the presence of valid
    /// speed and mode settings indicate that auto-negotiation has completed.
    ///
    virtual EthernetInterfaceConfig InterfaceConfig() const { return InvalidInterfaceConfig; }

    /// Return the contents of the Auto-Negotiation Advertisment Register from
    /// the PHY. This register is specified in 802.3 22.2.4.3.2 so all PHYs that
    /// support auto-negotiation will provide it.
    /// Implemented as a virtual method as may come from reading registers
    ///
    virtual uint16_t AutoNegotiationAdvertismentRegister() const { return UINT16_MAX; }

    /// Return the contents of the Auto-Negotiation Link Partner Ability Register
    /// from the PHY. This register is specified in 802.3 22.2.4.3.3 so all PHYs
    /// that support auto-negotiation will provide it.
    /// Implemented as a virtual method as may come from reading registers
    ///
    virtual uint16_t AutoNegotiationLinkPartnerAbilityRegister() const { return UINT16_MAX; }

    /// Indicates whether the link is up and available for use
    /// Implemented as a virtual method as may come from reading registers
    ///
    virtual bool LinkIsUp() const { return false; };

    /// Total number of good frames recorded as transmitted by the MMC
    /// Implemented as a virtual method as may come from reading registers
    ///
    virtual uint32_t MMCTransmittedGoodFrames() const { return UINT32_MAX; }

    /// Total number of good frames recorded as received by the MMC
    /// Implemented as a virtual method as may come from reading registers
    ///
    virtual uint32_t MMCReceivedGoodFrames() const { return UINT32_MAX; }

    /// Total number of frames with a CRC error recorded as received by the MMC
    /// Implemented as a virtual method as may come from reading registers
    ///
    virtual uint32_t MMCReceivedCRCErrorFrames() const { return UINT32_MAX; }

    /// Total number of frames with a alignment error recorded as received by the MMC
    /// Implemented as a virtual method as may come from reading registers
    ///
    virtual uint32_t MMCReceivedAlignmentErrorFrames() const { return UINT32_MAX; }

    /// Assigned MAC address (top 16 bits)
    ///
    virtual uint16_t MACAddressHigh() const { return UINT16_MAX; }

    /// Assigned MAC address (bottom 32 bits)
    ///
    virtual uint32_t MACAddressLow() const { return UINT32_MAX; }

    // Diagnostic Attributes
    //
    /// Total number of frames that have been received and placed
    /// into Rx buffers.
    uint32_t ReceivedAndQueued;
    /// Number of times a frame was received but with an error flagged by hardware
    uint32_t FramesWithErrors;
    /// Total number of frames that have been successfully transmitted.
    uint32_t Transmitted;
    /// Number of times a transmit has failed in some way
    uint32_t TransmitErrors;
    /// Number of times a bus error has occurred
    uint32_t BusErrors;
    /// Number of times a frame was received while the Rx queue was full
    uint32_t RxOverruns;
    /// Number of times the link has come up
    uint32_t LinkUps;
    /// Number of times a remote fault has been detected
    uint32_t RemoteFaults;
    /// Number of times a read or write of a PHY register has failed
    uint32_t PHYCommsErrors;

};

}
}