/// XSensXBus Message base class & specialised command and response classes
///
/// @file   XBusMessage.cpp
/// @date   25/06/2018
///

#include "XBusMessage.h"

using namespace HamJet::Drivers;

void CommandXBusMessage::Encode( XBusReducedFrame& frame ) const
{
    frame.Identifier = (uint8_t) MessageID;
    frame.DataLength = Length();
    PackData( frame.Data, XBusReducedFrame::DataCapacity );
    frame.SetCheckSum();
}


bool ResponseXBusMessage::Decode( XBusReducedFrame& frame )
{
    bool success = false;
    uint32_t expectedLength = Length();
    bool checkSumValid = frame.CheckSumIsValid();
    if ( ( frame.Identifier == MessageID ) &&
         ( frame.DataLength >= expectedLength ) &&
         ( frame.CheckSumIsValid() ) )
    {
        UnpackData( frame.Data, frame.DataLength );
        success = true;
    }
    return success;
}
