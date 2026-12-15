/// MTi Synchronous Serial Protocol (MTSSP) definitions
/// See \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Implementation\2018-06 Xsens Driver Development\mti-1-series_datasheet.pdf
/// Note that MTSSP Messages are all LITTLE ENDIAN
///
/// @file   MTSSProtocol.h
/// @date   25/06/2018
///

#ifndef __MTSSPROTOCOL_H__
#define __MTSSPROTOCOL_H__

// Includes
#include "XBusMessageID.h"
#include "XBusReducedFrame.h"

// Defines

// Types
namespace HamJet {
namespace Drivers
{

struct MTSSPPipeStatus
{
    uint16_t NotificationMessageSize;
    uint16_t MeasurementMessageSize;
};

struct MTSSPProtocolInfo
{
    uint8_t Version;
    uint8_t DRDYConfig;
};

enum MTSSPOpCode : uint32_t
{
    OpReadProtocolInfo = 0x1,
    OpConfigureProtocol = 0x2,
    OpWriteControlPipe = 0x3,
    OpReadPipeStatus = 0x4,
    OpReadNotificationPipe = 0x5,
    OpReadMeasurementPipe = 0x6
};
// Global data

// Macros

// Functions
}   // namespace Drivers
}   // namespace HamJet

#endif // __MTSSPROTOCOL_H__
