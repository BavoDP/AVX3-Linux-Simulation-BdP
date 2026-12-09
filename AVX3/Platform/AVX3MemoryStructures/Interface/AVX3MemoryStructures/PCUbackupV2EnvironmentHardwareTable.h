/// Environment Hardware Table Memory Structure for the PCUbackup-V2.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/PCUbackupV2EnvironmentHardwareTable.h Definitions/PCUbackupV2EnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the PCUbackup-V2.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117027-B0
    ///
    struct PCUbackupV2EnvironmentHardwareTable
    {
        /// Current PCUbackupV2 Environment Hardware Table Format number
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

        /// MON5VIA High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VIARHigh;

        /// MON5VIA Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VIARLow;

        /// MON5VIB High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VIBRHigh;

        /// MON5VIB Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VIBRLow;

        /// BACKUPBUS 48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow BACKUPBUS48VRShunt;

        /// BACKUPBUS 5VBKI High resistor value
        HamJet::Types::HJTypes::ResistanceHigh BACKUPBUS5VBKIRHigh;

        /// BACKUPBUS 5VBKI Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh BACKUPBUS5VBKIRLow;


        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const PCUbackupV2EnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
