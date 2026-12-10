/// A DataHandler for Linux which uses a PipeDriver to send and receive SPI PipeMessages.
/// All LinuxSPIDrivers write to this to set SPI values.
///
#pragma once

// Includes
#include <stdint.h>

#include "LinuxIOHWDataHandler.h"


// Defines

// Types
namespace HamJet {
namespace Drivers
{
class LinuxSPIDataHandler : public HamJet::RTE::Comms::DataHandler
{
public:
    explicit LinuxSPIDataHandler( LinuxIOHWDataHandler& ioDataHandler );
    virtual ~LinuxSPIDataHandler();

    /// @see    DataHandler::Dispatch()
    ///
    bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

    /// @see    DataHandler::Connected()
    /// Do nothing - we assume for SPI that if you weren't connected when the
    /// message was sent, the moment has passed
    ///
    void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override {};


    uint8_t Tx( uint16_t port, const uint8_t* pbuffer, uint32_t nvalues );
    uint8_t Rx( uint16_t port, uint8_t* pbuffer, uint32_t nvalues );

private:
    static const uint32_t _RxBufferSize = 10240;
    struct SPIBuffer
    {
        volatile uint8_t ReadPos;
        volatile uint8_t WritePos;
        uint8_t RxBuffer[_RxBufferSize];
    };

    static const uint8_t _NumSPIs = 8;
    SPIBuffer _buffers[_NumSPIs];

    void WriteToBuffer( uint16_t port, uint8_t *pvalue, uint32_t nvalues );

    FormattedPipeDriver<HamJet::Protocols::IPCProtocol::SPIMessage>* _ppipeDriver;
};

}
}
