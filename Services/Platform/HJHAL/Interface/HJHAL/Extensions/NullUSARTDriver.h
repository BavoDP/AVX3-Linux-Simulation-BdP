/// NULL implementation of USART Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/USARTDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class NullUSARTDriver : public USARTDriver
    {
    public:
        NullUSARTDriver( )
            : USARTDriver(nullptr)
        {}

        int32_t Read(uint8_t* pbuffer, uint32_t count) override { return 0; }

        int32_t Write(const uint8_t* pbuffer, uint32_t count) override { return count; }

        void Flush() override {};

        uint32_t GetTxSize() const override { return 0; }
        uint32_t GetRxSize() const override { return 0; }

        bool HasReceiveData() override { return false; }

        bool SetBaudRate(uint32_t baudRate) override { return true; }

        uint32_t AvailableTxSpace() override { return GetTxSize(); }

    };
}
}
