/// A mock implementation of a SPIMasterDriver for use in unit tests (in other projects).
///
/// @file   MockSPIDriver.h
/// @date   21/07/2016
///

#ifndef __MOCKSPIDRIVER_H__
#define __MOCKSPIDRIVER_H__

#include <stdint.h>

#include "HJHAL/SPIMasterDriver.h"
#include "HamRTime/Collections/MinQueue.h"

namespace HamJet {
namespace Drivers
{
class MockSPIDriver : public SPIMasterDriver
{
public:
    // MasterSPIDriver mock implementation
    MockSPIDriver(uint32_t dataLength);

    /// @see SPIMasterDriver::Tx
    ///
    void Tx(uint32_t data) override;

    /// @see SPIMasterDriver::Tx
    ///
    bool Tx( const uint8_t* pdata, uint32_t ndata,
            HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;

    /// @see SPIMasterDriver::Rx
    ///
    uint32_t Rx(uint32_t data = 0, uint16_t delay_usec = 0) override;

    /// @see SPIMasterDriver::Rx
    ///
    bool Rx( uint8_t* pdata, uint32_t ndata,
            HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;

    /// @see SPIMasterDriver::TxRx
    ///
    uint32_t TxRx(uint32_t data, uint16_t delay_usec = 0) override;

    /// @see SPIMasterDriver::TxRx
    ///
    bool TxRx( const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
            HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback ) override;

public:
    /// Mock Interface:
    static const uint32_t RxBuffSize = 128;
    static const uint32_t TxBuffSize = 128;

    /// If an asynchronous operation is "in progress",
    /// call the callback to "complete" the operation.
    /// Note that in this mock the data is transferred immediately on calling
    /// Tx/Rx/TxRx
    ///
    void CompleteOperation( bool success );

    HamJet::RTE::Collections::ByteMinQueue<RxBuffSize> RxData;
    HamJet::RTE::Collections::ByteMinQueue<TxBuffSize> TxData;

private:
    HamJet::RTE::Patterns::IFunctor1<void, bool>* _pcallback;

};

} // namespace Drivers
} // namespace HamJet

#endif //__MOCKSPIDRIVER_H__