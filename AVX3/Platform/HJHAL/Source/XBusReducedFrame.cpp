/// Reduced XBus Frame structure definition. Analogous to CANFrame or NILFrame.
///
/// @file   ReducedXBusFrame.h
/// @date   25/06/2018
///

#include "XBusReducedFrame.h"

using namespace HamJet::Drivers;

void XBusReducedFrame::SetCheckSum()
{
    uint8_t sumBytes = 0xFF + Identifier + DataLength;
    // If all message bytes excluding the preamble are summed and the lower byte value of the result equals zero,
    // the message is valid and it may be processed. The checksum value of the message should be included in the summation
    // i.e. Checksum should be (0x100 - Sum(bytes) & 0xFF)
    //
    // Sum(bytes) INCLUDES the BusID which is not included in ReducedXBus and is assumed to be 0xFF
    for ( uint32_t i = 0; i < DataLength; i++ )
    {
        sumBytes += Data[i];
    }
    uint8_t checksum = 0x00 - sumBytes;
    Data[DataLength] = checksum;
}

bool XBusReducedFrame::CheckSumIsValid() const
{
    uint8_t sumBytes = 0xFF + Identifier + DataLength;
    // If all message bytes excluding the preamble are summed and the lower byte value of the result equals zero,
    // the message is valid and it may be processed. The checksum value of the message should be included in the summation
    // i.e. Checksum should be (0x100 - Sum(bytes) & 0xFF)
    //
    // Sum(bytes) INCLUDES the BusID which is not included in ReducedXBus and is assumed to be 0xFF
    for ( uint32_t i = 0; i < DataLength+1u; i++ )
    {
        sumBytes += Data[i];
    }
    return ( ( sumBytes & 0xFF ) == 0 );
}
