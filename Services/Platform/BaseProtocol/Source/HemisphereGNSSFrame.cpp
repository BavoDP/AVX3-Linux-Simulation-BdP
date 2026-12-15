/// Hemisphere GNSS Frame structure definition. Analogous to CANFrame or NILFrame.
/// Populated by the HemisphereGNSSCodec.
///
/// @file   HemisphereGNSSFrame.cpp
/// @date   21/11/2017
///

#include "BaseProtocol/HemisphereGNSSFrame.h"

using HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame;

HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame::HemisphereGNSSFrame() :
    _id( UINT16_MAX ),
    _dataLength( 0 )
{}

uint16_t HemisphereGNSSFrame::ID() const
{
    return _id;
}

void HemisphereGNSSFrame::SetID( uint16_t id )
{
    _id = id;
}

const uint8_t* HemisphereGNSSFrame::Data() const
{
    return _data;
}

uint32_t HemisphereGNSSFrame::DataLength() const
{
    return _dataLength;
}

bool HemisphereGNSSFrame::SetData( const uint8_t* pdata, uint32_t length )
{
    if ( length > _MaximumDataLength )
    {
        // Won't fit
        return false;
    }
    for ( uint_fast8_t i = 0; i < length; i++ )
    {
        _data[i] = pdata[i];
    }
    _dataLength = length;

    return true;
}
