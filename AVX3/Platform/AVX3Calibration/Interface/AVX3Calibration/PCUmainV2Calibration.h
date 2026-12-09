/// Class providing access to calibration data for the PCUmain-v2 device.
/// The data is read from the PCUmainV2EnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUmainV2EnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
class PCUmainV2Calibration
{
public:

    static void Init();

    // Status - is the calibration data OK?
    static ErrorNo Status;

    /// Accessors to the calibration data. If called before Init() has been called, will return
    /// error values

    /// Reference voltage for internal ADCs
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

    /// Reference voltage for External Throttle Monitor Primary ADC
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> ThrottleMonitorPADCVREF;

    /// Reference voltage for External Throttle Monitor Secondary ADC
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> ThrottleMonitorSADCVREF;

    /// Reference voltage for External Power Monitor ADC
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> MicroPowerMonitorADCVREF;

    /// Reference voltage for External GB Control Power Monitor ADC
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> GBMonitorControlADCVREF;

    /// Reference voltage for Bias potentiometer in schematic 117027B0
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BiasVREF;

    /// Voltage drop over Bias diode (D18_A in schematic 117027B0)
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BiasDiodeV;

private:

    // Private constructor as this is a static class
    PCUmainV2Calibration() = delete;

    static void UpdateFrom1v0();
    static void UpdateExtendedFrom1v1();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::PCUmainV2EnvironmentHardwareTable* _ppcumainEnvironmentHardwareTable;

};

}
}
}
