/// Modbus ADU Maker
///
/// TCP is a stream based protocol. The TCPClient calls its DataReceived
/// callback with discrete segments of data, but the segmentation depends on
/// the TCP/IP stack and does not necessarily correspond to Modbus ADU
/// boundaries. So one segment of bytes may contain part of an ADU, or a whole
/// ADU, or multiple ADUs. Modbus ADUs contain a Length field which can be used
/// to determine the boundaries between ADUs, although unfortunately they do
/// not contain any kind of Sync pattern, so if you loose your place in the
/// stream you're unlikely to find it again. However TCP assigns a sequence
/// number to each byte so we trust the TCP client to send us all bytes in
/// order, or reset the connection if it cannot do this.
///
/// This class receives bytes from a stream and attempts to create ADUs
///

#include "ModbusComms/ADUMaker.h"
#include "HamRTime/Math/Math.h"

#include <cstring>

using namespace HamJet::Comms::Modbus;
using namespace HamJet::RTE::Math;

bool ADUMaker::TryMakeADU( uint8_t* pdata, uint32_t dataLength, ADU& adu, uint32_t& nextADUIndex )
{
    bool validADU = false;
    if ( _bufferIndex != 0 )
    {
        // Already have some data buffered. Does the new data complete an ADU?
        uint32_t freeBufferSpace = _bufferSize - _bufferIndex;
        if ( dataLength > freeBufferSpace )
        {
            // Bugger, We must have got out of sync somehow (remote sending garbage?)
            // Reset the buffer and hope we pick up the start of a new ADU next time
            _bufferIndex = 0;
            nextADUIndex = dataLength;
        }
        else
        {
            memcpy( _pbuffer + _bufferIndex, pdata, dataLength );
            auto result = adu.Initialise( _pbuffer, dataLength + _bufferIndex );
            if ( result == ADU::InitialisationResult::OK )
            {
                // Made an ADU!
                validADU = true;
                // Reset the buffer and tell the caller how much data to try again with
                nextADUIndex = adu.EncodedADULength() - _bufferIndex;
                _bufferIndex = 0;
            }
            else if ( result == ADU::InitialisationResult::InsufficientData )
            {
                // All the data is in our buffer, but not yet a complete ADU
                nextADUIndex = dataLength;
                _bufferIndex += dataLength;
            }
            else
            {
                // Invalid protocol or otherwise invalid
                // The data is likely garbage so clear the buffer and reject ALL the data
                nextADUIndex = dataLength;
                _bufferIndex = 0;
            }
        }
    }
    else
    {
        // No data buffered
        // Try making an ADU using the passed data without copying it to our buffer
        auto result = adu.Initialise( pdata, dataLength );
        if ( result == ADU::InitialisationResult::OK )
        {
            validADU = true;
            nextADUIndex = adu.EncodedADULength();
        }
        else if ( result == ADU::InitialisationResult::InsufficientData )
        {
            // No ADU yet, buffer for next time
            uint32_t freeBufferSpace = _bufferSize - _bufferIndex;
            if ( dataLength > freeBufferSpace )
            {
                // Bugger, We must have got out of sync somehow, or our buffer is too small
                _DEBUG_ASSERT_( false );
                // Reset the buffer and hope we pick up the start of a new ADU next time
                _bufferIndex = 0;
                nextADUIndex = dataLength;
            }
            else
            {
                memcpy( _pbuffer, pdata, dataLength );
                _bufferIndex = dataLength;
                nextADUIndex = dataLength;
            }
        }
        else
        {
            // Invalid protocol or otherwise invalid
            // The data is likely garbage so clear the buffer and reject ALL the data
            nextADUIndex = dataLength;
            _bufferIndex = 0;
        }
    }
    return validADU;
}

void ADUMaker::Clear()
{
    _bufferIndex = 0;
}
