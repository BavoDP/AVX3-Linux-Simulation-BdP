/// Class providing access to calibration data for the LCUmain device.
/// The data is read from the LCUmainEnvironmentHardwareTable.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/LCUmainEnvironmentHardwareTable.h"
#include "HamRTime/Patterns/SmartType.h"
#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"


// Types

namespace HamJet::Characteristics::Calibration
{
class LCUmainCalibration
{
public:

    static void Init();

    /// Accessors to the calibration data. If called before Init() has been called, will return error values

    /// Reference voltage for internal ADCs
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

    /// Not pressed threshold voltage for buttons
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNNotPressedThreshold;
    /// Pressed threshold voltage for buttons
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNPressedThreshold;

    /// Balanced Illumination
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED1to3BalancedIlluminationMax;            // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED1to3BalancedIlluminationMin;            // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED4BalancedIlluminationMax;               // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED4BalancedIlluminationMin;               // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED5to7and19BalancedIlluminationMax;       // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED5to7and19BalancedIlluminationMin;       // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED8to10BalancedIlluminationMax;           // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED8to10BalancedIlluminationMin;           // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED11to13and20BalancedIlluminationMax;     // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED11to13and20BalancedIlluminationMin;     // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED14BalancedIlluminationMax;              // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED14BalancedIlluminationMin;              // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED15BalancedIlluminationMax;              // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED15BalancedIlluminationMin;              // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED16BalancedIlluminationMax;              // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED16BalancedIlluminationMin;              // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED17BalancedIlluminationMax;              // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED17BalancedIlluminationMin;              // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LED18BalancedIlluminationMax;              // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LED18BalancedIlluminationMin;              // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LCDK1BalancedIlluminationMax;              // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LCDK1BalancedIlluminationMin;              // 0%
    static HamJet::RTE::Patterns::SmartType<uint16_t, UINT16_MAX> LCDK2BalancedIlluminationMax;              // 100%
    static HamJet::RTE::Patterns::SmartType<uint16_t,          0> LCDK2BalancedIlluminationMin;              // 0%

    // Status - is the calibration data OK?
    static ErrorNo Status;

private:

    // Private constructor as this is a static class
    LCUmainCalibration() = delete;

    static void UpdateFrom1v0();
    static void UpdateExtendedFrom1v1();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::LCUmainEnvironmentHardwareTable* _plcumainEnvironmentHardwareTable;

};
// class LCUmainCalibration

}
// namespace HamJet::Characteristics::Calibration
