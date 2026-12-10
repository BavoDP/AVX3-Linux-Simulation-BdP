/// Environment Hardware Table Memory Structure for the SDUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/SDUmainEnvironmentHardwareTable.h Definitions/SDUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the SDUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117015-B0
    ///
    struct SDUmainEnvironmentHardwareTable
    {
        /// Current SDUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x01;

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

        /// MON5VS High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VSRHigh;

        /// MON5VS Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VSRLow;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// BTN not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNNotPressedThreshold;

        /// BTN pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNPressedThreshold;

        /// BEEP I Shunt resistor value
        HamJet::Types::HJTypes::ResistanceVeryLow BEEPIRShunt;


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

        uint16_t BTN9BalancedIlluminationMax;

        uint16_t BTN9BalancedIlluminationMin;

        uint16_t BTN10BalancedIlluminationMax;

        uint16_t BTN10BalancedIlluminationMin;

    
        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const SDUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
