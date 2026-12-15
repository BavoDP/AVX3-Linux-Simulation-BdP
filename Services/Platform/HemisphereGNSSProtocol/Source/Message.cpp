/// HemisphereGNSS Message base class.
///
/// @file   Message.cpp
/// @date   11/10/2017
///

// Includes
#include "HemisphereGNSSProtocol/Message.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Protocols;

HemisphereGNSSProtocol::MessageID HemisphereGNSSProtocol::Message::ID( const BaseProtocol::HemisphereGNSSFrame& frame )
{
    MessageID id = MessageID::Unknown;
    uint16_t value = frame.ID();
    if ( value < HamJet::Data::Utilities::Enum::Value( MessageID::MaximumMessageID ) )
    {
        id = static_cast<MessageID>( value );
    }
    return id;
}
