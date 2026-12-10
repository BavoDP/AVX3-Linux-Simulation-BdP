/// Environment Hardware Table Memory Structure for the ESCUeth (EIU PCB 117908).
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/HJMemoryStructures/ESCUethEnvironmentHardwareTable.h Definitions/ESCUethEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the ESCUeth (EIU PCB 117908).
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117908-A0
    ///
    struct ESCUethEnvironmentHardwareTable
    {
        /// Current ESCUeth Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        EnvironmentHardwareTable::Header Header;

        /// MON5VE High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VERHigh;

        /// MON5VE Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VERLow;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// Top 16 bits of the MAC address
        uint16_t MACAddressHigh;

        /// Bottom 32 bits of the MAC address
        uint32_t MACAddressLow;


        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const ESCUethEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::HJMemoryStructures


// Global Data

// Functions
