/// A helper to manage the complexities of NMEA2000 Fast Packet Sequence and Frame Numbers.
///
/// @file   FastPacket.h
/// @date   08/02/18
///

// Includes
#include "NMEA2000Comms/FastPacket.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"

// Defines

// Types
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Data::Utilities;

FastPacket::FastPacket( FastPacketFormat format ) :
    _Format( format ),
    _sequenceNumber( _MaximumSequenceNumber ),
    _frameNumber( _MaximumFrameNumber )
{}

uint8_t FastPacket::GetFirstByte() const
{
    uint8_t firstByte = 0x00;
    Packer packer( &firstByte, 1 );

    switch ( _Format )
    {
    case FastPacketFormat::HJ:
        // HJ Format : F F F F F S S S
        packer.Add( _sequenceNumber.Value(), _SequenceNumberWidth );
        packer.Add( _frameNumber.Value(), _FrameNumberWidth );
        break;
    case FastPacketFormat::NMEA2000:
    default:
        // Default to Standard NMEA2000 Fast-Packet
        // NMEA2000:  S S S F F F F F
        packer.Add( _frameNumber.Value(), _FrameNumberWidth );
        packer.Add( _sequenceNumber.Value(), _SequenceNumberWidth );
        break;
    }

    return firstByte;
}

FastPacketStatus FastPacket::CheckIncomingFrame( uint8_t receivedFirstByte ) const
{
    uint8_t receivedFrameNumber = UnpackFrameNumber( receivedFirstByte );
    uint8_t receivedSequenceNumber = UnpackSequenceNumber( receivedFirstByte );

    if ( receivedFrameNumber == 0 )
    {
        return FastPacketStatus::FirstFrame;
    }
    else if ( receivedFrameNumber == _frameNumber.Value() &&
              receivedSequenceNumber == _sequenceNumber.Value() )
    {
        return FastPacketStatus::ExpectedFrame;
    }
    else
    {
        return FastPacketStatus::UnexpectedFrame;
    }
}

bool FastPacket::IsFirstFrameOfMessage() const
{
    return ( _frameNumber.Value() == 0 );
}

void FastPacket::Reset()
{
    // The Frame Number starts at zero for each new PDU
    _frameNumber.Reset();
}

void FastPacket::Reset( uint8_t receivedFirstByte )
{
    // The Frame Number starts at zero for each new Message
    _frameNumber.Reset();
    // Set the Sequence number to whatever was received
    _sequenceNumber.Set( UnpackSequenceNumber( receivedFirstByte ) );
}

void FastPacket::FrameProcessed()
{
    // The Frame Number is incremented once for each Message that is sent/received
    _frameNumber.Increment();
}

void FastPacket::MessageCompleted()
{
    // The Sequence Number is incremented once for each Message that is sent/received
    _sequenceNumber.Increment();
}

uint8_t FastPacket::FrameNumber() const
{
    return _frameNumber.Value();
}

uint8_t FastPacket::SequenceNumber() const
{
    return _sequenceNumber.Value();
}

uint8_t FastPacket::UnpackFrameNumber( uint8_t firstByte ) const
{
    Unpacker unpacker( &firstByte, 1 );

    switch ( _Format )
    {
    case FastPacketFormat::HJ:
        // HJ Format : F F F F F S S S
        // Skip the Sequence Number to end up at the Frame Number
        unpacker.Skip( _SequenceNumberWidth );
        break;
    case FastPacketFormat::NMEA2000:
    default:
        // Default to Standard NMEA2000 Fast-Packet
        // NMEA2000:  S S S F F F F F
        // Don't skip anything
        break;
    }

    return unpacker.Get( _FrameNumberWidth );
}

uint8_t FastPacket::UnpackSequenceNumber( uint8_t firstByte ) const
{
    Unpacker unpacker( &firstByte, 1 );

    switch ( _Format )
    {
    case FastPacketFormat::HJ:
        // HJ Format : F F F F F S S S
        // Don't skip anything
        break;
    case FastPacketFormat::NMEA2000:
    default:
        // Default to Standard NMEA2000 Fast-Packet
        // NMEA2000:  S S S F F F F F
        // Skip the Frame Number to end up at the Sequence Number
        unpacker.Skip( _FrameNumberWidth );
        break;
    }

    return unpacker.Get( _SequenceNumberWidth );
}