/// Environment Hardware Table Memory Structure for the NTUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/NTUmainEnvironmentHardwareTable.h Definitions/NTUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the NTUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117016-D0
    ///
    struct NTUmainEnvironmentHardwareTable
    {
        /// Current NTUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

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

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// MONSTNIN48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow MONSTNIN48VRShunt;

        /// MONSTNOUT48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow MONSTNOUT48VRShunt;

        /// MONSTNOUT5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSTNOUT5VRHigh;

        /// MONSTNOUT5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSTNOUT5VRLow;

        /// MONSTNOUT5V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow MONSTNOUT5VRShunt;


        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const NTUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
