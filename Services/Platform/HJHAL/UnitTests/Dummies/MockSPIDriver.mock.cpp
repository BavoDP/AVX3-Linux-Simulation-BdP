/// A mock implementation of a SPIMasterDriver for use in unit tests (in other projects).
///
/// @file   MockSPIDriver.mock.cpp
/// @date   21/07/2016
///

#include <stdint.h>

#include "HJHAL/Dummies/MockSPIDriver.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;

MockSPIDriver::MockSPIDriver(uint32_t dataLength)
    : _pcallback( nullptr )
{
    _dataLength = dataLength;
}

void MockSPIDriver::Tx(uint32_t data)
{
    uint8_t txd = (uint8_t)data;
    TxData.Add(&txd, 1);
}

bool MockSPIDriver::Tx( const uint8_t* pdata, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback )
{
    if ( _pcallback != nullptr )
    {
        // Async operation already in progress!
        return false;
    }
    _pcallback = pcallback;
    TxData.Add( pdata, ndata );
    return true;
}

uint32_t MockSPIDriver::Rx(uint32_t data, uint16_t delay_usec)
{
    (void)data;
    (void)delay_usec;
    uint8_t rxd = 0;
    if (RxData.Count() > 0)
    {
        RxData.Remove(&rxd, 1);
    }
    return rxd;
}

bool MockSPIDriver::Rx( uint8_t* pdata, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback )
{
    if ( _pcallback != nullptr )
    {
        // Async operation already in progress!
        return false;
    }
    _pcallback = pcallback;

    uint32_t bytesRead = HamJet::RTE::Math::Min( ndata, RxData.Count() );
    RxData.Remove( pdata, bytesRead );

    bool success = ( bytesRead == ndata );
    return success;
}

uint32_t MockSPIDriver::TxRx(uint32_t data, uint16_t delay_usec)
{
    (void)delay_usec;
    Tx(data);
    return Rx();
}

bool MockSPIDriver::TxRx( const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
        HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback )
{
    if ( _pcallback != nullptr )
    {
        // Async operation already in progress!
        return false;
    }
    _pcallback = pcallback;

    TxData.Add( ptxData, ndata );
    uint32_t bytesRead = HamJet::RTE::Math::Min( ndata, RxData.Count() );
    RxData.Remove( prxData, bytesRead );

    bool success = ( bytesRead == ndata );
    return success;
}

void MockSPIDriver::CompleteOperation( bool success )
{
    auto pcallback = _pcallback;
    _pcallback = nullptr;
    if ( pcallback != nullptr )
    {
        (*pcallback)( success );
    }
}
