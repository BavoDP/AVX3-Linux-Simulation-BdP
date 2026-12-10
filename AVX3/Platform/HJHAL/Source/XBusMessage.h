/// XSensXBus Message base class & specialised command and response classes
///
/// @file   XBusMessage.h
/// @date   25/06/2018
///

#ifndef __XSENSXBUS_MESSAGE_H__
#define __XSENSXBUS_MESSAGE_H__

// Includes
#include "XBusMessageID.h"
#include "XBusReducedFrame.h"

// Defines

// Types
namespace HamJet {
namespace Drivers
{
class XBusMessage
{
public:

    XBusMessage( XBusMessageID xbusMessageID ) : MessageID( xbusMessageID ) {};

    const XBusMessageID MessageID;

    virtual uint32_t Length() const = 0;
};

class CommandXBusMessage : XBusMessage
{
public:
    CommandXBusMessage( XBusMessageID xbusMessageID ) : XBusMessage( xbusMessageID ) {};

    void Encode( XBusReducedFrame& frame ) const;

protected:
    virtual void PackData( uint8_t* pdata, uint32_t dataLength ) const {};
};

class ResponseXBusMessage : XBusMessage
{
public:
    ResponseXBusMessage( XBusMessageID xbusMessageID ) : XBusMessage( xbusMessageID ) {};

    bool Decode( XBusReducedFrame& frame );

protected:
    virtual void UnpackData( uint8_t* pdata, uint32_t dataLength ) {};
};

// Global data

// Macros

// Functions
}   // namespace Drivers
}   // namespace HamJet

#endif // __XSENSXBUS_MESSAGE_H__
