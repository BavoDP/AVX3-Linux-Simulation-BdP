/// Environment Hardware Table Memory Structure for the BIUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/BIUmainEnvironmentHardwareTable.h Definitions/BIUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the BIUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117010-B0 and 117011-B0
    ///
    struct BIUmainEnvironmentHardwareTable
    {
        /// Current BIUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x02;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// MON48V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRHigh;

        /// MON48V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRLow;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// MON5VEXT High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VEXTRHigh;

        /// MON5VEXT Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VEXTRLow;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// Button not pressed threshold value
        HamJet::Types::HJTypes::Voltage BTNNotPressedThreshold;

        /// Button pressed threshold value
        HamJet::Types::HJTypes::Voltage BTNPressedThreshold;

        /// Generated padding for section alignment
        uint8_t PAD1[2];

        // EXTENSION 1.1
        // Illumination balancing values

        uint16_t BTN1BalancedIlluminationMax;

        uint16_t BTN1BalancedIlluminationMin;

        uint16_t BTN2BalancedIlluminationMax;

        uint16_t BTN2BalancedIlluminationMin;

        uint16_t BTN3BalancedIlluminationMax;

        uint16_t BTN3BalancedIlluminationMin;

        uint16_t BTN4BalancedIlluminationMax;

        uint16_t BTN4BalancedIlluminationMin;

        uint16_t BTN5BalancedIlluminationMax;

        uint16_t BTN5BalancedIlluminationMin;

        uint16_t BTN6BalancedIlluminationMax;

        uint16_t BTN6BalancedIlluminationMin;

        uint16_t BTN7BalancedIlluminationMax;

        uint16_t BTN7BalancedIlluminationMin;

        uint16_t BTN8BalancedIlluminationMax;

        uint16_t BTN8BalancedIlluminationMin;

        uint16_t LAMP1BalancedIlluminationMax;

        uint16_t LAMP1BalancedIlluminationMin;

        uint16_t LAMP2BalancedIlluminationMax;

        uint16_t LAMP2BalancedIlluminationMin;

        uint16_t LAMP3BalancedIlluminationMax;

        uint16_t LAMP3BalancedIlluminationMin;

        uint16_t LAMP4BalancedIlluminationMax;

        uint16_t LAMP4BalancedIlluminationMin;

        uint16_t LAMP5BalancedIlluminationMax;

        uint16_t LAMP5BalancedIlluminationMin;

        uint16_t LAMP6BalancedIlluminationMax;

        uint16_t LAMP6BalancedIlluminationMin;

        uint16_t LAMP7BalancedIlluminationMax;

        uint16_t LAMP7BalancedIlluminationMin;

        uint16_t TRACKBAR1BalancedIlluminationMax;

        uint16_t TRACKBAR1BalancedIlluminationMin;

        uint16_t TRACKBAR2BalancedIlluminationMax;

        uint16_t TRACKBAR2BalancedIlluminationMin;

        uint16_t TRACKBAR3BalancedIlluminationMax;

        uint16_t TRACKBAR3BalancedIlluminationMin;

        uint16_t TRACKBAR4BalancedIlluminationMax;

        uint16_t TRACKBAR4BalancedIlluminationMin;

    
        // EXTENSION 1.2
        // Extended Illumination balancing values (Separate A/B Control)

        uint16_t BTN1ABalancedIlluminationMax;

        uint16_t BTN1ABalancedIlluminationMin;

        uint16_t BTN1BBalancedIlluminationMax;

        uint16_t BTN1BBalancedIlluminationMin;

        uint16_t BTN2ABalancedIlluminationMax;

        uint16_t BTN2ABalancedIlluminationMin;

        uint16_t BTN2BBalancedIlluminationMax;

        uint16_t BTN2BBalancedIlluminationMin;

        uint16_t BTN3ABalancedIlluminationMax;

        uint16_t BTN3ABalancedIlluminationMin;

        uint16_t BTN3BBalancedIlluminationMax;

        uint16_t BTN3BBalancedIlluminationMin;

        uint16_t BTN4ABalancedIlluminationMax;

        uint16_t BTN4ABalancedIlluminationMin;

        uint16_t BTN4BBalancedIlluminationMax;

        uint16_t BTN4BBalancedIlluminationMin;

        uint16_t BTN5ABalancedIlluminationMax;

        uint16_t BTN5ABalancedIlluminationMin;

        uint16_t BTN5BBalancedIlluminationMax;

        uint16_t BTN5BBalancedIlluminationMin;

        uint16_t BTN6ABalancedIlluminationMax;

        uint16_t BTN6ABalancedIlluminationMin;

        uint16_t BTN6BBalancedIlluminationMax;

        uint16_t BTN6BBalancedIlluminationMin;

        uint16_t BTN7ABalancedIlluminationMax;

        uint16_t BTN7ABalancedIlluminationMin;

        uint16_t BTN7BBalancedIlluminationMax;

        uint16_t BTN7BBalancedIlluminationMin;

        uint16_t BTN8ABalancedIlluminationMax;

        uint16_t BTN8ABalancedIlluminationMin;

        uint16_t BTN8BBalancedIlluminationMax;

        uint16_t BTN8BBalancedIlluminationMin;

        uint16_t LAMP1ABalancedIlluminationMax;

        uint16_t LAMP1ABalancedIlluminationMin;

        uint16_t LAMP1BBalancedIlluminationMax;

        uint16_t LAMP1BBalancedIlluminationMin;

        uint16_t LAMP3ABalancedIlluminationMax;

        uint16_t LAMP3ABalancedIlluminationMin;

        uint16_t LAMP3BBalancedIlluminationMax;

        uint16_t LAMP3BBalancedIlluminationMin;

        uint16_t LAMP4ABalancedIlluminationMax;

        uint16_t LAMP4ABalancedIlluminationMin;

        uint16_t LAMP4BBalancedIlluminationMax;

        uint16_t LAMP4BBalancedIlluminationMin;

    
        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const BIUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
