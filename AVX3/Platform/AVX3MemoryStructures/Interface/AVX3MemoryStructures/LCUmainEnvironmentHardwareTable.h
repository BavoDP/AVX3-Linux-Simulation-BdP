/// Environment Hardware Table Memory Structure for the LCUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/LCUmainEnvironmentHardwareTable.h Definitions/LCUmainEnvironmentHardwareTable.xml
///

#pragma once

// Includes
#include <stdint.h>

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Structures {
namespace AVX3MemoryStructures
{
    /// Environment Hardware Table Memory Structure for the LCUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117033-A0
    ///
    struct LCUmainEnvironmentHardwareTable
    {
        /// Current LCUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x01;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// MONBKLIGHT High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONBKLIGHTRHigh;

        /// MONBKLIGHT Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONBKLIGHTRLow;

        /// MON24V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON24VRHigh;

        /// MON24V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON24VRLow;

        /// BTN not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNNotPressedThreshold;

        /// BTN pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNPressedThreshold;

        /// Track bar up
        uint16_t LED1to3BalancedIlluminationMax;

        /// Track bar up
        uint16_t LED1to3BalancedIlluminationMin;

        /// Track bar centre
        uint16_t LED4BalancedIlluminationMax;

        /// Track bar centre
        uint16_t LED4BalancedIlluminationMin;

        /// Track bar left
        uint16_t LED5to7and19BalancedIlluminationMax;

        /// Track bar left
        uint16_t LED5to7and19BalancedIlluminationMin;

        /// Track bar down
        uint16_t LED8to10BalancedIlluminationMax;

        /// Track bar down
        uint16_t LED8to10BalancedIlluminationMin;

        /// Track bar right
        uint16_t LED11to13and20BalancedIlluminationMax;

        /// Track bar right
        uint16_t LED11to13and20BalancedIlluminationMin;

        /// Active
        uint16_t LED14BalancedIlluminationMax;

        /// Active
        uint16_t LED14BalancedIlluminationMin;

        /// Backflush
        uint16_t LED15BalancedIlluminationMax;

        /// Backflush
        uint16_t LED15BalancedIlluminationMin;

        /// Neutral
        uint16_t LED16BalancedIlluminationMax;

        /// Neutral
        uint16_t LED16BalancedIlluminationMin;

        /// Drive
        uint16_t LED17BalancedIlluminationMax;

        /// Drive
        uint16_t LED17BalancedIlluminationMin;

        /// Alarm
        uint16_t LED18BalancedIlluminationMax;

        /// Alarm
        uint16_t LED18BalancedIlluminationMin;

        /// LCD backlight 1
        uint16_t LCDK1BalancedIlluminationMax;

        /// LCD backlight 1
        uint16_t LCDK1BalancedIlluminationMin;

        /// LCD backlight 2
        uint16_t LCDK2BalancedIlluminationMax;

        /// LCD backlight 2
        uint16_t LCDK2BalancedIlluminationMin;

        /// Generated padding for section alignment
        uint8_t PAD1[2];

        // EXTENSION 1.1
        // QVGA Screen Configuration options. Required to support variants of the LCD.

        /// Active width of LCD display
        uint16_t LCDWidth;

        /// Active height of LCD display
        uint16_t LCDHeight;

        /// Total number of clocks per line - NV3035C requires minimum of 408 - LCD specifies max HSD period of 60-67us (which is 400-446 PCLKs)
        uint16_t LCDHCycle;

        /// Start of active line - for NV3035C this must match the default HDLY
        uint16_t LCDHOffset;

        /// Start of horizontal sync pulse
        uint16_t LCDHSync0;

        /// End of horizontal sync pulse = 1 PClk duration = 150ns
        uint16_t LCDHSync1;

        /// Total number of lines per screen - NV3035C requires 263 - 263*408*150ns gives 62Hz refresh rate
        uint16_t LCDVCycle;

        /// Start of active screen - for NV3035C this must match the default DDLY
        uint16_t LCDVOffset;

        /// Start of vertical sync pulse
        uint16_t LCDVSync0;

        /// End of vertical sync pulse = 1 PClk duration = 150ns
        uint16_t LCDVSync1;

        /// Controls the arrangement of output RGB pins, which may help support different LCD panels - See FT81x Data Sheet
        uint8_t LCDRGBSwizzle;

        /// Pixel Clock Divider - 60MHz/9 gives 150ns PCLK
        uint8_t LCDPixelClockDivider;

        /// Controls the polarity of PCLK. If zero, PCLK polarity is on the rising edge. If one, PCLK polarity is on the falling edge.
        uint8_t LCDPixelClockPolarity;

        /// Generated padding to align next field
        uint8_t PAD2;

        /// NV3035 datasheet (7.1 Power-On Timing Sequence) specifies 8 VSD before turning on backlight => 8/55Hz = 145 ms
        uint16_t LCDBacklightOnDelay;

    
        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD3[2];

        static const LCUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
