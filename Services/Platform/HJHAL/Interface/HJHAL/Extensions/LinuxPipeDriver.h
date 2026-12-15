/// Linux PipeDriver implementation.
/// This has two pipes: one for rx data and the other for tx data.
///
/// @file   LinuxPipeDriver.h
/// @date   18/08/2016
///

#ifndef __LINUXPIPEDRIVER_H__
#define __LINUXPIPEDRIVER_H__

// Includes
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include "HJHAL/PipeDriver.h"

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Extensions/Blocking/LinuxEventHandler.h"

// Types
namespace HamJet {
namespace Drivers
{

    class LinuxPipeDriver : public PipeDriver, public HamJet::RTE::Blocking::EventHandler
    {
    public:
        /// Constructor
        /// All of these pointers are safe to be nullptr, with the corresponding loss of functionality.
        ///
        /// @param  prxPipeName  Pipe name used for rx
        /// @param  ptxPipeName  Pipe name used for tx
        /// @param  prxEvent    Event used to signal data in the Rx Queue - may be 'nullptr'
        ///
        LinuxPipeDriver(const char *prxPipeName,
                        const char *ptxPipeName,
                        HamJet::RTE::Blocking::ISettable* prxEvent);

        /// @see PipeDriver::Read
        ///
        uint32_t Read(uint8_t* pbuffer, uint32_t count) override;

        /// @see PipeDriver::Write
        ///
        uint32_t Write( const uint8_t* pbuffer, uint32_t count ) override;

        /// @see PipeDriver::Flush
        ///
        void Flush() override;

        /// @see PipeDriver::GetTxSize
        ///
        uint32_t GetTxSize() const override { return TxBuffSize; };

        /// @see PipeDriver::GetRxSize
        ///
        uint32_t GetRxSize() const override { return RxBuffSize; };

        /// @see PipeDriver::HasReceiveData
        ///
        bool HasReceiveData() override;
        
        /// @see EventHandler::FileDescriptor
        ///
        int32_t FileDescriptor() const override;
        
        /// @see EventHandler::HandleEvent
        ///
        void HandleEvent() override;

    private:
        /// Create and connect to the RX pipe
        ///
        void ConnectPipe();
        
        HamJet::RTE::Blocking::ISettable* _prxEvent;
        /// RxBufferSize is actually used to make a buffer of that size
        static const uint32_t RxBuffSize = 2048;
        /// There is no TxBuffer because we write directly into the fd, but
        /// we need the size anyway. Writes that are smaller than
        /// a page (~4k) will be atomic. Thereore we make TxBufferSize smaller
        /// than that.
        static const uint32_t TxBuffSize = 2048;

        /// Read buffer management.
        uint32_t _rxReadPos;
        uint32_t _rxHolding;
        uint8_t  _rxBuffer[RxBuffSize];

        // Local copy of pipe name
        char* _prxPipeName;
        char* _ptxPipeName;
        int32_t _rxPipeHandle;
        int32_t _txPipeHandle;

    private:
        void CheckRxBuffer();

    public:
        // Callback for when we have data in our rx buffer.
        void RxEvent();
    };
}
}

#endif
