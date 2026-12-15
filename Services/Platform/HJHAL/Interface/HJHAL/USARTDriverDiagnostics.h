/// Diagnostics interface for USART Driver.
///
/// @file   USARTDriverDiagnostics.h
/// @date   26/05/2017
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace Drivers
{
class USARTDriverDiagnostics
{
public:

    USARTDriverDiagnostics() :
        SentBytes( 0 ), ReceivedBytes( 0 ),
        RxOverruns( UINT16_MAX ), ReceiveErrors( UINT16_MAX ),
        TxOverruns( UINT16_MAX )

    {
    }

    /// Check whether the USART has a fault or not. Implemented in the
    /// driver if needed.
    ///
    virtual bool HasFault() const { return false; }

    // Diagnostic Attributes
    //
    /// Number of bytes successfully sent from the transmit buffer queue.
    /// The total number of bytes attempted to be sent is this plus the
    /// 'TxOverruns'.
    uint32_t SentBytes;
    /// Number of bytes successfully received into the receive buffer queue.
    /// The total number of bytes received by the UART is this plus the
    /// 'RxOverruns'.
    uint32_t ReceivedBytes;

    /// Number of bytes lost due to the receive buffer being full
    uint16_t RxOverruns;
    /// Number of times a bad character was received (Framing Errors, etc)
    uint16_t ReceiveErrors;
    /// Number of bytes not sent due to the transmit buffer being full
    uint16_t  TxOverruns;
};

}
}

