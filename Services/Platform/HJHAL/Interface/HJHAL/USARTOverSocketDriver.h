/// Implementation of USART Driver over a Socket.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/USARTDriver.h"
#include "HJHAL/SocketDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class USARTOverSocketDriver : public USARTDriver
    {
    public:
        explicit USARTOverSocketDriver( SocketDriver& socket );

        virtual ~USARTOverSocketDriver() = default;

        /// @see USARTDriver::Read
        ///
        int32_t Read(uint8_t* pbuffer, uint32_t count) override;

        /// @see USARTDriver::Write
        ///
        int32_t Write(const uint8_t* pbuffer, uint32_t count) override;

        /// @see USARTDriver::Flush
        ///
        void Flush() override {}

        /// @see USARTDriver::GetTxSize
        ///
        /// Report the size we can actually handle, taking into account the possible Socket Header
        ///
        uint32_t GetTxSize() const override { return _BufferSize - SocketDriver::MaximumHeaderSize; }

        /// @see USARTDriver::GetRxSize
        ///
        /// Report the size we can actually handle, taking into account the possible Socket Header
        ///
        uint32_t GetRxSize() const override { return _BufferSize - SocketDriver::MaximumHeaderSize; }

        /// @see USARTDriver::HasReceiveData
        ///
        bool HasReceiveData() override;

        /// @see USARTDriver::SetBaudRate
        ///
        /// This USART does not have a relevant BaudRate, so just assume the Set works
        /// For simulation purposes you will need to modify the
        /// appropriate HAL xml file to apply an actual setting
        ///
        bool SetBaudRate(uint32_t baudRate) override { return true; }

        /// @see USARTDriver::AvailableTxSpace
        ///
        /// Return a large enough number so it doesn't affect anything.
        ///
        uint32_t AvailableTxSpace() override { return UINT8_MAX; }

    private:
        SocketDriver& _socket;

        static const int _BufferSize = 512 + SocketDriver::MaximumHeaderSize;
        uint8_t _buffer[_BufferSize];
        uint32_t _writeIndex;
        uint32_t _readIndex;
    };
}
}
