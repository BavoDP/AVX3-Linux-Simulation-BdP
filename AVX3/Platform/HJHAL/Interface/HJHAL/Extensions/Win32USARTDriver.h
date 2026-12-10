/// Win32 implementation of USART Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/USARTDriver.h"
#include "Win32USARTDataHandler.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
class Win32USARTDriver : public USARTDriver
{
public:
    Win32USARTDriver( uint16_t port, Config cfg, Win32USARTDataHandler& dataHandler, HamJet::RTE::Blocking::ISettable* prxEvent ) :
        USARTDriver( prxEvent ),
        _port( port ),
        _dataHandler( dataHandler )
    {}

    /// Read up to the specified number of bytes from the UART input buffer.
    /// The Driver behaviour if there are less than the requested number of
    /// bytes available is implementation-specific - Refer to the header file
    /// for the Driver implementation for details.
    /// The default case is that the driver reads what is there and returns
    /// immediately.
    ///
    /// Returns number of bytes read.
    ///
    /// NOTE that I have left the return type as 'int' even though the 'number
    /// of bytes read' can never be negative. This is just in case we decide
    /// we want a Driver to return an error code in the future...
    int32_t Read(uint8_t* pbuffer, uint32_t count) override;

    /// Write the specified number of bytes to the UART output buffer and send.
    /// The Driver behaviour if less than the specified number of bytes can be
    /// written is implementation-specific - Refer to the header file for the
    /// Driver implementation for details.
    /// The default case is that the driver writes what it can and returns
    /// immediately.
    ///
    /// Returns number of bytes written.
    ///
    /// NOTE that I have left the return type as 'int' even though the 'number
    /// of bytes read' can never be negative. This is just in case we decide
    /// we want a Driver to return an error code in the future...
    int32_t Write(const uint8_t* pbuffer, uint32_t count) override;

    /// Flush the UART output buffer. This will block until ALL queued data
    /// has been sent and the output buffer is empty.
    ///
    void Flush() override;

    /// Get the total size of the UART output buffer. Useful for Unit Tests.
    uint32_t GetTxSize() const override { return _TxBufferSize; }
    /// Get the total size of the UART output buffer. Useful for Unit Tests.
    uint32_t GetRxSize() const override { return _RxBufferSize; }

    /// Check the receive data buffer for available bytes to read.
    bool HasReceiveData() override;

    /// Set the bit rate on the UART
    /// Win32 UARTs always use pipes, so just assume the Set works
    /// For simulation purposes you will need to modify the
    /// appropriate HAL xml file to apply an actual setting
    bool SetBaudRate(uint32_t baudRate) override { return true; }

    // Win32UART does not use Tx buffer.
    // Return a large enough number so it doesn't effect anything.
    uint32_t AvailableTxSpace() override { return UINT8_MAX; }

private:
    static constexpr uint32_t _TxBufferSize = 1;
    static constexpr uint32_t _RxBufferSize = 256;
    uint8_t _txBuffer[_TxBufferSize];
    uint8_t _rxBuffer[_RxBufferSize];
    uint16_t _port;
    Win32USARTDataHandler& _dataHandler;
};

}
}
