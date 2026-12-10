/// Environment Hardware Table Memory Structure for the ESCUmain (EIU PCB 117908).
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/HJMemoryStructures/ESCUmainEnvironmentHardwareTable.h Definitions/ESCUmainEnvironmentHardwareTable.xml
///

#pragma once

// Includes
#include <stdint.h>

#include "EnvironmentHardwareTable.h"
#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Structures {
namespace HJMemoryStructures
{
    /// Environment Hardware Table Memory Structure for the ESCUmain (EIU PCB 117908).
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117908-A0
    ///
    struct ESCUmainEnvironmentHardwareTable
    {
        /// Current ESCUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        EnvironmentHardwareTable::Header Header;

        /// MON48V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRHigh;

        /// MON48V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRLow;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// MON3V3E High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3ERHigh;

        /// MON3V3E Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3ERLow;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;


        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD1[2];

        static const ESCUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::HJMemoryStructures


// Global Data

// Functions
