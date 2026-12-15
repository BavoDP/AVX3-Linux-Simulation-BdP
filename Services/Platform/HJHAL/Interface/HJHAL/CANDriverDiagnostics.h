/// Diagnostics interface for CAN Driver.
///
#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace Drivers
{
class CANDriverDiagnostics
{
public:

    CANDriverDiagnostics() :
        ReceivedAndQueued( 0 ),
        ReceiveErrors( UINT16_MAX ),
        Transmitted( 0 ),
        TransmitErrors( UINT16_MAX ),
        RxOverruns( UINT16_MAX ),
        ModeChanges( UINT16_MAX ),
        BusOffs( UINT16_MAX ),
        MissingAcks( UINT16_MAX )

    {
    }

    /// Check whether the CAN peripheral has a fault or not. Implemented in the
    /// driver if needed.
    ///
    virtual bool HasFault() const { return false; }

    /// Check whether the CAN peripheral has a fault or not. Implemented in the
    /// driver if needed.
    /// This individual port check is to support the CCU where it can detect a
    /// non powered CAN transceiver.
    virtual bool HasPowerFault() const { return false; }

    // Diagnostic Attributes
    //
    /// Total number of frames that have been received and queued.
    uint32_t ReceivedAndQueued;
    /// Number of times a receive has failed in some way
    uint16_t ReceiveErrors;
    /// Total number of frames that have been successfully transmitted.
    uint32_t Transmitted;
    /// Number of times a transmit has failed in some way
    uint16_t TransmitErrors;
    /// Number of times a frame was received while the Rx queue was full
    uint16_t RxOverruns;
    /// Number of times the controller mode has changed, such as going
    /// error passive, error warning, or into bus-off
    uint16_t ModeChanges;
    /// Number of times the controller mode has changed into bus-off
    uint16_t BusOffs;
    /// Number of messages where no ACK was received
    uint16_t MissingAcks;

    /// The REC count of the CAN Device
    ///
    virtual uint16_t DeviceReceiveErrors() const { return UINT16_MAX; }

    /// The TEC count of the CAN Device
    ///
    virtual uint16_t DeviceTransmitErrors() const { return UINT16_MAX; }
};

}
}
