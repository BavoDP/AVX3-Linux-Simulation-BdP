/// Environment Hardware Table Memory Structure for the JCUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/JCUmainEnvironmentHardwareTable.h Definitions/JCUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the JCUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117018-B/117019-B  (unless otherwise noted)
    /// See "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\
    /// 2016-04 Schematic Reviews\Work\JCU-117022-C0-20180116\HW Tables And Sensor Transfer Functions.xlsx"
    ///
    struct JCUmainEnvironmentHardwareTable
    {
        /// Current JCUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x03;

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

        /// MON13V6 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON13V6RHigh;

        /// MON13V6 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON13V6RLow;

        /// MON12V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON12VRHigh;

        /// MON12V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON12VRLow;

        /// MONPOS5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONPOS5VRHigh;

        /// MONPOS5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONPOS5VRLow;

        /// STR High resistor value
        HamJet::Types::HJTypes::ResistanceHigh STRRHigh;

        /// STR Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh STRRLow;

        /// REV High resistor value
        HamJet::Types::HJTypes::ResistanceHigh REVRHigh;

        /// REV Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh REVRLow;

        /// MONSNS5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSNS5VRHigh;

        /// MONSNS5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONSNS5VRLow;

        /// MONJHPU5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONJHPU5VRHigh;

        /// MONJHPU5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONJHPU5VRLow;

        /// MONFLEX12V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONFLEX12VRHigh;

        /// MONFLEX12V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONFLEX12VRLow;

        /// MONRPM12V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONRPM12VRHigh;

        /// MONRPM12V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MONRPM12VRLow;

        /// FLEX4TO20MA Sense resistor value
        HamJet::Types::HJTypes::ResistanceVeryLow FLEX4TO20MARSense;

        /// FLEX4TO20MA Op-Amp Gain value
        HamJet::Types::HJTypes::Gain FLEX4TO20MAGain;

        /// JHPUTEMP High resistor value
        HamJet::Types::HJTypes::ResistanceHigh JHPUTEMPRHigh;

        /// JHPUTEMP Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh JHPUTEMPRLow;

        /// JHPUTEMP Op-Amp Gain value
        HamJet::Types::HJTypes::Gain JHPUTEMPGain;

        /// JHPULVL High resistor value
        HamJet::Types::HJTypes::ResistanceHigh JHPULVLRHigh;

        /// JHPULVL Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh JHPULVLRLow;

        /// JHPULVL Op-Amp Gain value
        HamJet::Types::HJTypes::Gain JHPULVLGain;

        /// BRNGLVL High resistor value
        HamJet::Types::HJTypes::ResistanceHigh BRNGLVLRHigh;

        /// BRNGLVL Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh BRNGLVLRLow;

        /// BRNGLVL Op-Amp Gain value
        HamJet::Types::HJTypes::Gain BRNGLVLGain;

        /// FLEXRES Transfer Function x^2 Coefficient value
        /// NOTE!!! DEPRECATED in 1.3 - Use the FLEXRES Resistor values and gains below instead!!!"
        HamJet::Types::HJTypes::Gain DeprecatedFLEXRESCoefficienta2;

        /// FLEXRES Transfer Function x^1 Coefficient value
        /// NOTE!!! DEPRECATED in 1.3 - Use the FLEXRES Resistor values and gains below instead!!!"
        HamJet::Types::HJTypes::Gain DeprecatedFLEXRESCoefficientb1;

        /// FLEXRES Transfer Function x^0 Coefficient value
        /// NOTE!!! DEPRECATED in 1.3 - Use the FLEXRES Resistor values and gains below instead!!!"
        HamJet::Types::HJTypes::Gain DeprecatedFLEXRESCoefficientc0;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// SNSSTRPORT Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow SNSSTRPORTRShunt;

        /// SNSSTRSTBD Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow SNSSTRSTBDRShunt;

        /// SNSREVUP Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow SNSREVUPRShunt;

        /// SNSREVDN Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow SNSREVDNRShunt;

        /// Generated padding for section alignment
        uint8_t PAD1[2];

        // EXTENSION 1.1
        // Single-Board JCU (117022) Rev B/C

        /// FLEX4TO20MA High resistor value
        HamJet::Types::HJTypes::ResistanceHigh FLEX4TO20MARHigh;

        /// FLEX4TO20MA Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh FLEX4TO20MARLow;

    
        // EXTENSION 1.2
        // Single-Board JCU (117022) Rev B/C
        // For JCU 117022A Schematic "117022A_AVX3_JCU_SensorsJHPU.SchDoc"
        // - Off (OPEN - Oil OK) = 1.96V
        // - On (CLOSED - Oil Low Warning) = 2.77V
        // - Unplugged/Fault = 3.3V
        // These values also apply to ALL versions of 117019 Schematic (I believe).
        // 
        // For JCU 117022B0/C0 Schematic "117022B/C0_AVX3_JCU_ChannelIsolation.SchDoc"
        // - Off (OPEN - Oil OK) = 1.70V
        // - Unplugged/Fault = 2.25V
        // - On (CLOSED - Oil Low Warning) = 3.3V
        // 
        // Due to the closeness of the 117019/117022A 'Off' Level (1.96V) and the 117022B/C 'Fault' Level (2.25V), we cannot
        // use Thresholds that will safely distinguish these states for ALL versions of PCBA. Therefore these must now come
        // from Environment Hardware Tables.

        /// ON Threshold for TTL-based Switch Sensor Inputs
        HamJet::Types::HJTypes::Voltage TTLSwitchOnThreshold;

        /// OFF Threshold for TTL-based Switch Sensor Inputs
        HamJet::Types::HJTypes::Voltage TTLSwitchOffThreshold;

    
        // EXTENSION 1.3
        // Previously the table included transfer function values to convert the FLEXRES ADC reading to a temperature.
        // This is dependent on the sensor plugged in which could change, so this does not belong in the Hardware Table.
        // The following entries have been marked as deprecated:
        // - DeprecatedFLEXRESCoefficientc0
        // - DeprecatedFLEXRESCoefficientb1
        // - DeprecatedFLEXRESCoefficienta2
        // 
        // In place of these the Hardware Table now includes parameters needed to convert the voltage at the ADC pin into a
        // resistance. Coefficients for conversion of Resistance to Temperature are provided by other means (e.g. in the Node Record).
        // See "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\
        // 2016-04 Schematic Reviews\Work\JCU-117022-C0-20180116\HW Tables And Sensor Transfer Functions.xlsx"

        /// FLEXRES V to R transfer function 'C' parameter
        /// The transfer is assumed to be of the form: Resistance = M * Voltage + C
        HamJet::Types::HJTypes::ResistanceVeryLow FLEXRESVoltageToResistanceCoefficientC;

        /// FLEXRES V to R transfer function 'M' parameter
        /// The transfer is assumed to be of the form: Resistance = M * Voltage + C.\n Units are centi-Ohms per milli-Volt
        HamJet::Types::HJTypes::Gain FLEXRESVoltageToResistanceCoefficientM;

        /// 'OFF' Threshold voltages for Simple (Open/Closed) Switch Absolute Sensors
        /// ( V < Threshold = OFF, V >= Threshold: On )
        HamJet::Types::HJTypes::Voltage SimpleSwitchOffThreshold;

        /// FLEX4TO20MA Unplugged threshold - May legitimately be NotFitted
        /// ( V <= Threshold-Low: Unplugged )
        HamJet::Types::HJTypes::Voltage FLEX4TO20MAUnpluggedThresholdLow;

        /// FLEX4TO20MA Unplugged threshold - May legitimately be NotFitted
        /// ( V >= Threshold-High: Unplugged )
        HamJet::Types::HJTypes::Voltage FLEX4TO20MAUnpluggedThresholdHigh;

        /// FLEXRES Unplugged threshold - May legitimately be NotFitted
        /// ( V <= Threshold-Low: Unplugged )
        HamJet::Types::HJTypes::Voltage FLEXRESUnpluggedThresholdLow;

        /// FLEXRES Unplugged threshold - May legitimately be NotFitted
        /// ( V >= Threshold-High: Unplugged )
        HamJet::Types::HJTypes::Voltage FLEXRESUnpluggedThresholdHigh;

    
        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD2[2];

        static const JCUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
