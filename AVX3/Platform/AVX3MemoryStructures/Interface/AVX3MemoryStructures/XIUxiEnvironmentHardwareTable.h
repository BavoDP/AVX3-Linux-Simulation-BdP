/// Environment Hardware Table Memory Structure for the XIUxi.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/XIUxiEnvironmentHardwareTable.h Definitions/XIUxiEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the XIUxi.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117009-B0
    ///
    struct XIUxiEnvironmentHardwareTable
    {
        /// Current XIUxi Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// MON5VAB High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VABRHigh;

        /// MON5VAB Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VABRLow;

        /// MON5VX High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VXRHigh;

        /// MON5VX Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VXRLow;

        /// ILLUMINATION REF Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow ILLUMINATIONREFRShunt;

        /// ILLUMINATION AIN Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow ILLUMINATIONAINRShunt;

        /// ILLUMINATION AIN High resistor value
        HamJet::Types::HJTypes::ResistanceHigh ILLUMINATIONAINRHigh;

        /// ILLUMINATION AIN Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh ILLUMINATIONAINRLow;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;


        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD1[2];

        static const XIUxiEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
