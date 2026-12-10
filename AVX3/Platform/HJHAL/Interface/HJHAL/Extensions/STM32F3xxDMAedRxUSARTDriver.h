/// STM32F3xx implementation of a DMAed Rx USART Driver.
///
/// @file   STM32F3xxDMAedRxUSARTDriver.h
/// @date   14/12/2016
///

#ifndef __STM32F3xxDMAEDRXUSARTDRIVER_H__
#define __STM32F3xxDMAEDRXUSARTDRIVER_H__

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxUSARTDriver.h"
#include "HJHAL/Extensions/STM32F3xxDMADriver.h"

// Types
namespace HamJet {
namespace Drivers
{
    class STM32F3xxDMAedRxUSARTDriver : public STM32F3xxUSARTDriver
    {
    public:

        /// STM32F3xxDMAedRxUSARTDriver Constructor
        ///
        /// @param  port        USART peripheral to use
        /// @param  baudRate    Baud Rate to use
        /// @param  rxBuffer    A buffer to take and use for recieve data. Must live as long as the driver.
        /// @param  txBuffer    A buffer to take and use for transmit data. Must live as long as the driver.
        /// @param  config      USART configuration
        ///
        STM32F3xxDMAedRxUSARTDriver(STM32F3xxUSARTDriver::Port port,
                                        uint32_t baudRate,
                                        HamJet::RTE::Collections::BaseMinQueue<uint8_t>& rxBuffer,
                                        HamJet::RTE::Collections::BaseMinQueue<uint8_t>& txBuffer,
                                        USARTDriver::Config config = USARTDriver::Config::DefaultConfig);

        /// Read up to the specified number of bytes from the UART input buffer.
        /// If there are less than the requested number of bytes available - the
        /// driver reads what is there and returns immediately.
        ///
        /// Returns number of bytes read.
        int Read(uint8_t* pbuffer, uint32_t count) override;

        /// Check the receive data buffer for available bytes to read.
        bool HasReceiveData() override;

    private:
        HamJet::Drivers::STM32F3xxDMADriver* _pdmaRx;
        volatile uint32_t* _pdmaRxCNDTR;

    public:
        // These members are public only for access from ISRs.

        // Instance-specific IRQ Handler.
        void IsrFunc() override;
    };
}
}

#endif // __STM32F3xxDMAEDRXUSARTDRIVER_H__
