/// Linux Pipe implementation of USART Driver.
/// This has two pipe names: one for rx data and the other for tx data.
/// Is really just a very thin USARTDriver wrapper over a LinuxPipeDriver
///
/// @file   LinuxUSARTOverPipeDriver.h
/// @date   18/08/2016
///

#ifndef __LINUXUSARTOVERPIPEDRIVER_H__
#define __LINUXUSARTOVERPIPEDRIVER_H__

// Includes
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <signal.h>

#include "HJHAL/USARTDriver.h"
#include "HJHAL/Extensions/LinuxPipeDriver.h"

#include "HamRTime/Blocking/Event.h"

// Types
namespace HamJet {
namespace Drivers
{
    class LinuxUSARTOverPipeDriver : public USARTDriver
    {
    public:

        /// Constructor
        ///
        /// @param  prxPipeName  Pipe name used for rx
        /// @param  ptxPipeName  Pipe name used for tx
        /// @param  prxEvent    Event used to signal data in the Rx Queue - may be 'nullptr'
        ///
        LinuxUSARTOverPipeDriver(const char *prxPipeName,
                                 const char *ptxPipeName,
                                 HamJet::RTE::Blocking::ISettable* prxEvent);

        /// @see USARTDriver::Read
        ///
        int Read(uint8_t* pbuffer, uint32_t count) override;

        /// @see USARTDriver::Write
        ///
        int Write(const uint8_t* pbuffer, uint32_t count) override;

        /// @see USARTDriver::Flush
        ///
        void Flush() override;

        /// @see USARTDriver::GetTxSize
        ///
        uint32_t GetTxSize() const override { return _pipeDriver.GetTxSize(); };

        /// @see USARTDriver::GetRxSize
        ///
        uint32_t GetRxSize() const override { return _pipeDriver.GetRxSize(); };

        /// @see USARTDriver::HasReceiveData
        ///
        bool HasReceiveData() override;

        /// Set the bit rate on the UART
        /// Linux UARTs always use pipes, so just assume the Set works
        /// For simulation purposes you will need to modify the
        /// appropriate HAL xml file to apply an actual setting
        virtual bool SetBaudRate( uint32_t baudRate ) override { return true; };

        // LinuxUART does not use Tx buffer.
        // Return a large enough number so it doesn't effect anything.
        uint32_t AvailableTxSpace() override { return UINT8_MAX; }

    private:
        LinuxPipeDriver _pipeDriver;
    };
}
}

#endif // __LINUXUSARTOVERPIPEDRIVER_H__
