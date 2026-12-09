/// Environment Hardware Table Memory Structure for the PCUbackup.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/PCUbackupEnvironmentHardwareTable.h Definitions/PCUbackupEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the PCUbackup.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117020-B/117021-B
    ///
    struct PCUbackupEnvironmentHardwareTable
    {
        /// Current PCUbackup Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// MON5VBK High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VBKRHigh;

        /// MON5VBK Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VBKRLow;

        /// MON48VBK High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VBKRHigh;

        /// MON48VBK Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VBKRLow;

        /// BACKUPBUS48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow BACKUPBUS48VRShunt;


        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const PCUbackupEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
