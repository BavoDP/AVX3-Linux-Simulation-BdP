/// 
/// Tools for converting from raw bytes to NIL frames.
/// DecodeFrame function recieves one byte at a time and attempts to construct a frame, 
/// returning true once a valid frame has been built.
/// EncodeFrame converts a frame to a byte array.
///
/// @file   NILEncoderDecoder.h
/// @date   05/04/16
///

#ifndef __NILENCODERDECODER_H__
#define __NILENCODERDECODER_H__

// Includes
#include <stdint.h>
#include "BaseProtocol/NILFrame.h"
#include "BaseProtocol/NIL.h"


// Defines

// Types

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
    /// Tools for converting from raw bytes to NIL frames.
    /// DecodeFrame function recieves one byte at a time and attempts to construct a frame, 
    /// returning true once a valid frame has been built.
    /// EncodeFrame converts a frame to a byte array.
    ///
    class NILEncoderDecoder
    {
    public:
        /// NILEncoderDecoder constructor
        ///
        NILEncoderDecoder() : _state(Sync), _haveFrame(false) {};

        /// Decode NILFrames from a stream of bytes by receiving one
        /// byte at a time and working through a state machine to construct a frame.
        /// Will return true once a valid frame has been built.
        ///
        /// @param byte             next byte in the stream
        /// @param receiveErrors    reference to variable to count errors
        ///
        bool DecodeByte(uint8_t byte, uint16_t &receiveErrors);
        
        /// Returns true when the decoder has a frame available to fetch
        ///
        bool HasFrame() { return _haveFrame; };
        
        /// Fetch a decoded frame
        ///
        /// @param into             reference to NILFrame to write to
        bool FetchFrame(NILFrame& into);
            
        /// Encode NILFrames into a byte array
        ///
        /// @param frame     NILFrame to encode
        /// @param pinto     pointer to byte array to write into. Must be length NIL::BufferSize
        /// @param total     total length of the encoded frame (Sync + Ident + Arbitrator + Data + Checksum)
        ///
        static void EncodeFrame(const NILFrame& frame, uint8_t* pinto, uint32_t &total);


    private:
            
        /// Current state of the decoder
        enum State
        {
            /// Looking for the sync byte
            Sync,
            /// Looking for a valid identifier
            Ident,
            /// In the body
            Body
        };

        /// Storage for the decoder
        uint8_t _rx[NIL::BufferSize];
        uint8_t _rxCopy[NIL::BufferSize];
        uint8_t* _pat;
        State _state;
        uint8_t _length;
        uint8_t _bytesStored;
        uint8_t _bytesStoredCopy;
        bool _haveFrame;
        uint8_t _total;
    };

} // namespace BaseProtocol
} // namespace Protocols
} // namespace HamJet


// Global data

// Macros

// Functions

#endif // __NILENCODERDECODER_H__
