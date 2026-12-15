/// A mock implementation of a CANDriver for use in unit tests.
///
/// @file   MockCANDriver.cpp
/// @date   14/12/2015
///

#include "HJHAL/Dummies/MockCANDriver.h"

using namespace HamJet::Drivers;

// CANDriver mock implementation
MockCANDriver::MockCANDriver() : CANDriver(nullptr, nullptr), TransmittedFrames(TransmittedFrameCapacity)
{
    InitMockedFrame();
}

bool MockCANDriver::Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame )
{
    if ( _sendTemporaryReturnCount != 0 )
    {
        _sendTemporaryReturnCount--;
        if ( _sendTemporaryReturnCount == 0 )
        {
            _sendWillReturn = _sendWillFinallyReturn;
        }
    }
    if ( _sendWillReturn == true )
    {
        TransmittedFrames.Add( frame );
        Transmitted++;
    }
    return _sendWillReturn;

} // Send

bool MockCANDriver::Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame )
{
    // Create CANFrame
    if ( _fetchWillReturn == true )
    {
        frame = _frame;
        ReceivedAndQueued++;
    }
    else
    {
        // shut the compiler up
        (void)frame;
    }
    return _fetchWillReturn;
} // Fetch

bool MockCANDriver::HasFramesToFetch()
{
    return _hasFramesToFetch;
} // HasFramesToFetch


void MockCANDriver::DumpCounters()
{

}

void MockCANDriver::ApplyFilter( CANFrameFilter filter )
{
    // Not implemented as we don't need it here
    (void)filter;
}

// Mock control functions
void MockCANDriver::SendWillReturn( bool value )
{
    _sendTemporaryReturnCount = 0;
    _sendWillReturn = value;
}

void MockCANDriver::SendWillReturnNTimesAndThen( bool tempValue, uint32_t n, bool finalValue )
{
    // The Send function will stop sending the tempValue when this hits zero
    // rather than the time after it hits zero. So add one here to offset this.
    _sendTemporaryReturnCount = n + 1;
    _sendWillReturn = tempValue;
    _sendWillFinallyReturn = finalValue;
}

void MockCANDriver::HasFramesToFetchWillReturn(bool value)
{
    _hasFramesToFetch = value;
}

void MockCANDriver::FetchWillReturn(bool value)
{
    _fetchWillReturn = value;
}

void MockCANDriver::InitMockedFrame()
{
    _frame.SetIdentifier( 0 );
    _frame.SetDLC( 4 );
    _frame.Data()[0] = 10;
    _frame.Data()[1] = 20;
    _frame.Data()[2] = 30;
    _frame.Data()[3] = 40;
    _frame.Data()[4] = 50;
    _frame.Data()[5] = 60;
    _frame.Data()[6] = 70;
    _frame.Data()[7] = 80;
}

void MockCANDriver::SetMockedFrame(uint32_t identifier, uint8_t dlc, uint8_t* data)
{
    _frame.SetIdentifier( identifier );
    if ( data != nullptr )
    {
        _frame.SetData( data, dlc );
    }
}

void MockCANDriver::SetMockedFrameTimeStamp(uint32_t timeStamp)
{
    _frame.SetTimeStamp( timeStamp );
}