/// Environment Hardware Table Memory Structure for the xJUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/xJUmainEnvironmentHardwareTable.h Definitions/xJUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the xJUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: These could depend on PCBA schematic revision - These values are from 117901-A0
    ///
    struct xJUmainEnvironmentHardwareTable
    {
        /// Current xJUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Does the device have Axis R fitted?
        bool AxisRFitted;

        /// Is Axis R provided by MLX over SPI (or is it an internal ADC?)
        bool AxisRSPIFitted;

        /// Angular range of Axis R from the midpoint to the low end
        HamJet::Types::HJTypes::AngleDegrees AxisRRangeLow;

        /// Angular range of Axis R from the midpoint to the high end
        HamJet::Types::HJTypes::AngleDegrees AxisRRangeHigh;

        /// Generated padding to align next field
        uint8_t PAD1[2];

        /// Field value at the low calibration point on Axis R
        HamJet::Types::HJTypes::FieldValue FieldRLow;

        /// Axis position at the low calibration point on Axis R
        HamJet::Types::HJTypes::SignalBipolar AxisRLow;

        /// Generated padding to align next field
        uint8_t PAD2[2];

        /// Field value at the mid calibration point on Axis R
        HamJet::Types::HJTypes::FieldValue FieldRMid;

        /// Axis position at the mid calibration point on Axis R
        HamJet::Types::HJTypes::SignalBipolar AxisRMid;

        /// Generated padding to align next field
        uint8_t PAD3[2];

        /// Field value at the high calibration point on Axis R
        HamJet::Types::HJTypes::FieldValue FieldRHigh;

        /// Axis position at the high calibration point on Axis R
        HamJet::Types::HJTypes::SignalBipolar AxisRHigh;

        /// Does the device have Axis X fitted?
        bool AxisXFitted;

        /// Is Axis X provided by MLX over SPI (or is it an internal ADC?)
        bool AxisXSPIFitted;

        /// Angular range of Axis X from the midpoint to the low end
        HamJet::Types::HJTypes::AngleDegrees AxisXRangeLow;

        /// Angular range of Axis X from the midpoint to the high end
        HamJet::Types::HJTypes::AngleDegrees AxisXRangeHigh;

        /// Field value at the low calibration point on Axis X
        HamJet::Types::HJTypes::FieldValue FieldXLow;

        /// Axis position at the low calibration point on Axis X
        HamJet::Types::HJTypes::SignalBipolar AxisXLow;

        /// Generated padding to align next field
        uint8_t PAD4[2];

        /// Field value at the mid calibration point on Axis X
        HamJet::Types::HJTypes::FieldValue FieldXMid;

        /// Axis position at the mid calibration point on Axis X
        HamJet::Types::HJTypes::SignalBipolar AxisXMid;

        /// Generated padding to align next field
        uint8_t PAD5[2];

        /// Field value at the high calibration point on Axis X
        HamJet::Types::HJTypes::FieldValue FieldXHigh;

        /// Axis position at the high calibration point on Axis X
        HamJet::Types::HJTypes::SignalBipolar AxisXHigh;

        /// Does the device have Axis Y fitted?
        bool AxisYFitted;

        /// Is Axis Y provided by MLX over SPI (or is it an internal ADC?)
        bool AxisYSPIFitted;

        /// Angular range of Axis Y from the midpoint to the low end
        HamJet::Types::HJTypes::AngleDegrees AxisYRangeLow;

        /// Angular range of Axis Y from the midpoint to the high end
        HamJet::Types::HJTypes::AngleDegrees AxisYRangeHigh;

        /// Field value at the low calibration point on Axis Y
        HamJet::Types::HJTypes::FieldValue FieldYLow;

        /// Axis position at the low calibration point on Axis Y
        HamJet::Types::HJTypes::SignalBipolar AxisYLow;

        /// Generated padding to align next field
        uint8_t PAD6[2];

        /// Field value at the mid calibration point on Axis Y
        HamJet::Types::HJTypes::FieldValue FieldYMid;

        /// Axis position at the mid calibration point on Axis Y
        HamJet::Types::HJTypes::SignalBipolar AxisYMid;

        /// Generated padding to align next field
        uint8_t PAD7[2];

        /// Field value at the high calibration point on Axis Y
        HamJet::Types::HJTypes::FieldValue FieldYHigh;

        /// Axis position at the high calibration point on Axis Y
        HamJet::Types::HJTypes::SignalBipolar AxisYHigh;

        /// Does the device have BTNVA Fitted?
        bool BTNVAFitted;

        /// Does the device have BTNSK Fitted?
        bool BTNSKFitted;

        /// Does the device have BTNTC Fitted?
        bool BTNTCFitted;

        /// Generated padding to align next field
        uint8_t PAD8;

        /// BTNVA not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNVANotPressedThreshold;

        /// BTNVA pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNVAPressedThreshold;

        /// BTNSK not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNSKNotPressedThreshold;

        /// BTNSK pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNSKPressedThreshold;

        /// BTNTC not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNTCNotPressedThreshold;

        /// BTNTC pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNTCPressedThreshold;

        /// Is the Dead-man switch fitted?
        bool DMSWFitted;

        /// Generated padding to align next field
        uint8_t PAD9;

        /// Dead-man switch engaged threshold voltage
        /// Switch ENGAGED (ON) means the Man is ALIVE
        HamJet::Types::HJTypes::Voltage DMSWEngagedThreshold;

        /// Dead-man switch disengaged threshold voltage
        /// Switch DISENGAGED (OFF) means the Man is DEAD
        HamJet::Types::HJTypes::Voltage DMSWDisengagedThreshold;

        /// Is the Beeper fitted?
        bool BEEPFitted;

        /// Generated padding to align next field
        uint8_t PAD10;

        /// MON48V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRHigh;

        /// MON48V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRLow;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// BUF5VC High resistor value
        HamJet::Types::HJTypes::ResistanceHigh BUF5VCRHigh;

        /// BUF5VC Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh BUF5VCRLow;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        uint16_t BTNVABalancedIlluminationMax;

        uint16_t BTNVABalancedIlluminationMin;

        uint16_t BTNSKBalancedIlluminationMax;

        uint16_t BTNSKBalancedIlluminationMin;

        uint16_t BTNTCBalancedIlluminationMax;

        uint16_t BTNTCBalancedIlluminationMin;

        uint16_t WarningBalancedIlluminationMax;

        uint16_t WarningBalancedIlluminationMin;

        uint16_t Indication1BalancedIlluminationMax;

        uint16_t Indication1BalancedIlluminationMin;

        uint16_t CTRLBalancedIlluminationMax;

        uint16_t CTRLBalancedIlluminationMin;

        uint16_t LOCK1BalancedIlluminationMax;

        uint16_t LOCK1BalancedIlluminationMin;

        uint16_t LOCK2BalancedIlluminationMax;

        uint16_t LOCK2BalancedIlluminationMin;

        uint16_t Indication2BalancedIlluminationMax;

        uint16_t Indication2BalancedIlluminationMin;

        uint16_t JETanchorBalancedIlluminationMax;

        uint16_t JETanchorBalancedIlluminationMin;

        uint16_t SKBalancedIlluminationMax;

        uint16_t SKBalancedIlluminationMin;

        uint16_t VABalancedIlluminationMax;

        uint16_t VABalancedIlluminationMin;


        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const xJUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
