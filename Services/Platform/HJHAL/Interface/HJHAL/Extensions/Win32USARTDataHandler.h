/// A DataHandler for Win32 which uses a PipeDriver to send USART PipeMessages.
/// All Win32USARTDrivers read/write from/to this to get/set their value.
///
#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/ISettable.h"
#include "Win32FormattedPipeDriver.h"


// Defines

// Types
namespace HamJet {
namespace Drivers
{
class Win32USARTDataHandler : public HamJet::RTE::Comms::DataHandler
{
public:
    Win32USARTDataHandler( const char* ppipeName, HamJet::RTE::Blocking::ISettable* prxEvent, HamJet::RTE::Blocking::ISettable* pupEvent );
    virtual ~Win32USARTDataHandler();

    /// @see    DataHandler::Dispatch()
    ///
    bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

    /// @see    DataHandler::Connected()
    /// Do nothing - we assume for USART that if you weren't connected when the
    /// message was sent, the moment has passed
    ///
    void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override {};

    uint8_t Read(uint16_t port, uint8_t* pbuffer, uint32_t nvalues);
    /// Write nvalues from pbuffer to port.
    /// Returns number of bytes written.
    uint8_t Write( uint16_t port, const uint8_t* pbuffer, uint32_t nvalues );

    /// Returns true if the specified port has data in its Rx buffer
    ///
    bool HasRxData( uint16_t port );

private:
    static const uint32_t _RxBufferSize = 10240;

    struct USARTBuffer
    {
        uint8_t ReadPos;
        uint8_t WritePos;
        uint8_t RxBuffer[_RxBufferSize];
    };

    // NumUSARTs >= number of USART ports
    static const uint8_t _NumUSARTs = 8;
    USARTBuffer _buffers[_NumUSARTs];

    void WriteToBuffer( uint16_t port, uint8_t* pvalue, uint32_t nvalues );

    FormattedPipeDriver<HamJet::Protocols::IPCProtocol::UARTMessage>* _ppipeDriver;
    HamJet::RTE::Blocking::Reactor* _preactor;
    HANDLE _reactorThread;
    bool _notConnected;
};

}
}
