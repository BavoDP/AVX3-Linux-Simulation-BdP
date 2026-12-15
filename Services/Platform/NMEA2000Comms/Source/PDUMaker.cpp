///
/// This PDUMaker makes PDUs from frames sent using the NMEA2000
/// fast-packet protocol.
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "ISO11783Comms/PDUPool.h"

#include "NMEA2000Comms/PDUMaker.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms;
using namespace HamJet::Protocols::ISO11783Protocol;


// Class Implementation

namespace HamJet {
namespace Comms {
namespace NMEA2000
{

    /// Construct a PDUBuffer item using the NMEA2000 fast-packet protocol from
    /// CAN framebuffers.
    /// The PDUBuffer is claimed from the global PDUBufferPool.
    ///
    bool PDUMaker::ProcessFrameBuffer( DataLink::CANFrameBuffer& frameBuffer )
    {
        bool isProcessed = true;
        uint8_t firstByte = frameBuffer.CANContent.Data()[0];
        FastPacketStatus status = _fastPacket.CheckIncomingFrame( firstByte );

        if ( ( status == FastPacketStatus::FirstFrame ) &&
            ( _ppduBuffer == nullptr ) )
        {
            // First frame
            // -:NMEAPDUMAKERPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
            _ppduBuffer = ISO11783::PDUPool::Claim();
            if ( _ppduBuffer == nullptr )
            {
                isProcessed = false;
                _pdusUnfetched++;
                Trace::WriteLine( "FAST-PACKET: %s: PDU starved!", __FUNCTION__ );
                // We should now Reset - we're never going to manage to process this packet
                Reset();
            }
            else
            {
                _expiryTimer.Start( FastPacketProcessingTimeoutInMilliseconds );

                _fastPacket.Reset( firstByte );
                _expectedDataSize = frameBuffer.CANContent.Data()[1];
                _remainingDataSize = _expectedDataSize;

                bool initialised = _ppduBuffer->PDUContent.Initialise( frameBuffer.CANContent.PGN(),
                                                                       frameBuffer.CANContent.Destination(),
                                                                       frameBuffer.CANContent.Source(),
                                                                       _expectedDataSize,
                                                                       frameBuffer.CANContent.TimeStamp() );
                if ( initialised )
                {
                    AddFrameDataToPDU( frameBuffer, 6 );
                }
                else
                {
                    // Give up now
                    // -:NMEAPDUMAKERPDUOWNERCLAIM:- Search on this text to find all matching claims...
                    Trace::WriteLine( "FAST-PACKET: %s: Failed to Initialise!", __FUNCTION__ );
                    _ppduBuffer->ReleaseClaim();
                    _ppduBuffer = nullptr;
                }
            }
        }
        else
        {
            if ( (_ppduBuffer != nullptr) &&
                ( frameBuffer.CANContent.PGN() == _ppduBuffer->PDUContent.PGN() ) &&
                ( frameBuffer.CANContent.Source() == _ppduBuffer->PDUContent.SourceAddress() ) &&
                ( status == FastPacketStatus::ExpectedFrame ) )
            {
                _expiryTimer.Start( FastPacketProcessingTimeoutInMilliseconds );

                AddFrameDataToPDU( frameBuffer, 7 );
            }
            else
            {
                // Out-of-sequence frame or from a different address - ignore
                isProcessed = false;
            }
        }

        return isProcessed;
    }

    /// Get a PDU that has been constructed using the NMEA2000 fast-packet
    /// protocol using multiple CAN frames.
    ///
    ISO11783::PDUBuffer* PDUMaker::GetPDU()
    {
        ISO11783::PDUBuffer* ppduBuffer = nullptr;

        if ( (_remainingDataSize == 0) && (_ppduBuffer != nullptr) )
        {
            ppduBuffer = _ppduBuffer;
            // This will CLEAR the local _ppduBuffer pointer - responsibility for Releasing
            // the actual PDUBuffer back to the Pol is now in the hands of the caller...
            Reset();
        }
        return ppduBuffer;
    }

    bool PDUMaker::RxSessionHasExpired()
    {
        bool rxSessionHasExpired = false;

        if ( (_ppduBuffer != nullptr) &&
            _expiryTimer.IsExpired() )
        {
            Trace::WriteLine( "FAST-PACKET: %s: Frame %u Seq %u expected %u, remaining %u, PGN %u, source %d", __FUNCTION__,
                              _fastPacket.FrameNumber(), _fastPacket.SequenceNumber(),
                              _expectedDataSize, _remainingDataSize, _ppduBuffer->PDUContent.PGN(),
                              _ppduBuffer->PDUContent.SourceAddress() );

            rxSessionHasExpired = true;
        }

        return rxSessionHasExpired;
    }

    /// Abort the current fast-packet session. This will release a partial PDU back to the
    /// PDU pool and reset the PDU maker state.
    ///
    void PDUMaker::Abort()
    {
        if (_ppduBuffer != nullptr)
        {
            Trace::WriteLine( "FAST-PACKET: %s: Frame %u Seq %u expected %u, remaining %u, PGN %u, %d", __FUNCTION__,
                              _fastPacket.FrameNumber(), _fastPacket.SequenceNumber(),
                              _expectedDataSize, _remainingDataSize, _ppduBuffer->PDUContent.PGN(),
                              _ppduBuffer->PDUContent.SourceAddress() );
            // -:NMEAPDUMAKERPDUOWNERCLAIM:- Release the claim made in ProcessFrameBuffer()...
            _ppduBuffer->ReleaseClaim();
        }

        Reset();
    }

    /// Clear the sequence number, expected data size, remaining data size and frame count.
    ///
    void PDUMaker::Reset()
    {
        _ppduBuffer = nullptr;
        _fastPacket.MessageCompleted();
        _expectedDataSize = 0;
        _remainingDataSize = 0;
        _expiryTimer.Stop();
    }

    void PDUMaker::AddFrameDataToPDU( DataLink::CANFrameBuffer& frameBuffer, uint8_t frameDataLength )
    {
        // Copy bytes from frame data buffer to PDU data buffer.
        // if remainingDataSize <= frameDataCapacity then copy remainingDataSize bytes
        // else copy frameDataCapacity bytes
        uint8_t copyCount = ((_remainingDataSize <= frameDataLength) ? _remainingDataSize : frameDataLength);

        uint8_t pduStartIndex = (_expectedDataSize - _remainingDataSize);
        uint8_t frameStartIndex = ( frameBuffer.CANContent.DataCapacity - frameDataLength);

        // This should never be the case but let's be defensive
        _DEBUG_ASSERT_(_ppduBuffer != nullptr);

        if (_ppduBuffer != nullptr)
        {
            CopyDataToPDU(pduStartIndex, frameBuffer, frameStartIndex, copyCount);
        }

        _remainingDataSize -= copyCount;

        _fastPacket.FrameProcessed();
    }

    /// Copy the data from a CAN frame into the PDU. The interface
    /// allows insertion of data into a particular place in the
    /// PDU.
    ///
    void PDUMaker::CopyDataToPDU(uint8_t pduDataIndex,
                            HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer,
                            uint8_t frameBufferDataIndex, uint8_t frameBufferBytesToCopy )
    {
        for ( uint8_t i = 0; i < frameBufferBytesToCopy; i++ )
        {
            _ppduBuffer->PDUContent.AddByte( ( pduDataIndex + i ), frameBuffer.CANContent.Data()[frameBufferDataIndex + i] );
        }
    }
}
}
}
