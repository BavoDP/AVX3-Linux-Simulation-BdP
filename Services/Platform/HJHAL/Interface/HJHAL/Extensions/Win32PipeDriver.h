///
/// An implementation of a pipe driver for Win32, used for sending and receiving raw bytes
/// over a named pipe.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PipeDriver.h"

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Extensions/Blocking/Win32EventHandler.h"
#include "HamRTime/Extensions/Blocking/Win32Reactor.h"
#include "HamRTime/Extensions/Comms/Win32DataHandler.h"
#include "HamRTime/Extensions/Comms/Win32ClientPipe.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class Win32PipeDriver : public PipeDriver, public HamJet::RTE::Comms::DataHandler
    {
    public:
        /// Constructor
        ///
        /// @param  ppipeName   Pipe name
        /// @param  prxEvent    Event used to signal data in the Rx Queue - may be 'nullptr'
        /// @param  mode        The method in which data is read from the pipe.
        ///
        Win32PipeDriver( const char* ppipeName, HamJet::RTE::Blocking::ISettable* prxEvent, HamJet::RTE::Comms::ClientPipe::ReadMode mode );

        ~Win32PipeDriver();

        /// @see    DataHandler::Dispatch()
        ///
        bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

        /// @see    DataHandler::Connected()
        ///
        void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override {};

        /// @see PipeDriver::Read
        ///
        uint32_t Read( uint8_t* pbuffer, uint32_t count ) override;

        /// @see PipeDriver::Write
        ///
        uint32_t Write( const uint8_t* pbuffer, uint32_t count ) override;

        /// @see PipeDriver::Flush
        ///
        void Flush() override;

        /// @see PipeDriver::GetTxSize
        ///
        uint32_t GetTxSize() const override { return _TxBuffSize; };

        /// @see PipeDriver::GetRxSize
        ///
        uint32_t GetRxSize() const override { return _RxBuffSize; };

        /// @see PipeDriver::HasReceiveData
        ///
        bool HasReceiveData() override;

    protected:
        HamJet::RTE::Comms::ClientPipe _pipe;
        HamJet::RTE::Blocking::ISettable* _prxEvent;

        void StartReactor();

        HamJet::RTE::Blocking::Reactor * _preactor;

    private:
        HANDLE _reactorThread;
        // TXBuffer isn't used but this is good enough
        static const uint32_t _TxBuffSize = 2048;
        // RXBuffer is quite large as there can be quite a high volume of traffic coming back from the GUI
        static const uint32_t _RxBuffSize = 10240;
        // RX circular buffer management.
        // PENDING: This could be refactored to common circular buffer code
        // used in Win32PipeDriver and Win32USARTDataHandler.
        uint16_t _rxReadPos;
        uint16_t _rxWritePos;
        uint8_t  _rxBuffer[_RxBuffSize];
    };

// Global data

// Macros

// Functions

}
}
