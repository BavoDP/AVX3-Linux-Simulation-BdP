/// Environment Hardware Table Memory Structure for the PCUmain.
/// This structure contains calibration and population data.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/MemoryStructure.h.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Interface/AVX3MemoryStructures/PCUmainEnvironmentHardwareTable.h Definitions/PCUmainEnvironmentHardwareTable.xml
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
    /// Environment Hardware Table Memory Structure for the PCUmain.
    /// This structure contains calibration and population data.
    /// ===== WARNING: =====
    /// This structure is controlled as it is used in Manufacturing.
    /// Changes to this structure CAN lead to Engineering Change Notices (ECNs) which affect part numbering.
    /// PENDING: Simulation values could depend on PCBA schematic revision - These values are from 117020-B/117021-B
    ///
    struct PCUmainEnvironmentHardwareTable
    {
        /// Current PCUmain Environment Hardware Table Format number
        static constexpr uint16_t FormatMajor = 0x01;
        static constexpr uint16_t FormatMinor = 0x00;

        /// Common Header information
        HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::Header Header;

        /// Reference voltage for internal ADCs
        HamJet::Types::HJTypes::Voltage InternalADCVREF;

        /// MON5V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRHigh;

        /// MON5V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VRLow;

        /// MON5VS High resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VSRHigh;

        /// MON5VS Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh MON5VSRLow;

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

        /// JETBUSA48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow JETBUSA48VRShunt;

        /// JETBUSA24V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSA24VRHigh;

        /// JETBUSA24V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSA24VRLow;

        /// JETBUSA24V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow JETBUSA24VRShunt;

        /// JETBUSB48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow JETBUSB48VRShunt;

        /// JETBUSB24V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSB24VRHigh;

        /// JETBUSB24V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh JETBUSB24VRLow;

        /// JETBUSB24V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow JETBUSB24VRShunt;

        /// VESSELBUS48V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow VESSELBUS48VRShunt;

        /// VESSELBUS24V High resistor value
        HamJet::Types::HJTypes::ResistanceHigh VESSELBUS24VRHigh;

        /// VESSELBUS24V Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh VESSELBUS24VRLow;

        /// VESSELBUS24V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow VESSELBUS24VRShunt;

        /// PWRINA24V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow PWRINA24VRShunt;

        /// PWRINB24V Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow PWRINB24VRShunt;

        /// GBDRIVE Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBDRIVERShunt;

        /// GBNEUTRAL Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBNEUTRALRShunt;

        /// GBBACKFLUSH Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBBACKFLUSHRShunt;

        /// GBPOWER24VINT Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBPOWER24VINTRShunt;

        /// GBPOWER24VE High resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBPOWER24VERHigh;

        /// GBPOWER24VE Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh GBPOWER24VERLow;

        /// GBPOWER24VE Shunt resistor value
        HamJet::Types::HJTypes::ResistanceSuperLow GBPOWER24VERShunt;

        /// Reference voltage for External Throttle Monitor Primary ADC
        HamJet::Types::HJTypes::Voltage ThrottleMonitorPADCVREF;

        /// TPMONREF High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONREFRHigh;

        /// TPMONREF Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONREFRLow;

        /// TPMONREF Gain value
        HamJet::Types::HJTypes::Gain TPMONREFGain;

        /// TPMONIOUTDRV High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONIOUTDRVRHigh;

        /// TPMONIOUTDRV Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONIOUTDRVRLow;

        /// TPMONIOUTDRV Gain value
        HamJet::Types::HJTypes::Gain TPMONIOUTDRVGain;

        /// TPMONVOUTDRV High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONVOUTDRVRHigh;

        /// TPMONVOUTDRV Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONVOUTDRVRLow;

        /// TPMONVOUTDRV Gain value
        HamJet::Types::HJTypes::Gain TPMONVOUTDRVGain;

        /// TPMON3V4 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMON3V4RHigh;

        /// TPMON3V4 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMON3V4RLow;

        /// TPMON3V4 Gain value
        HamJet::Types::HJTypes::Gain TPMON3V4Gain;

        /// TPMON4V5 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMON4V5RHigh;

        /// TPMON4V5 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMON4V5RLow;

        /// TPMON4V5 Gain value
        HamJet::Types::HJTypes::Gain TPMON4V5Gain;

        /// TPMON14V7 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMON14V7RHigh;

        /// TPMON14V7 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMON14V7RLow;

        /// TPMON14V7 Gain value
        HamJet::Types::HJTypes::Gain TPMON14V7Gain;

        /// TPMONBIAS High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONBIASRHigh;

        /// TPMONBIAS Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONBIASRLow;

        /// TPMONBIAS Gain value
        HamJet::Types::HJTypes::Gain TPMONBIASGain;

        /// TPMONBREF High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONBREFRHigh;

        /// TPMONBREF Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TPMONBREFRLow;

        /// TPMONBREF Gain value
        HamJet::Types::HJTypes::Gain TPMONBREFGain;

        /// Throttle P Bias Output Digital Pot resistance value
        HamJet::Types::HJTypes::ResistanceHigh TPBIASDIGITALPOTR;

        /// Reference voltage for External Throttle Monitor Secondary ADC
        HamJet::Types::HJTypes::Voltage ThrottleMonitorSADCVREF;

        /// TSMONREF High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONREFRHigh;

        /// TPMONREF Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONREFRLow;

        /// TPMONREF Gain value
        HamJet::Types::HJTypes::Gain TSMONREFGain;

        /// TSMONIOUTDRV High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONIOUTDRVRHigh;

        /// TSMONIOUTDRV Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONIOUTDRVRLow;

        /// TSMONIOUTDRV Gain value
        HamJet::Types::HJTypes::Gain TSMONIOUTDRVGain;

        /// TSMONVOUTDRV High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONVOUTDRVRHigh;

        /// TSMONVOUTDRV Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONVOUTDRVRLow;

        /// TSMONVOUTDRV Gain value
        HamJet::Types::HJTypes::Gain TSMONVOUTDRVGain;

        /// TSMON3V4 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMON3V4RHigh;

        /// TSMON3V4 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMON3V4RLow;

        /// TSMON3V4 Gain value
        HamJet::Types::HJTypes::Gain TSMON3V4Gain;

        /// TSMON4V5 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMON4V5RHigh;

        /// TSMON4V5 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMON4V5RLow;

        /// TSMON4V5 Gain value
        HamJet::Types::HJTypes::Gain TSMON4V5Gain;

        /// TSMON14V7 High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMON14V7RHigh;

        /// TSMON14V7 Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMON14V7RLow;

        /// TSMON14V7 Gain value
        HamJet::Types::HJTypes::Gain TSMON14V7Gain;

        /// TSMONBIAS High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONBIASRHigh;

        /// TSMONBIAS Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONBIASRLow;

        /// TSMONBIAS Gain value
        HamJet::Types::HJTypes::Gain TSMONBIASGain;

        /// TSMONBREF High resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONBREFRHigh;

        /// TSMONBREF Low resistor value
        HamJet::Types::HJTypes::ResistanceHigh TSMONBREFRLow;

        /// TSMONBREF Gain value
        HamJet::Types::HJTypes::Gain TSMONBREFGain;

        /// Throttle S Bias Output Digital Pot resistance value
        HamJet::Types::HJTypes::ResistanceHigh TSBIASDIGITALPOTR;


        // Padding so that CRC is over a multiple of 32 bits
        // None required!

        static const PCUmainEnvironmentHardwareTable* Get();

    };

}
}
}
// namespace HamJet::Structures::AVX3MemoryStructures


// Global Data

// Functions
