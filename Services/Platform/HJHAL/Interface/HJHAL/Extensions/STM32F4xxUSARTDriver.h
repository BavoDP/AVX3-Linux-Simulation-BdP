/// STM32F4xx implementation of UART Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/USARTDriver.h"

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Collections/MinQueue.h"
#include "HamRTime/Utilities/LeakyBucket.h"

// Types
namespace HamJet::Drivers
{
    // Forward Declaration of USART Register structure.
    // We do this in this manner as the user of the Driver doesn't need to know
    // about the register structure - that's the whole point of having a Driver.
    struct USARTRegisters;


    /// Interface to the UART implementation.
    ///
    class STM32F4xxUSARTDriver : public USARTDriver
    {
    public:
        enum class Port : uint32_t
        {
            USART1 = 0x40011000,
            USART2 = 0x40004400,
            USART3 = 0x40004800,
            UART4 = 0x40004C00,
            UART5 = 0x40005000,
            USART6 = 0x40011400,
            UART7 = 0x40007800,
            UART8 = 0x40007C00,
            Invalid = 0
        };

        /// STM32F4xxUSARTDriver Constructor
        ///
        /// @param  port        USART peripheral to use
        /// @param  prxEvent    Event used to signal data in the Rx Queue - may be 'nullptr'
        /// @param  baudRate    Baud Rate to use
        /// @param  rxBuffer    A buffer to take and use for recieve data. Must live as long as the driver.
        /// @param  txBuffer    A buffer to take and use for transmit data. Must live as long as the driver.
        /// @param  config      (defaulted) UART configuration
        ///
        STM32F4xxUSARTDriver(STM32F4xxUSARTDriver::Port port,
                            HamJet::RTE::Blocking::ISettable* prxEvent,
                            uint32_t baudRate,
                            HamJet::RTE::Collections::BaseMinQueue<uint8_t>& rxBuffer,
                            HamJet::RTE::Collections::BaseMinQueue<uint8_t>& txBuffer,
                            USARTDriver::Config config =USARTDriver::Config::DefaultConfig);

        /// Read up to the specified number of bytes from the UART input buffer.
        /// If there are less than the requested number of bytes available - the
        /// driver reads what is there and returns immediately.
        ///
        /// Returns number of bytes read.
        int Read(uint8_t* pbuffer, uint32_t count) override;

        /// Write the specified number of bytes to the UART output buffer and send.
        /// If less than the specified number of bytes can be written - the driver
        /// writes what it can and returns immediately.
        ///
        /// Returns number of bytes written.
        int Write(const uint8_t* pbuffer, uint32_t count) override;

        /// Flush the UART output buffer. This will block until ALL queued data
        /// has been sent and the output buffer is empty.
        void Flush() override;

        /// Get the total size of the UART output buffer. Useful for Unit Tests.
        uint32_t GetTxSize() const override { return _txBuffer.Capacity(); };
        /// Get the total size of the UART output buffer. Useful for Unit Tests.
        uint32_t GetRxSize() const override { return _rxBuffer.Capacity(); };

        /// Check the receive data buffer for available bytes to read.
        bool HasReceiveData() override;

        /// Set the bit rate on the UART
        bool SetBaudRate(uint32_t baudRate) override;

        /// Get the available space in Tx buffer
        uint32_t AvailableTxSpace() override;

        /// @see USARTDriverDiagnostics::HasFault
        bool HasFault() const override;

    protected:
        // PENDING:(NE:) These numbers are pretty arbitrary but were
        // chosen so that the leaky bucket will fault if the error occurs
        // more than one in ten transmits / receives on average
        static const uint32_t _LeakyBucketIncrement = 20;
        static const uint32_t _LeakyBucketDecrement = 2;

        // ISR Priorities (Priority 0 = highest; 15 = lowest)
        static const uint32_t _PrePriority = 1;
        static const uint32_t _SubPriority = 3;

        USARTRegisters& _usartBase;

        /// The Receive Data Buffer
        RTE::Collections::BaseMinQueue<uint8_t>& _rxBuffer;
        /// The Transmit Data Buffer
        RTE::Collections::BaseMinQueue<uint8_t>& _txBuffer;

        HamJet::RTE::Utilities::SimpleLeakyBucket _rxOverrunBucket;
        HamJet::RTE::Utilities::SimpleLeakyBucket _txOverrunBucket;
        HamJet::RTE::Utilities::SimpleLeakyBucket _receiveErrorBucket;

        // Whether to switch the bit order (peripheral is LSBitFirst)
        bool _msBitFirst;

    private:


        static uint32_t DetermineBRR(uint32_t clock, uint32_t baud, bool& over8Required);
        static uint32_t DetermineCR1(USARTDriver::Config config);
        static uint32_t DetermineCR2(USARTDriver::Config config);
        static uint32_t DetermineCR3(USARTDriver::Config config);

    public:
        // These members are public only for access from ISRs.

        // Instance-specific IRQ Handler.
        // Virtual so it can be over-ridden by other Drivers (such as a "DMAed" one).
        virtual void IsrFunc();

        // Store a pointer to these objects statically for access from the ISRs.
        static STM32F4xxUSARTDriver* _pusart1;
        static STM32F4xxUSARTDriver* _pusart2;
        static STM32F4xxUSARTDriver* _pusart3;
        static STM32F4xxUSARTDriver* _puart4;
        static STM32F4xxUSARTDriver* _puart5;
        static STM32F4xxUSARTDriver* _pusart6;
        static STM32F4xxUSARTDriver* _puart7;
        static STM32F4xxUSARTDriver* _puart8;
    };
}
