/// Class providing access to calibration data for the SDUmain device.
/// The data is read from the SDUmainEnvironmentHardwareTable
///
/// @file   SDUmainCalibration.h
/// @date   25/11/2016
///

#ifndef __SDUMAINCALIBRATION__
#define __SDUMAINCALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/SDUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class SDUmainCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If accessed before Init() default values are returned.

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        /// Not pressed threshold voltage for buttons
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNNotPressedThreshold;
        /// Pressed threshold voltage for buttons
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNPressedThreshold;

        /// Balanced Illuminaton
        // IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN1BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3276> BTN1BalancedIlluminationMin;        // 5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN2BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3276> BTN2BalancedIlluminationMin;        // 5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN3BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3276> BTN3BalancedIlluminationMin;        // 5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN4BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3276> BTN4BalancedIlluminationMin;        // 5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN5BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3276> BTN5BalancedIlluminationMin;        // 5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN6BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 2949> BTN6BalancedIlluminationMin;        // 4.5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN7BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 9830> BTN7BalancedIlluminationMin;        // 15%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN8BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 9830> BTN8BalancedIlluminationMin;        // 15%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN9BalancedIlluminationMax;       // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 9830> BTN9BalancedIlluminationMin;        // 15%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN10BalancedIlluminationMax;      // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 196> BTN10BalancedIlluminationMin;        // 0.3%

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        SDUmainCalibration() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::SDUmainEnvironmentHardwareTable* _psdumainEnvironmentHardwareTable;

    }; // class SDUmainCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __SDUMAINCALIBRATION__
