/// Class providing access to calibration data for the PCUmain device.
/// The data is read from the PCUmainEnvironmentHardwareTable
///
/// @file   PCUmainCalibration.h
/// @date   03/10/2016
///

#ifndef __PCUMAINCALIBRATION__
#define __PCUMAINCALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUmainEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
class PCUmainCalibration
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

    // IMPORTANT: Default values are targeted to production units shipped without extended tables
    /// Reference voltage for Bias potentiometer in schematic 117020B
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, 3400> BiasVREF;
    /// Voltage drop over FET Q10_A/B in schematic 117020B (The diode doesn't exist on V1 PCUs)
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, 300> BiasDiodeV;

private:

    // Private constructor as this is a static class
    PCUmainCalibration() = delete;

    static void UpdateFrom1v0();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::PCUmainEnvironmentHardwareTable* _ppcumainEnvironmentHardwareTable;

}; // class PCUmainCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __PCUMAINCALIBRATION__
