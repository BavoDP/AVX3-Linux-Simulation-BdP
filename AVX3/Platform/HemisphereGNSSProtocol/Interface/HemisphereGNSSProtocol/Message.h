/// HemisphereGNSS Message base class.
///
/// @file   Message.h
/// @date   11/10/2017
///

#ifndef __HEMISPHEREGNSS_MESSAGE_H__
#define __HEMISPHEREGNSS_MESSAGE_H__

// Includes
#include "HemisphereGNSSProtocol/MessageID.h"
#include "BaseProtocol/HemisphereGNSSFrame.h"

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace HemisphereGNSSProtocol
{
class Message
{
public:
    /// Get the Message ID from a message
    ///
    static MessageID ID( const HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame& frame);

    /// Decode the contents of the Message
    /// If the MessageID does not match this will have no effect and will return false.
    ///
    virtual bool Decode( const HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame& frame ) = 0;
};

// Global data

// Macros

// Functions
}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet

#endif // __HEMISPHEREGNSS_MESSAGE_H__
