/// Environment Hardware Table Memory Structure for the CIUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/CIUmainEnvironmentHardwareTable.h Definitions/CIUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the CIUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117001C and 117006C (unless otherwise noted)
    ///
    struct CIUmainEnvironmentHardwareTable
    {
        /// Current CIUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x01;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Does the device have MLX1 fitted?
        bool MLX1Fitted;

        /// Generated padding to align next field
        uint8_t PAD1;

        /// Angular range of Axis 1 from the midpoint to the low end
        HamJet::Types::HJTypes::AngleDegrees Axis1RangeLow;

        /// Angular range of Axis 1 from the midpoint to the high end
        HamJet::Types::HJTypes::AngleDegrees Axis1RangeHigh;

        /// Generated padding to align next field
        uint8_t PAD2[2];

        /// Field value at the low calibration point on MLX1
        HamJet::Types::HJTypes::FieldValue MLX1Low;

        /// Axis position at the low calibration point on MLX1
        HamJet::Types::HJTypes::SignalBipolar Axis1Low;

        /// Generated padding to align next field
        uint8_t PAD3[2];

        /// Field value at the mid calibration point on MLX1
        HamJet::Types::HJTypes::FieldValue MLX1Mid;

        /// Axis position at the mid calibration point on MLX1
        HamJet::Types::HJTypes::SignalBipolar Axis1Mid;

        /// Generated padding to align next field
        uint8_t PAD4[2];

        /// Field value at the high calibration point on MLX1
        HamJet::Types::HJTypes::FieldValue MLX1High;

        /// Axis position at the high calibration point on MLX1
        HamJet::Types::HJTypes::SignalBipolar Axis1High;

        /// Does the device have MLX2 fitted?
        bool MLX2Fitted;

        /// Generated padding to align next field
        uint8_t PAD5;

        /// Angular range of Axis 2 from the midpoint to the low end
        HamJet::Types::HJTypes::AngleDegrees Axis2RangeLow;

        /// Angular range of Axis 2 from the midpoint to the high end
        HamJet::Types::HJTypes::AngleDegrees Axis2RangeHigh;

        /// Field value at the low calibration point on MLX2
        HamJet::Types::HJTypes::FieldValue MLX2Low;

        /// Axis position at the low calibration point on MLX2
        HamJet::Types::HJTypes::SignalBipolar Axis2Low;

        /// Generated padding to align next field
        uint8_t PAD6[2];

        /// Field value at the mid calibration point on MLX2
        HamJet::Types::HJTypes::FieldValue MLX2Mid;

        /// Axis position at the mid calibration point on MLX2
        HamJet::Types::HJTypes::SignalBipolar Axis2Mid;

        /// Generated padding to align next field
        uint8_t PAD7[2];

        /// Field value at the high calibration point on MLX2
        HamJet::Types::HJTypes::FieldValue MLX2High;

        /// Axis position at the high calibration point on MLX2
        HamJet::Types::HJTypes::SignalBipolar Axis2High;

        /// Does the device have BTN1 fitted?
        bool BTN1Fitted;

        /// Does the device have BTN2 fitted?
        bool BTN2Fitted;

        /// Does the device have BTN3 fitted?
        bool BTN3Fitted;

        /// Generated padding to align next field
        uint8_t PAD8;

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

        /// Is the LED Driver fitted to this unit?
        bool LEDDriverFitted;

        /// Generated padding to align next field
        uint8_t PAD9;

        /// BTN3 not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTN3NotPressedThreshold;

        /// BTN3 pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTN3PressedThreshold;

        /// Generated padding for section alignment
        uint8_t PAD10[2];

        // EXTENSION 1.1
        // Illumination balancing values

        uint16_t BTNBalancedIlluminationMax;

        uint16_t BTNBalancedIlluminationMin;

        uint16_t CTRLBalancedIlluminationMax;

        uint16_t CTRLBalancedIlluminationMin;

        uint16_t LOCKBalancedIlluminationMax;

        uint16_t LOCKBalancedIlluminationMin;

    
        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const CIUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
