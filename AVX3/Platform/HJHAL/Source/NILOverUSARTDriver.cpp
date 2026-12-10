/// A NIL over USART driver that sends and receives NIL frames over a USART.
///
/// @file   NILOverUSARTDriver.cpp
/// @date   21/01/2016
///

// Includes
#include <stdint.h>
#include <cstring>

#include "HJHAL/NILOverUSARTDriver.h"
#include "BaseProtocol/NILChecksum.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Architecture.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/BitConverter.h"
#include "HamRTime/Threading/AutoLock.h"


using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Protocols::BaseProtocol;

using HamJet::Protocols::BaseProtocol::NILFrame;
using HamJet::Protocols::BaseProtocol::NILChecksum;


// Defines

// LIN specifies little-endian for multi-byte data
// See LIN spec 2.0 (LIN-2.0.pdf) : Protocol Specification : 2.1.4 - Data
// Or LIN spec 2.1 (LIN-2.1.pdf) : Section 2.3.1.4 - Data
// We have only coded support for little-endian targets
static_assert(ARCHITECTURE_BYTE_ORDER == BYTE_ORDER_LITTLE_ENDIAN, "Byte order must be little-endian");

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace Drivers
{


    /// Create a new NILOverUSARTDriver
    ///
    NILOverUSARTDriver::NILOverUSARTDriver(USARTDriver* puart)
        : NILDriver(), _puart(puart), _sequenceNumber(UINT16_MAX),
          _sendErrorBucket(_LeakyBucketIncrement, _LeakyBucketDecrement),
          _receiveErrorBucket(_LeakyBucketIncrement, _LeakyBucketDecrement)
    {
        _DEBUG_ASSERT_( puart != nullptr );
        ReceiveErrors = 0;
        SendErrors = 0;

    }


    /// @see NILDriver::Write
    ///
    bool NILOverUSARTDriver::Write(const NILFrame& frame)
    {
        bool success = false;
        uint8_t bytes[BufferSize];
        uint32_t total;

        NILEncoderDecoder::EncodeFrame(frame, bytes, total);

        // Send the bytes
        if ( _puart != nullptr )
        {
            HamJet::RTE::Threading::AutoLock lock;
            if ( _puart->Write( bytes, total ) )
            {
                // PENDING: What happens when we only write some of the bytes?
                //       bA2 didn't do partial writes.
                Sent++;
                _sendErrorBucket.Decrement();
                success = true;
            }
            else
            {
                SendErrors++;
                _sendErrorBucket.Increment();
            }
        }
        else
        {
            // no UART!
        }
        return success;
    }


    /// @see NILDriver::Read
    ///
    bool NILOverUSARTDriver::Read(NILFrame& into, TunnelType tunnel)
    {
        NIL::TunnelType frameTunnel;
        bool read = false;

        // Check for any stored frames.
        if ((tunnel == TunnelA) && (!_tunnelAFrames.IsEmpty()))
        {
            // Read from queue A
            _tunnelAFrames.Remove(&into, 1);
            read = true;
        }
        else if ((tunnel == TunnelB) && (!_tunnelBFrames.IsEmpty()))
        {
            // Read from queue B
            _tunnelBFrames.Remove(&into, 1);
            read = true;
        }
        else
        {
            // No stored frames so read a new frame from the USART
            if (GetFrameAndTunnel(into, &frameTunnel))
            {
                if ((tunnel & frameTunnel) != 0)
                {
                    // Tunnel types match - find out if we need to store the message for a second tunnel
                    if (frameTunnel == TunnelAll)
                    {
                        if (tunnel == TunnelA)
                        {
                            // TunnelA is reading, so need to store this frame for TunnelB
                            // to read later.
                            // TODO: What happens if we can't add?
                            _tunnelBFrames.Add(&into, 1);
                        }
                        else if (tunnel == TunnelB)
                        {
                            // TunnelB is reading, so need to store this frame for TunnelA
                            // to read later.
                            // TODO: What happens if we can't add?
                            _tunnelAFrames.Add(&into, 1);
                        }
                        else
                        {
                            // TunnelAll - Only one tunnel on link - return true
                        }
                    }
                    else
                    {
                        // Direct map between tunnel and frameTunnel - return true
                    }
                    read = true;
                }
                else
                {
                    // Tunnel types don't match - store the frame for another tunnel
                    // to read later
                    if (frameTunnel == TunnelA)
                    {
                        // Store TunnelA message
                        _tunnelAFrames.Add(&into, 1);
                    }
                    else if (frameTunnel == TunnelB)
                    {
                        // Store TunnelB message
                        _tunnelBFrames.Add(&into, 1);
                    }
                    else
                    {
                        // Tunnel none
                    }
                }
            }
        }
        return read;
    }


    /// Read and decode a NIL frame and tunnel type from the underlying NILDriver.
    ///
    bool NILOverUSARTDriver::GetFrameAndTunnel( NILFrame& into, TunnelType* pframeTunnel /*=nullptr*/ )
    {
        bool gotFrame = false;

        // Calling HasFramesToRead will read all available bytes
        // from UART if there isn't already a frame ready
        if ( !HasFramesToRead() )
        {
            // Not a complete frame yet - try again next time
        }
        else
        {
            if ( _encoderDecoder.FetchFrame( into ) )
            {
                // Check sequence number for repeated frame with an exception of it being UINT16_MAX.
                // This exception is to deal with the fact that bootloaders always set this to UINT16_MAX and
                // we need communications between node app and boodloader for full system discovery.
                if ( ( into.SequenceNumber != _sequenceNumber ) || ( into.SequenceNumber == UINT16_MAX ) )
                {
                    // Store the new sequence number
                    _sequenceNumber = into.SequenceNumber;

                    // Report the Tunnel if required
                    if ( pframeTunnel != nullptr )
                    {
                        *pframeTunnel = (TunnelType)(into.Ident & IdentTypeMask);
                    }

                    _receiveErrorBucket.Decrement();
                    gotFrame = true;
                }
                else
                {
                    ReceiveErrors++;
                    _receiveErrorBucket.Increment();
                }
            }
        }

        return gotFrame;
    }

    /// Read bytes from the UART and attempt to construct a NIL frame
    ///
    bool NILOverUSARTDriver::ReadUART()
    {
        uint8_t byte;

        // Read characters one byte at a time until we read a frame successfully
        // or run out of data
        if ( _puart != nullptr )
        {
            while ( _puart->HasReceiveData() && _puart->Read( &byte, 1 ) != 0 )
            {
                uint16_t decodeErrors = 0;
                bool decoded = _encoderDecoder.DecodeByte( byte, decodeErrors );
                if ( decoded )
                {
                    // Got a complete frame
                    Received++;
                    return true;
                }
                else
                {
                    // Not a complete frame yet, keep reading..
                }
            }
        }

        return false;

    }


    /// @see NILDriver::HasFramesToRead
    ///
    bool NILOverUSARTDriver::HasFramesToRead()
    {

        if ( _encoderDecoder.HasFrame() || !_tunnelAFrames.IsEmpty() || !_tunnelBFrames.IsEmpty() )
        {
            // Already have a decoded frame waiting.
            // Don't attempt to read any more bytes
            return true;
        }
        else
        {
            ReadUART();
        }
        return _encoderDecoder.HasFrame();

    }


    /// @see NILDriver::DumpCounters
    ///
    void NILOverUSARTDriver::DumpCounters()
    {
        Trace::WriteLine( "NIL over USART:" );
        Trace::WriteLine( "  Received       %u", Received );
        Trace::WriteLine( "  Sent           %u", Sent );
        Trace::WriteLine( "  ReceiveErrors  %d", ReceiveErrors );
        Trace::WriteLine( "  SendErrors     %d", SendErrors );
        Trace::WriteLine( "" );
    }

     bool NILOverUSARTDriver::HasFault() const
     {
         return ( (_puart == nullptr) || _puart->HasFault() ||
                  _receiveErrorBucket.IsFaulty() || _sendErrorBucket.IsFaulty() );
     }

}
}
