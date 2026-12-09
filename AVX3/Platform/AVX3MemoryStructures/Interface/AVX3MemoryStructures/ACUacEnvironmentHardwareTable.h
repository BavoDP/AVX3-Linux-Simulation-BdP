/// Environment Hardware Table Memory Structure for the ACUac.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/ACUacEnvironmentHardwareTable.h Definitions/ACUacEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the ACUac.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117026-B
    ///
    struct ACUacEnvironmentHardwareTable
    {
        /// Current ACUac Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x03;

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

        /// NMEA2K 12VN2 Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow MONNMEA2K12VN2RShunt;

        /// NMEA2K 12VN High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONNMEA2K12VNRHigh;

        /// NMEA2K 12VN Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONNMEA2K12VNRLow;

        /// NMEA2K 5VN High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONNMEA2K5VNRHigh;

        /// NMEA2K 5VN Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONNMEA2K5VNRLow;

        /// NMEA2K 5VN Input resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONNMEA2K5VNRInput;

        /// SER 12VS2 Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow MONSER12VS2RShunt;

        /// SER 12VS High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSER12VSRHigh;

        /// SER 12VS Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSER12VSRLow;

        /// SER 5VS High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSER5VSRHigh;

        /// SER 5VS Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSER5VSRLow;

        /// SER 5VS Input resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSER5VSRInput;

        /// Is the CHIMU AHRS Device fitted to this unit?
        bool CHIMUFitted;

        /// Generated padding to align next field
        uint8_t PAD1;

        /// Orientation value for CHIMU AHRS Device
        HamJet::Types::HJTypes::UnityScalarBipolarLong CHIMUQw;

        HamJet::Types::HJTypes::UnityScalarBipolarLong CHIMUQx;

        HamJet::Types::HJTypes::UnityScalarBipolarLong CHIMUQy;

        HamJet::Types::HJTypes::UnityScalarBipolarLong CHIMUQz;

        /// Is the Xsens AHRS Device fitted to this unit?
        bool XSENSFitted;

        /// Is the Invensense 1 IMU Device fitted to this unit?
        /// NOTE: Only refers to the original Version 1 INVENSENSE
        bool INVENSENSE1Fitted;

        /// Is the Invensense 2 IMU Device fitted to this unit?
        /// NOTE: Only refers to the original Version 1 INVENSENSE
        bool INVENSENSE2Fitted;

        /// Generated padding for section alignment
        uint8_t PAD2;

        // EXTENSION 1.1
        // XSENS Quaternion orientation with respect to the unit.
        // According to 'Advanced Controls.vsd' - AVX3_R2_MISC_113:
        // Quaternions are for Xsens mounted: "Bottom Side : X Rearward"

        /// Orientation value for XSENS AHRS Device
        HamJet::Types::HJTypes::UnityScalarBipolarLong XSENSQw;

        HamJet::Types::HJTypes::UnityScalarBipolarLong XSENSQx;

        HamJet::Types::HJTypes::UnityScalarBipolarLong XSENSQy;

        HamJet::Types::HJTypes::UnityScalarBipolarLong XSENSQz;

    
        // EXTENSION 1.2

        /// MON5VM High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMRHigh;

        /// MON5VM Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMRLow;

    
        // EXTENSION 1.3
        // INVENSENSE fitment options and Quaternion orientation with respect to the unit.

        /// Orientation value for INVENSENSE 1 IMU Device
        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSE1Qw;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSE1Qx;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSE1Qy;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSE1Qz;

        /// Orientation value for INVENSENSE 2 IMU Device
        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSE2Qw;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSE2Qx;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSE2Qy;

        HamJet::Types::HJTypes::UnityScalarBipolarLong INVENSENSE2Qz;

        /// Does the device have INVENSENSE 1, Version2 fitted?
        bool INVENSENSE1Version2Fitted;

        /// Does the device have INVENSENSE 2, Version2 fitted?
        bool INVENSENSE2Version2Fitted;

    
        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD3[2];

        static const ACUacEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
