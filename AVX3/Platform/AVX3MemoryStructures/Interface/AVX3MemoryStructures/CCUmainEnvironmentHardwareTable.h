/// Environment Hardware Table Memory Structure for the CCUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/CCUmainEnvironmentHardwareTable.h Definitions/CCUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the CCUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117904-A0 (unless otherwise noted)
    ///
    struct CCUmainEnvironmentHardwareTable
    {
        /// Current CCUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x01;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// MON24V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON24VRHigh;

        /// MON24V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON24VRLow;

        /// MON13V2J High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON13V2JRHigh;

        /// MON13V2J Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON13V2JRLow;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// MON5VJ High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VJRHigh;

        /// MON5VJ Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VJRLow;

        /// MON3V3EG High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3EGRHigh;

        /// MON3V3EG Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3EGRLow;

        /// MON3V3J High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3JRHigh;

        /// MON3V3J Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3JRLow;

        /// MONPOSPWR High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONPOSPWRRHigh;

        /// MONPOSPWR Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONPOSPWRRLow;

        /// MON9VSTR High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON9VSTRRHigh;

        /// MON9VSTR Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON9VSTRRLow;

        /// MON9VREV High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON9VREVRHigh;

        /// MON9VREV Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON9VREVRLow;

        /// STR High resistor value
        HamJet::Types::HJTypes::ResistanceHigh STRRHigh;

        /// STR Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh STRRLow;

        /// REV High resistor value
        HamJet::Types::HJTypes::ResistanceHigh REVRHigh;

        /// REV Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh REVRLow;

        /// SNSPWRMON High resistor value
        HamJet::Types::HJTypes::ResistanceHigh SNSPWRMONRHigh;

        /// SNSPWRMON Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh SNSPWRMONRLow;

        /// SNS High resistor value
        HamJet::Types::HJTypes::ResistanceHigh SNSRHigh;

        /// SNS Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh SNSRLow;

        /// SNS4TO20MA High resistor value
        HamJet::Types::HJTypes::ResistanceHigh SNS4TO20MARHigh;

        /// SNS4TO20MA Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh SNS4TO20MARLow;

        /// SNS4TO20MA Sense resistor value
        HamJet::Types::HJTypes::ResistanceVeryLow SNS4TO20MARSense;

        /// SNSPT100 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh SNSPT100RHigh;

        /// SNSPT100 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh SNSPT100RLow;

        /// ON Threshold for TTL-based Switch Sensor Inputs
        HamJet::Types::HJTypes::Voltage TTLSwitchOnThreshold;

        /// OFF Threshold for TTL-based Switch Sensor Inputs
        HamJet::Types::HJTypes::Voltage TTLSwitchOffThreshold;

        /// 'OFF' Threshold voltages for Simple (Open/Closed) Switch Absolute Sensors
        /// ( V < Threshold = OFF, V >= Threshold: On )
        HamJet::Types::HJTypes::Voltage SimpleSwitchOffThreshold;

        /// SNS V to R transfer function 'M' parameter
        /// The transfer is assumed to be of the form: Resistance = M * Voltage +/- C.\n Units are centi-Ohms per milli-Volt
        HamJet::Types::HJTypes::Gain SNSVoltageToResistanceCoefficientM;

        /// SNS V to R transfer function 'C' parameter
        /// The transfer is assumed to be of the form: Resistance = M * Voltage +/- C
        HamJet::Types::HJTypes::ResistanceVeryLow SNSVoltageToResistanceCoefficientC;

        /// SNS V to R transfer function offset sign
        HamJet::Types::HJTypes::Discrete SNSVoltageToResistanceCoefficientCIsPositive;

        /// Generated padding to align next field
        uint8_t PAD1;

        /// SNS Unplugged threshold - May legitimately be NotFitted
        /// ( V <= Threshold-Low: Unplugged )
        HamJet::Types::HJTypes::Voltage SNSUnpluggedThresholdLow;

        /// SNS Unplugged threshold - May legitimately be NotFitted
        /// ( V >= Threshold-High: Unplugged )
        HamJet::Types::HJTypes::Voltage SNSUnpluggedThresholdHigh;

        /// PT100 Unplugged threshold - May legitimately be NotFitted
        /// ( V <= Threshold-Low: Unplugged )
        HamJet::Types::HJTypes::Voltage PT100UnpluggedThresholdLow;

        /// PT100 Unplugged threshold - May legitimately be NotFitted
        /// ( V >= Threshold-High: Unplugged )
        HamJet::Types::HJTypes::Voltage PT100UnpluggedThresholdHigh;

        /// GBDRIVE Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBDRIVERShunt;

        /// GBDRIVE3V8GI High resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBDRIVE3V8GIRHigh;

        /// GBDRIVE3V8GI Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBDRIVE3V8GIRLow;

        /// GBNEUTRAL Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBNEUTRALRShunt;

        /// GBNEUTRAL3V8GI High resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBNEUTRAL3V8GIRHigh;

        /// GBNEUTRAL3V8GI Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBNEUTRAL3V8GIRLow;

        /// GBBACKFLUSH Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBBACKFLUSHRShunt;

        /// GBBACKFLUSH3V8GI High resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBBACKFLUSH3V8GIRHigh;

        /// GBBACKFLUSH3V8GI Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBBACKFLUSH3V8GIRLow;

        /// Reference voltage for Bias potentiometer
        HamJet::Types::HJTypes::Voltage BiasVREF;

        /// Is the Bias Potentiometer Inverted?
        /// (U7_A/B in schematic 117904B0)
        HamJet::Types::HJTypes::Discrete BiasPotInversion;

        /// Generated padding to align next field
        uint8_t PAD2;

        /// Bias reference High resistor value
        /// (R181_A/B in schematic 117904B0)
        HamJet::Types::HJTypes::Resistance BiasRefRHigh;

        /// Total resistance of Bias Digital Pot
        /// (Total resistance in Pot 1 of AD5142B in schematic 117904B0)
        HamJet::Types::HJTypes::Resistance BiasPotR;

        /// Current Throttle Monitoring Shunt resistor value
        /// (R166_A/B in schematic 117904B0)
        HamJet::Types::HJTypes::ResistanceVeryLow ThrottleMonitorRShunt;


        // EXTENSION 1.1
        // Values for the hardware-controlled Throttle Output Mode.

        /// Value for Throttle MODE Digital Pot to select Voltage-driven Mode
        /// Zero - Wiper is at point B
        uint16_t ThrottleActuatorVoltageModePotValue;

        /// Value for Throttle MODE Digital Pot to select Current-driven Mode
        /// Max - Wiper is at point A
        uint16_t ThrottleActuatorCurrentModePotValue;

        /// Maximum Voltage available when Voltage-driven Mode is selected (0V minimum is assumed)
        /// Voltage Mode is fixed to the 0-10 V range
        HamJet::Types::HJTypes::Voltage ThrottleVoltageModeMax;

        /// Minimum Current available when Current-driven Mode is selected
        /// Current Mode is fixed to the 0-24 mA range
        HamJet::Types::HJTypes::CurrentUltraLow ThrottleCurrentModeMin;

        /// Maximum Current available when Current-driven Mode is selected
        /// Current Mode is fixed to the 0-24 mA range
        HamJet::Types::HJTypes::CurrentUltraLow ThrottleCurrentModeMax;

        /// Reference voltage for throttle actuator
        /// (VREF of U72_A/B in schematic 117904B0)
        HamJet::Types::HJTypes::Voltage ThrottleActuatorVREF;

    
        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const CCUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
