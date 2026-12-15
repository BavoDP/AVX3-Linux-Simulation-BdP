/// NMEA0183 Frame structure definition. Analogous to CANFrame or NILFrame.
/// Populated by the NMEA0183Codec.
///
/// @file   NMEA0183Frame.cpp
/// @date   21/11/2017
///

#include "BaseProtocol/NMEA0183Frame.h"

using HamJet::Protocols::BaseProtocol::NMEA0183Frame;

NMEA0183Frame::NMEA0183Frame() : _dataLength( 0 ), _pnextField( nullptr )
{
    for ( uint_fast8_t i = 0; i < _TalkerBufferSize; i++ )
    {
        _talker[i] = '\0';
    }
    for ( uint_fast8_t i = 0; i < _IDBufferSize; i++ )
    {
        _id[i] = '\0';
    }
    for ( uint_fast8_t i = 0; i < _DataBufferSize; i++ )
    {
        _data[i] = '\0';
    }
}

const uint8_t* NMEA0183Frame::Talker() const
{
    return _talker;
}

bool NMEA0183Frame::SetTalker( const uint8_t* pdata, uint32_t length )
{
    if ( length < MinimumTalkerLength )
    {
        // Invalid talker
        return false;
    }
    return CopyInto( _talker, _TalkerBufferSize, pdata, length );
}

const uint8_t* NMEA0183Frame::ID() const
{
    return _id;
}

bool NMEA0183Frame::SetID( const uint8_t * pdata, uint32_t length )
{
    if ( length < MinimumIDLength )
    {
        // Invalid ID
        return false;
    }
    return CopyInto( _id, _IDBufferSize, pdata, length );
}

const uint8_t* NMEA0183Frame::GetNextField()
{
    // Store the current location then advance to the next
    const uint8_t* pcurrentField = _pnextField;
    if ( _pnextField == nullptr )
    {
        // Leave it as nullptr
    }
    else
    {
        // We are currently in a field.  Advance until the next null terminator, and then one more if the next field isn't '\0'
        while ( ( _pnextField < ( _data + _dataLength ) ) && ( *_pnextField != '\0' ) )
        {
            // Advance until the next null terminator
            _pnextField++;
        }

        // Minus one to get the position of the last null terminator
        if ( _pnextField >= ( _data + _dataLength - 1 ) )
        {
            // We are at the last field. There is no more next field.
            _pnextField = nullptr;
        }
        else
        {
            // Go one more to get the start of the next field
            _pnextField++;
        }
    }
    return pcurrentField;
}

void NMEA0183Frame::Rewind()
{
    // Start from the beginning again if there is data, otherwise nullptr
    _pnextField = ( _dataLength > 0 ) ? _data : nullptr;
}

bool NMEA0183Frame::SetNextField( const uint8_t* pdata, uint32_t length, bool hasChecksum /*=true*/ )
{
    uint_fast8_t checksumLength = hasChecksum ? ChecksumLength : 0;
    bool success = CopyInto( &_data[_dataLength], _DataBufferSize - _dataLength - checksumLength, pdata, length );
    if ( success )
    {
        // One extra for null termination
        _dataLength += (length + 1 );
    }
    else
    {
        ClearFields();
    }
    return success;
}

void NMEA0183Frame::ClearFields()
{
    // Wipe the whole thing
    _dataLength = 0;
}

bool NMEA0183Frame::CopyInto( uint8_t* pinto, uint32_t maximumLength, const uint8_t* pfrom, uint32_t length )
{
    if ( length >= maximumLength )
    {
        // Won't fit
        return false;
    }
    if ( pinto == nullptr )
    {
        // Internal error
        return false;
    }
    if ( pfrom == nullptr )
    {
        // Null field. No actual data.
    }
    else
    {
        for ( uint_fast8_t i = 0; i < length; i++ )
        {
            pinto[i] = pfrom[i];
        }
    }
    pinto[length] = '\0';

    return true;
}
