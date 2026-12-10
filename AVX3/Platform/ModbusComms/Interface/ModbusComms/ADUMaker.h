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

#pragma once

#include "ModbusComms/ADU.h"

namespace HamJet {
namespace Comms {
namespace Modbus
{

/// ADUMaker attempts to form ADUs from the TCP byte stream.
class ADUMaker
{
public:

    /// Constructor
    ///
    /// @param pbuffer     Pointer to a buffer to use to cache data when a segment
    ///                    contains a partial ADU.
    /// @param bufferSize  Length of pdata in bytes
    ///
    ADUMaker( uint8_t* pbuffer, uint32_t bufferSize ) :
        _pbuffer( pbuffer ), _bufferSize( bufferSize ), _bufferIndex( 0 )
    {
    }

    /// Attempt to make an ADU from the given data. If the ADUMaker's internal
    /// data buffer is empty, it will try to form an ADU using the data from pdata
    /// directly, without copying to the internal bufffer. If a partial frame
    /// is detected, it is copied to the ADUMaker's internal buffer, and
    /// subsequent calls to TryMakeADU will attempt to continue the ADU. The
    /// bytesProcessed parameter will be set to the number of bytes used by the
    /// ADUMaker. If this is less than the input dataLength the caller should
    /// call TryMakeADU again with pdata pointing to (pdata + bytesProcessed )
    /// and a fresh ADU as it may be possible to make another ADU.
    ///
    /// @param pdata           Pointer to the data to try to make an ADU from
    /// @param dataSize        Length of pdata in bytes
    /// @param adu             Reference to an empty ADU to be populated
    /// @param bytesProcessed  How many bytes from the input were processed
    ///
    /// @return  True if a valid ADU was made (contained in param adu), false otherwise.
    ///
    bool TryMakeADU( uint8_t* pdata, uint32_t dataSize, ADU& adu, uint32_t& bytesProcessed );

    /// Clear out any partially created ADUs. This will drop any ADU that has been partially processed,
    /// effectively giving up on making an ADU out of it. The next call to TryMakeADU will start from a
    /// clean slate.
    ///
    void Clear();

private:
    uint8_t* _pbuffer;
    uint32_t _bufferSize;
    uint32_t _bufferIndex;
};

}
}
}
