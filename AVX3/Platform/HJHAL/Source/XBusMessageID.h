/// XSensXBus Message IDs.
///
/// @file   XBusMessageID.h
/// @date   26/06/2018
///

#ifndef __XBUS_MESSAGEID_H__
#define __XBUS_MESSAGEID_H__

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace Drivers
{
/// XSens XBus Message IDs.
/// Only message IDs needed for the XSensMTi2VRUDriver are included here
/// The actual values match the value on the wire.
///
/// Taken from "MT Low Level Communication Documentation"
/// Document MT0101P.2018.B
///
enum XBusMessageID : uint8_t
{
    ReqFWRev = 0x12,
    FirmwareRev = 0x13,
    WakeUp = 0x3E,
    WakeUpAck = 0x3F,
    GoToConfig = 0x30,
    GoToConfigAck = 0x31,
    GoToMeasurement = 0x10,
    GoToMeasurementAck = 0x11,
    MTData2 = 0x36,
    Error = 0x42,
    SetOptionFlags = 0x48,
    SetOptionFlagsAck = 0x49,
    SetSyncSettings = 0x2C,
    SetSyncSettingsAck = 0x2D,
    SetOutputConfig = 0xC0,
    SetOutputConfigAck = 0xC1,
    SetAlignmentRotation = 0xEC,
    SetAlignmentRotationACK = 0xED,
};

} // namespace Drivers
} // namespace HamJet

#endif //__XBUS_MESSAGEID_H__
