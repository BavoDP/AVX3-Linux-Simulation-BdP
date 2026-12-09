///
/// @file   MockCANFrameBufferPort.mock.cpp
/// @date   19/12/2017
///

// Includes
#include "HJDataLinkComms/Dummies/MockCANFrameBufferPort.h"

using namespace HamJet::Comms::DataLink;

// Test control
bool MockCANFrameBufferPort::mockedHasFrameBuffersToFetch = false;
bool MockCANFrameBufferPort::mockedHasFrameBuffersToSend = false;
bool MockCANFrameBufferPort::mockedSend = false;
CANFrameBuffer* MockCANFrameBufferPort::mockedBuffer = nullptr;
uint32_t MockCANFrameBufferPort::mockedFlushCalls = 0;
uint32_t MockCANFrameBufferPort::mockedSendCalls = 0;

// CANFrameBufferPort mock implementation
MockCANFrameBufferPort::MockCANFrameBufferPort()
{
}

bool MockCANFrameBufferPort::Send(CANFrameBuffer& frameBuffer)
{
    mockedSendCalls++;
    return mockedSend;
} // Send

CANFrameBuffer* MockCANFrameBufferPort::Fetch()
{
    return mockedBuffer;
} // Fetch

void MockCANFrameBufferPort::Flush()
{
    mockedFlushCalls++;
}

bool MockCANFrameBufferPort::HasFrameBuffersToFetch() const
{
    return mockedHasFrameBuffersToFetch;
}

///
bool MockCANFrameBufferPort::HasFrameBuffersToSend() const
{
    return mockedHasFrameBuffersToSend;
}

/// @see ICANFrameBufferPort::HasConnected
///
bool MockCANFrameBufferPort::HasCommsConnected() const
{
    return false;
}

uint32_t MockCANFrameBufferPort::FramesFetched() const
{
    return 0;
}

uint32_t MockCANFrameBufferPort::FramesSent() const
{
    return 0;
}

uint16_t MockCANFrameBufferPort::FramesUnsent() const
{
    return 0;
}

uint16_t MockCANFrameBufferPort::FramesUnfetched() const
{
    return 0;
}

void MockCANFrameBufferPort::DumpCounters() const
{

}

void MockCANFrameBufferPort::HasFrameBuffersToFetchWillReturn(bool mockedState)
{
    mockedHasFrameBuffersToFetch = mockedState;
}

void MockCANFrameBufferPort::HasFrameBuffersToSendWillReturn(bool mockedState)
{
    mockedHasFrameBuffersToSend = mockedState;
}

void MockCANFrameBufferPort::SendWillReturn(bool mockedState)
{
    mockedSend = mockedState;
}

void MockCANFrameBufferPort::FetchWillReturn(CANFrameBuffer* buffer)
{
    mockedBuffer = buffer;
}

uint32_t MockCANFrameBufferPort::FlushCalls()
{
    return mockedFlushCalls;
}

uint32_t MockCANFrameBufferPort::SendCalls()
{
    return mockedSendCalls;
}