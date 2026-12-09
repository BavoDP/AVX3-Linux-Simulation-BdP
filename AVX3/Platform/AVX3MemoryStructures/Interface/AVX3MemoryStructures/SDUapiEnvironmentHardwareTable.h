/// Environment Hardware Table Memory Structure for the SDUapi.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/SDUapiEnvironmentHardwareTable.h Definitions/SDUapiEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the SDUapi.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117013-C0
    ///
    struct SDUapiEnvironmentHardwareTable
    {
        /// Current SDUapi Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// MON48VC High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VCRHigh;

        /// MON48VC Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VCRLow;

        /// MON5VC High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VCRHigh;

        /// MON5VC Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VCRLow;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// Reference voltage for API Monitoring ADCs
        HamJet::Types::HJTypes::Voltage APIADCVREF;

        /// MONp15VI High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONp15VIRHigh;

        /// MONp15VI Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONp15VIRLow;

        /// MONp15VI Gain value
        HamJet::Types::HJTypes::Gain MONp15VIGain;

        /// MONm15VI High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONm15VIRHigh;

        /// MONm15VI Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONm15VIRLow;

        /// MONm15VI Gain value
        HamJet::Types::HJTypes::Gain MONm15VIGain;

        /// VINA High resistor value
        HamJet::Types::HJTypes::ResistanceHigh VINARHigh;

        /// VINA Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh VINARLow;

        /// VINA Gain value
        HamJet::Types::HJTypes::Gain VINAGain;

        /// VINB High resistor value
        HamJet::Types::HJTypes::ResistanceHigh VINBRHigh;

        /// VINB Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh VINBRLow;

        /// VINB Gain value
        HamJet::Types::HJTypes::Gain VINBGain;

        /// MON3V3I High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3IRHigh;

        /// MON3V3I Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3IRLow;

        /// MON3V3I Gain value
        HamJet::Types::HJTypes::Gain MON3V3IGain;


        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD1[2];

        static const SDUapiEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
