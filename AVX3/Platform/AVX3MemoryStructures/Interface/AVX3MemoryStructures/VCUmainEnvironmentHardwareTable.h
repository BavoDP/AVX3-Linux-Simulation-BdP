/// Environment Hardware Table Memory Structure for the VCUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/VCUmainEnvironmentHardwareTable.h Definitions/VCUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the VCUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117017-B (unless otherwise noted)
    ///
    struct VCUmainEnvironmentHardwareTable
    {
        /// Current VCUmain Environment Hardware Table Format number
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

        /// MONSTN48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow MONSTN48VRShunt;

        /// MONSTN5V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow MONSTN5VRShunt;

        /// MONEXT48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow MONEXT48VRShunt;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// MONSTN5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSTN5VRHigh;

        /// MONSTN5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSTN5VRLow;


        // EXTENSION 1.1
        // INVENSENSE fitment options and Quaternion orientation with respect to the unit.

        /// Does the device have INVENSENSE Version1 fitted?
        bool INVENSENSEVersion1Fitted;

        /// Does the device have INVENSENSE Version2 fitted?
        bool INVENSENSEVersion2Fitted;

        /// Generated padding to align next field
        uint8_t PAD1[2];

        /// Orientation value for INVENSENSE IMU Device
        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSEQw;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSEQx;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSEQy;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSEQz;

    
        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const VCUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
