/// Null implementation of an Ethernet driver
/// Does sweet f a
///

#pragma once

#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "HJHAL/EthernetDriver.h"

namespace HamJet {
namespace Drivers {

class NullEthernetDriver : public EthernetDriver
{
public:


    /// Constructor
    ///
    NullEthernetDriver() = default;

    /// Don't Start initialisation.
    ///
    ErrorNo Init( EthernetInterfaceConfig interfaceConfig, uint16_t macAddressHigh, uint32_t macAddressLow ) override
    {
        return ErrorOK;
    }

    /// Could be called periodically, if you feel like it
    ///
    void Tick() {}

    /// Get a nullptr
    ///
    uint8_t* NextTxBuffer( uint32_t& bufferLength ) override { return nullptr; }


    uint32_t MaxTxFrameSize() { return 0;  }

    /// Don't send the frame contained in the tx buffer
    /// But we'll say we did, hahaha
    ///
    ///
    ErrorNo StartTransmit( uint32_t frameLength ) override { return ErrorOK; }

    /// Get a zero
    ///
    uint32_t RxFrameLength() override { return 0; }

    /// Get a nullptr
    ///
    uint8_t* RxFrame( uint32_t offset, uint32_t& bufferLength ) override { return nullptr; }

    /// Do nothing at all
    ///
    void RxFrameFetched() override {}

    /// Prints nothing
    ///
    void DumpCounters() override {}

    /// Always say the link is up
    ///
    bool LinkIsUp() const override { return true; };

};

}
}
