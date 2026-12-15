/// Tools for converting from bytes to NIL frames.
/// DecodeFrame function recieves one byte at a time and attempts to construct a frame, 
/// returning true once a valid frame has been built.
/// EncodeFrame converts a frame to a byte array.
///
/// @file   NILEncoderDecoder.cpp
/// @date   05/04/16
///

// Includes
#include <cstring>
#include "BaseProtocol/NILEncoderDecoder.h"
#include "BaseProtocol/NILChecksum.h"
#include "HamRTime/Utilities/BitConverter.h"

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
    /// Decode NILFrames from a stream of bytes by recieving one
    /// byte at a time and working through a state machine to construct a frame.
    /// Will return true once a valid frame has been built.
    ///
    bool NILEncoderDecoder::DecodeByte(uint8_t byte, uint16_t &receiveErrors)
    {
        uint8_t index = 0;
        bool haveData = true;
        bool readFromInput = true;

        uint8_t ch;

        // While we have data to process, go through state machine.
        // Even though we are receiving one byte at a time, we may have to
        // go back and read from our buffer in the case of an error
        while (haveData)
        {
            if (readFromInput)
            {
                ch = byte;
            }
            else
            {
                ch = _rxCopy[index++];
            }

            // Process byte with state machine
            switch (_state)
            {
            case Sync:
                if (ch == NIL::SyncByte)
                {
                    _state = Ident;
                }
                break;

            case Ident:
                // Length of arbitrator and data
                _length = ch & NIL::IdentLengthMask;

                // Length of ident, sequence number, timestamp, arbitrator and data
                _total = 1 + 2 + 4 + _length;

                if (ch == NIL::SyncByte)
                {
                    // Special case - Multiple syncs in a row keeps us at Ident.
                    // Sync (0xAA) is NOT a valid Ident (well, not any more) as parity is wrong.
                    // This is easier than restarting at Sync state and having to go
                    // back a byte (with pdata-- or something)
                    _state = Ident;
                }
                else if (!NIL::CheckIdent(ch, NIL::ArbitratorLength))
                {
                    // Bad ident byte, go back to syncing
                    _state = Sync;
                }
                else
                {
                    // Re-set to start-of-frame and start storing the data
                    _pat = _rx;
                    *_pat++ = ch;
                    _state = Body;
                    _bytesStored=1;
                    // If no-one read the last frame we decoded, it's too late now!
                    _haveFrame = false;
                }
                break;

            case Body:
                // Store the received body byte
                *_pat++ = ch;
                _bytesStored++;

                uint32_t have = (uint32_t)(_pat - _rx - 1);

                // If we have read all the bytes
                if (have == _total)
                {
                    _state = Sync;

                    // Got everything. Check the checksum...
                    NILChecksum sum(_rx, have);

                    if (sum.Hash() != _rx[have])
                    {
                        // Invalid checksum (due to 0xAA fill, wrong data length, or data corruption)
                        // Stop reading from UART and read from our buffer
                        readFromInput = false;

                        // Reset _pat to start of receiver buffer
                        _pat = _rx; 

                        // Store a copy of the receive buffer so we can read from it, while modifying it
                        memcpy(_rxCopy, _rx, sizeof(_rx));
                        _bytesStoredCopy = _bytesStored;

                        // Reset index and _bytesStored to 0
                        _bytesStored = 0;
                        index = 0;

                        receiveErrors++;
                    }
                    else if (_length < NIL::ArbitratorLength)
                    {
                        // A packet that is smaller than we can handle.  Drop.
                        // Set to exit this for() loop and start again from the byte after the
                        // current Sync...

                        // _DEBUG_ASSERT_(false);
                        // Don't need anything we stored. Look for next Sync ('AA') byte
                        receiveErrors++;
                    }
                    else
                    {
                        // Matches.  Dispatch
                        _haveFrame = true;

                        return true;
                    }
                }
                else
                {
                    // More data to come
                }

                break;

            } // end switch

            // If we are reading from input, we are out of data.
            // Break out of the state machine while loop and get next byte from UART
            if (readFromInput)
            {
                haveData = false;
            }
            else
            {
                // If we are reading from our buffer and our index matches _bytesStoredCopy stored
                // We need to start reading from input again
                if (index == _bytesStoredCopy)
                {
                    haveData = false;
                }
                else
                {
                    // Still more to read in the buffer
                }
            }

        } // end while

        return false;

    } // DecodeByte

    /// Fetch a decoded frame
    ///
    bool NILEncoderDecoder::FetchFrame(NILFrame& into) 
    {
        
        if (!_haveFrame)
        {
            return false;
        }

        into.Sync = NIL::SyncByte;

        into.Ident = _rx[0];

        into.SequenceNumber = BitConverter::ToUInt16(&_rx[1]);

        into.TimeStamp = BitConverter::ToUInt32(&_rx[3]);

        into.Arbitrator = BitConverter::ToUInt32(&_rx[7]);

        memcpy(into.Data, _rx + NIL::BodyOffset + NIL::ArbitratorLength + 2 + 4, _length - NIL::ArbitratorLength);

        into.Checksum = _rx[_total];

        _haveFrame = false;

        return true;

    } // FetchFrame

    /// Encode NILFrames into a byte array
    ///
    void NILEncoderDecoder::EncodeFrame(const NILFrame& frame, uint8_t* pinto, uint32_t &total) 
    {

        // First need to convert the frame to the correct format for the uart
        uint32_t length = (frame.Ident & NIL::IdentLengthMask) - NIL::ArbitratorLength;

        // Sync + Ident + SequenceNumber + TimeStamp + Arbitrator + Data + Checksum
        total = 1 + 1 + 2 + 4 + 4 + length + 1;

        memcpy(pinto, (uint8_t*)&frame, total-1);

        // Slap checksum on the end of the data
        pinto[total - 1] = frame.Checksum;

    } // EncodeFrame

}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet
