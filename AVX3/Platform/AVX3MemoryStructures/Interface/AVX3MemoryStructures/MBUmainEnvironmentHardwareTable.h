/// Environment Hardware Table Memory Structure for the MBUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/MBUmainEnvironmentHardwareTable.h Definitions/MBUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the MBUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117023-B0 and 117024-C0
    ///
    struct MBUmainEnvironmentHardwareTable
    {
        /// Current MBUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Angular range of Rotation Axis from the midpoint to the low end
        HamJet::Types::HJTypes::AngleDegrees AxisRRangeLow;

        /// Angular range of Rotation Axis from the midpoint to the high end
        HamJet::Types::HJTypes::AngleDegrees AxisRRangeHigh;

        /// Field value at the low calibration point of Rotation sensor
        HamJet::Types::HJTypes::FieldValue FieldRLow;

        /// Axis position at the low calibration point of Rotation sensor
        HamJet::Types::HJTypes::SignalBipolar AxisRLow;

        /// Generated padding to align next field
        uint8_t PAD1[2];

        /// Field value at the mid calibration point of Rotation sensor
        HamJet::Types::HJTypes::FieldValue FieldRMid;

        /// Axis position at the mid calibration point of Rotation sensor
        HamJet::Types::HJTypes::SignalBipolar AxisRMid;

        /// Generated padding to align next field
        uint8_t PAD2[2];

        /// Field value at the high calibration point of Rotation sensor
        HamJet::Types::HJTypes::FieldValue FieldRHigh;

        /// Axis position at the high calibration point of Rotation sensor
        HamJet::Types::HJTypes::SignalBipolar AxisRHigh;

        /// Unnecessary padding manually added to first hand-cut table - now preserved forever
        uint8_t FILL0[2];

        /// Angular range of X Axis from the midpoint to the low end
        HamJet::Types::HJTypes::AngleDegrees AxisXRangeLow;

        /// Angular range of X Axis from the midpoint to the high end
        HamJet::Types::HJTypes::AngleDegrees AxisXRangeHigh;

        /// Field value at the low calibration point of X sensor
        HamJet::Types::HJTypes::FieldValue FieldXLow;

        /// Axis position at the low calibration point of X sensor
        HamJet::Types::HJTypes::SignalBipolar AxisXLow;

        /// Generated padding to align next field
        uint8_t PAD3[2];

        /// Field value at the mid calibration point of X sensor
        HamJet::Types::HJTypes::FieldValue FieldXMid;

        /// Axis position at the mid calibration point of X sensor
        HamJet::Types::HJTypes::SignalBipolar AxisXMid;

        /// Generated padding to align next field
        uint8_t PAD4[2];

        /// Field value at the high calibration point of X sensor
        HamJet::Types::HJTypes::FieldValue FieldXHigh;

        /// Axis position at the high calibration point of X sensor
        HamJet::Types::HJTypes::SignalBipolar AxisXHigh;

        /// Unnecessary padding manually added to first hand-cut table - now preserved forever
        uint8_t FILL1[2];

        /// Angular range of Y Axis from the midpoint to the low end
        HamJet::Types::HJTypes::AngleDegrees AxisYRangeLow;

        /// Angular range of Y Axis from the midpoint to the high end
        HamJet::Types::HJTypes::AngleDegrees AxisYRangeHigh;

        /// Field value at the low calibration point of Y sensor
        HamJet::Types::HJTypes::FieldValue FieldYLow;

        /// Axis position at the low calibration point of Y sensor
        HamJet::Types::HJTypes::SignalBipolar AxisYLow;

        /// Generated padding to align next field
        uint8_t PAD5[2];

        /// Field value at the mid calibration point of Y sensor
        HamJet::Types::HJTypes::FieldValue FieldYMid;

        /// Axis position at the mid calibration point of Y sensor
        HamJet::Types::HJTypes::SignalBipolar AxisYMid;

        /// Generated padding to align next field
        uint8_t PAD6[2];

        /// Field value at the high calibration point of Y sensor
        HamJet::Types::HJTypes::FieldValue FieldYHigh;

        /// Axis position at the high calibration point of Y sensor
        HamJet::Types::HJTypes::SignalBipolar AxisYHigh;

        /// Unnecessary padding manually added to first hand-cut table - now preserved forever
        uint8_t FILL2[2];

        /// Does the MBU have the Virtual Anchor button fitted?
        bool BTNVAFitted;

        /// Does the MBU have the Station Keeping button fitted?
        bool BTNSKFitted;

        /// Does the MBU have the Take Control button fitted?
        bool BTNTCFitted;

        /// Generated padding to align next field
        uint8_t PAD7;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// VA BTN not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNVANotPressedThreshold;

        /// VA BTN pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNVAPressedThreshold;

        /// SK BTN2 not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNSKNotPressedThreshold;

        /// SK BTN pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNSKPressedThreshold;

        /// TC BTN not pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNTCNotPressedThreshold;

        /// TC BTN pressed threshold voltage
        HamJet::Types::HJTypes::Voltage BTNTCPressedThreshold;

        /// MON48V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRHigh;

        /// MON48V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON48VRLow;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// MON5V Mouseboat Base High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMBRHigh;

        /// MON5V Mouseboat Base Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMBRLow;

        /// MON5V Mouseboat Handle High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMHRHigh;

        /// MON5V Mouseboat Handle Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMHRLow;

        /// MON5V Mouseboat Sensors  High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMSRHigh;

        /// MON5V Mouseboat Sensors Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMSRLow;

        uint16_t BTNVABalancedIlluminationMax;

        uint16_t BTNVABalancedIlluminationMin;

        uint16_t BTNSKBalancedIlluminationMax;

        uint16_t BTNSKBalancedIlluminationMin;

        uint16_t BTNTCBalancedIlluminationMax;

        uint16_t BTNTCBalancedIlluminationMin;

        uint16_t HDLWarningBalancedIlluminationMax;

        uint16_t HDLWarningBalancedIlluminationMin;

        uint16_t HDLIndicationBalancedIlluminationMax;

        uint16_t HDLIndicationBalancedIlluminationMin;

        uint16_t HDLIndicationDIMBalancedIlluminationMax;

        uint16_t HDLIndicationDIMBalancedIlluminationMin;

        uint16_t CTRLBalancedIlluminationMax;

        uint16_t CTRLBalancedIlluminationMin;

        uint16_t LOCKBalancedIlluminationMax;

        uint16_t LOCKBalancedIlluminationMin;


        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD8[2];

        static const MBUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
