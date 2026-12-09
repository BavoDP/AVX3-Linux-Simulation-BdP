/// Environment Hardware Table Memory Structure for the PCUmain-V2.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/PCUmainV2EnvironmentHardwareTable.h Definitions/PCUmainV2EnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the PCUmain-V2.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117027-B0
    ///
    struct PCUmainV2EnvironmentHardwareTable
    {
        /// Current PCUmainV2 Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x01;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// MON3V3TC High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3TCRHigh;

        /// MON3V3TC Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3TCRLow;

        /// MON5VIA High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VIARHigh;

        /// MON5VIA Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VIARLow;

        /// MON5VIB High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VIBRHigh;

        /// MON5VIB Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VIBRLow;

        /// MON5VM High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMRHigh;

        /// MON5VM Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VMRLow;

        /// MON3V3M High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3MRHigh;

        /// MON3V3M Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3MRLow;

        /// MON5VG High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VGRHigh;

        /// MON5VG Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VGRLow;

        /// MON3V3G High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3GRHigh;

        /// MON3V3G Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON3V3GRLow;

        /// JETBUSA48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow JETBUSA48VRShunt;

        /// JETBUSA24V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSA24VRHigh;

        /// JETBUSA24V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSA24VRLow;

        /// JETBUSA5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSA5VRHigh;

        /// JETBUSA5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSA5VRLow;

        /// JETBUSB48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow JETBUSB48VRShunt;

        /// JETBUSB24 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSB24VRHigh;

        /// JETBUSB24 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSB24VRLow;

        /// JETBUSB5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSB5VRHigh;

        /// JETBUSB5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSB5VRLow;

        /// VESSELBUS48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow VESSELBUS48VRShunt;

        /// VESSELBUS24V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh VESSELBUS24VRHigh;

        /// VESSELBUS24V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh VESSELBUS24VRLow;

        /// PWRINA24V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow PWRINA24VRShunt;

        /// PWRINA24VS4 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh PWRINA24VS4RHigh;

        /// PWRINA24VS4 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh PWRINA24VS4RLow;

        /// PWRINA3V8PWR High resistor value
        HamJet::Types::HJTypes::ResistanceHigh PWRINA3V8PWRRHigh;

        /// PWRINA3V8PWR Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh PWRINA3V8PWRRLow;

        /// PWRINB24V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow PWRINB24VRShunt;

        /// PWRINB24VS4 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh PWRINB24VS4RHigh;

        /// PWRINB24VS4 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh PWRINB24VS4RLow;

        /// PWRINB3V8PWR High resistor value
        HamJet::Types::HJTypes::ResistanceHigh PWRINB3V8PWRRHigh;

        /// PWRINB3V8PWR Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh PWRINB3V8PWRRLow;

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

        /// GBPOWER24VINT Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBPOWER24VINTRShunt;

        /// GBPOWER24VE High resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBPOWER24VERHigh;

        /// GBPOWER24VE Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBPOWER24VERLow;

        /// Reference voltage for External Throttle Monitor Primary ADC
        HamJet::Types::HJTypes::Voltage ThrottleMonitorPADCVREF;

        /// TPMON14V7 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMON14V7RHigh;

        /// TPMON14V7 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMON14V7RLow;

        /// TPMONBREF High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONBREFRHigh;

        /// TPMONBREF Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONBREFRLow;

        /// Reference voltage for External Throttle Monitor Secondary ADC
        HamJet::Types::HJTypes::Voltage ThrottleMonitorSADCVREF;

        /// TSMON14V7 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMON14V7RHigh;

        /// TSMON14V7 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMON14V7RLow;

        /// TSMONBREF High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONBREFRHigh;

        /// TSMONBREF Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONBREFRLow;

        /// Reference voltage for External Power Monitor ADC
        HamJet::Types::HJTypes::Voltage MicroPowerMonitorADCVREF;

        /// Reference voltage for External GB Control Power Monitor ADC
        HamJet::Types::HJTypes::Voltage GBMonitorControlADCVREF;

        /// Reference voltage for Bias potentiometer
        HamJet::Types::HJTypes::Voltage BiasVREF;

        /// Voltage drop over Bias diode (D31_A/B in schematic 117027B0)
        HamJet::Types::HJTypes::Voltage BiasDiodeV;

        /// Is the Bias Potentiometer Inverted?
        /// (U133_A/B in schematic 117027B0)
        HamJet::Types::HJTypes::Discrete BiasPotInversion;

        /// Generated padding to align next field
        uint8_t PAD1;

        /// Total resistance in 'wiper' of Bias Digital Pot
        /// (R155_A/B + Rw of AD5141 in schematic 117020B)
        HamJet::Types::HJTypes::Resistance BiasPotWiperR;


        // EXTENSION 1.1

        /// Current Throttle Monitoring Shunt resistor value
        /// (R131_A/B in schematic 117027E0)
        HamJet::Types::HJTypes::ResistanceVeryLow ThrottleMonitorRShunt;

    
        // Padding so that CRC is over a multiple of 32 bits
        uint8_t PAD2[2];

        static const PCUmainV2EnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
