/// A mock implementation of a USARTDriver for use in unit tests (in other projects).
///

#pragma once

#include <stdint.h>
#include <string.h>

#include "HJHAL/USARTDriver.h"
#include "HamRTime/Collections/MinQueue.h"

namespace HamJet {
namespace Drivers
{
class MockUSARTDriver : public USARTDriver
{
public:
    // USARTDriver mock implementation
    MockUSARTDriver();

    /// @see USARTDriver::Read
    ///
    int32_t Read(uint8_t* pbuffer, uint32_t count) override;

    /// @see USARTDriver::Write
    ///
    int32_t Write(const uint8_t* pbuffer, uint32_t count) override;

    /// @see USARTDriver::Flush
    ///
    void Flush() override;

    /// @see USARTDriver::GetTxSize
    ///
    uint32_t GetTxSize() const override { return TxBuffSize; }

    /// @see USARTDriver::GetRxSize
    ///
    uint32_t GetRxSize() const override { return RxBuffSize; }

    /// @see USARTDriver::HasReceiveData
    ///
    bool HasReceiveData() override;

    /// @see USARTDriver::SetBaudRate
    /// Do nothing here.
    ///
    virtual bool SetBaudRate( uint32_t baudRate ) { return true; };

    /// @see USARTDriver::AvailableTxSpace
    ///
    uint32_t AvailableTxSpace() override { return TxData.Available(); }

public:
    /// Mock Interface:
    static const uint32_t TxBuffSize = 256;
    static const uint32_t RxBuffSize = 128;

    HamJet::RTE::Collections::ByteMinQueue<TxBuffSize> TxData;
    HamJet::RTE::Collections::ByteMinQueue<RxBuffSize> RxData;

    uint32_t Wrote;

};
}
}
