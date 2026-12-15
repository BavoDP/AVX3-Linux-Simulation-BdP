/// Ethernet interface configuration flags
/// This is in its own file so that it can be returned by the diagnostics interface.
//

#pragma once

#include <stdint.h>

namespace HamJet {
namespace Drivers {

/// Bit-flags of interface configuration options. Presented as an Enum.
/// These are separate from the hardware config as they may be configured
/// at run time.
///
enum EthernetInterfaceConfig : uint32_t
{
    // Autonegotiation on or off
    AutoNegotiationOff      = 0x00000000,
    AutoNegotiationOn       = 0x00000001,
    AutoNegotiation         = 0x00000001,

    // Speed: 10M or 100M (only relevant if autonegotiation off)
    SpeedInvalid            = 0x00000000,
    Speed10M                = 0x00000002,
    Speed100M               = 0x00000004,
    Speed                   = 0x00000006,

    // Mode - Full or half duplex (only relevant if autonegotiation off)
    ModeInvalid             = 0x00000000,
    ModeHalfDuplex          = 0x00000008,
    ModeFullDuplex          = 0x00000010,
    Mode                    = 0x00000018,

    InvalidInterfaceConfig  = 0x80000000,
    DefaultInterfaceConfig = AutoNegotiationOn
};

}
}