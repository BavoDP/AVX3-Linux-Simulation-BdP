///
/// A Pipe driver that sends its data over a Socket.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PipeDriver.h"
#include "HJHAL/Extensions/LinuxSocketDriver.h"

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Extensions/Blocking/LinuxEventHandler.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{

    class LinuxPipeOverSocketDriver : public PipeDriver, public HamJet::RTE::Blocking::EventHandler
    {
    public:
        /// Constructor
        ///
        /// @param  socket      A reference to the Socket the pipe is running over
        /// @param  prxEvent    Event used to signal data in the Rx Queue - may be 'nullptr'
        ///
        LinuxPipeOverSocketDriver( HamJet::Drivers::LinuxSocketDriver& socket, HamJet::RTE::Blocking::ISettable* prxEvent );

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

        /// @see EventHandler::FileDescriptor
        ///
        int32_t FileDescriptor() const override;

        /// @see EventHandler::HandleEvent
        ///
        void HandleEvent() override;

    private:
        HamJet::Drivers::LinuxSocketDriver& _socket;
        HamJet::RTE::Blocking::ISettable* _prxEvent = nullptr;

        /// There is no TxBuffer because we write directly into the fd, but
        /// we need the size anyway. Size for a SOCK_STREAM doesn't really matter.
        static const uint32_t _TxBuffSize = 2048;
        static const uint32_t _RxBuffSize = 2048;

        /// Read buffer management.
        uint32_t _rxReadPos;
        uint32_t _rxHolding;
        uint8_t _rxBuffer[_RxBuffSize];

        void CheckRxBuffer();

    public:
        // Callback for event on rx pipe.
        void RxEvent();
    };

    // Global data

    // Macros

    // Functions

}
}

// namespace Drivers
// namespace HamJet
