/// Modbus exception codes
///

#pragma once

#include <stdint.h>

namespace HamJet {
namespace Comms {
namespace Modbus
{

enum class ExceptionCode : uint8_t
{
    // "No exception" is not actually specified by the protocol,
    // but added as it means we can store a single ExceptionCode member
    // to indicate whether or not an exception is present
    NoException = 0x0,

    IllegalFunction = 0x01,
    IllegalDataAddress = 0x02,
    IllegalDataValue = 0x03,
    ServerDeviceFault = 0x04,
    Acknowledge = 0x05,
    ServerDeviceBusy = 0x06,
    MemoryParityError = 0x08,
    GatewayPathUnavailable = 0x0A,
    GatewayTargetDeviceFailedToRespond = 0x0B,

    // "Invalid" is not actually specified by the protocol
    Invalid = 0xFF,
};

}
}
}

