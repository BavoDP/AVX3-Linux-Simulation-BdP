/// Environment Hardware Table Memory Structure for the GPIUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/GPIUmainEnvironmentHardwareTable.h Definitions/GPIUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the GPIUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117903-C0
    ///
    struct GPIUmainEnvironmentHardwareTable
    {
        /// Current GPIUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// MON48V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRHigh;

        /// MON48V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRLow;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// MON3V3M High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3MRHigh;

        /// MON3V3M Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3MRLow;

        /// Reference voltage for external AIO Monitor ADCs (AD7327)
        HamJet::Types::HJTypes::Voltage AIOMonitorADCVREF;

        /// AIOMON14V7 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh AIOMON14V7RHigh;

        /// AIOMON14V7 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh AIOMON14V7RLow;

        /// Analog Current Input 1 Shunt resistor value
        /// (R70 in schematic 117903-C0)
        HamJet::Types::HJTypes::ResistanceVeryLow AIN1RShunt;

        /// Analog Current Input 2 Shunt resistor value
        /// (R71 in schematic 117903-C0)
        HamJet::Types::HJTypes::ResistanceVeryLow AIN2RShunt;

        /// AIO Current Output Monitoring Shunt resistor value
        /// (R63 in schematic 117903-C0)
        HamJet::Types::HJTypes::ResistanceVeryLow AIOMonitorRShunt;


        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD1[2];

        static const GPIUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
