/// Class providing access to population data for the LCUmain device.
/// The data is read from the LCUmainEnvironmentHardwareTable.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/LCUmainEnvironmentHardwareTable.h"
#include "HamRTime/Patterns/SmartType.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"


// Types

namespace HamJet::Characteristics::Population
{
class LCUmainPopulation
{
public:

    static void Init();

    // Status - is the population data OK?
    static ErrorNo Status;

    /// Accessors to the population data. If called before Init() has been called, will return error values.

    /// MON24V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON24VRHigh;
    /// MON24V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON24VRLow;
    /// MON5V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;
    /// MON5V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;
    /// MONBKLIGHT High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONBKLIGHTRHigh;
    /// MONBKLIGHT Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONBKLIGHTRLow;


    /// QVGA Screen Configuration
    // Active width of LCD display
    static HamJet::RTE::Patterns::SmartType<uint16_t, 320> LCDWidth;
    // Active height of LCD display
    static HamJet::RTE::Patterns::SmartType<uint16_t, 240> LCDHeight;
    // Total number of clocks per line - NV3035C requires minimum of 408 - LCD specifies max HSD period of 60-67us (which is 400-446 PCLK)
    static HamJet::RTE::Patterns::SmartType<uint16_t, 408> LCDHCycle;
    // Start of active line - for NV3035C this must match the default HDLY
    static HamJet::RTE::Patterns::SmartType<uint16_t,  70> LCDHOffset;
    // Start of horizontal sync pulse
    static HamJet::RTE::Patterns::SmartType<uint16_t,   0> LCDHSync0;
    // End of horizontal sync pulse = 1 PClk duration = 150ns
    static HamJet::RTE::Patterns::SmartType<uint16_t,   1> LCDHSync1;
    // Total number of lines per screen - NV3035C requires 263 - 263*408*150ns gives 62Hz refresh rate
    static HamJet::RTE::Patterns::SmartType<uint16_t, 263> LCDVCycle;
    // Start of active screen - for NV3035C this must match the default DDLY
    static HamJet::RTE::Patterns::SmartType<uint16_t,  13> LCDVOffset;
    // Start of vertical sync pulse
    static HamJet::RTE::Patterns::SmartType<uint16_t,   0> LCDVSync0;
    // End of vertical sync pulse = 1 PClk duration = 150ns
    static HamJet::RTE::Patterns::SmartType<uint16_t,   1> LCDVSync1;
    // Controls the arrangement of output RGB pins, which may help support different LCD panels - See FT81x Data Sheet
    static HamJet::RTE::Patterns::SmartType<uint8_t,    0> LCDRGBSwizzle;
    // Pixel Clock Divider - 60MHz/9 gives 150ns PCLK
    static HamJet::RTE::Patterns::SmartType<uint8_t,    9> LCDPixelClockDivider;
    // Pixel Clock Polarity - If zero, PCLK polarity is on the rising edge. If one, PCLK polarity is on the falling edge.
    static HamJet::RTE::Patterns::SmartType<uint8_t,    0> LCDPixelClockPolarity;
    // NV3035 datasheet (7.1 Power-On Timing Sequence) specifies 8 VSD before turning on backlight => 8/55Hz = 145 ms
    static HamJet::RTE::Patterns::SmartType<uint16_t, 150> LCDBacklightOnDelay;

private:

    // Private constructor as this is a static class
    LCUmainPopulation() = delete;

    static void UpdateFrom1v0();
    static void UpdateExtendedFrom1v1();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::LCUmainEnvironmentHardwareTable* _plcumainEnvironmentHardwareTable;

};
// class LCUmainPopulation

}
// namespace Population::Characteristics::HamJet
