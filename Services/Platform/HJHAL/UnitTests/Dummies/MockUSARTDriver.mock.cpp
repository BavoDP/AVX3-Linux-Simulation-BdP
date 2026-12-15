/// A mock implementation of a USARTDriver for use in unit tests (in other projects).
///

#include <stdint.h>

#include "HJHAL/Dummies/MockUSARTDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;

// CANDriver mock implementation
MockUSARTDriver::MockUSARTDriver() : USARTDriver(nullptr)//, _rxData(), _txData()
{
    RxOverruns = 0;
    ReceiveErrors = 0;
    TxOverruns = 0;
}

int32_t MockUSARTDriver::Read(uint8_t* pbuffer, uint32_t count)
{
    uint32_t got = 0;
    while (count > got && !RxData.IsEmpty())
    {
        *pbuffer++ = *RxData.Tail();
        RxData.Dequeue();
        ++got;
    }
    return got;
}

int32_t MockUSARTDriver::Write(const uint8_t* pbuffer, uint32_t count)
{
    auto roomLeft = TxBuffSize - 1 - TxData.Count();
    auto result = TxData.Add(pbuffer, count);

    // Tx Over-run - Record
    if (result < count)
    {
        TxOverruns += count - result;
    }
    Wrote += result;
    return result;
}

void MockUSARTDriver::Flush()
{
    while (!TxData.IsEmpty())
    {
        TxData.Dequeue();
    }
}

bool MockUSARTDriver::HasReceiveData()
{
    return !RxData.IsEmpty();
}
