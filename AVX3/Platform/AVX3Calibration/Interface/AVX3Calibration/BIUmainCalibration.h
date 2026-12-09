/// Class providing access to calibration data for the BIUmain device.
/// The data is read from the BIUmainEnvironmentHardwareTable
///
/// @file   BIUmainCalibration.h
/// @date   18/10/2016
///

#ifndef __BIUMAINCALIBRATION__
#define __BIUMAINCALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/BIUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class BIUmainCalibration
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

        /// Balanced Illuminaton for lamps
        // IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
        static HamJet::RTE::Patterns::SmartType<uint16_t, 26214> LAMP2BalancedIlluminationMax;        // 40%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 131> LAMP2BalancedIlluminationMin;          // 0.2%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3604> LAMP5BalancedIlluminationMax;         // 5.5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 196> LAMP5BalancedIlluminationMin;          // 0.3%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3604> LAMP6BalancedIlluminationMax;         // 5.5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 196> LAMP6BalancedIlluminationMin;          // 0.3%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 13107> LAMP7BalancedIlluminationMax;        // 20%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 196> LAMP7BalancedIlluminationMin;          // 0.3%

        /// Balanced Illuminaton for trackbars
        // IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3604> TRACKBAR1BalancedIlluminationMax;     // 5.5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 131> TRACKBAR1BalancedIlluminationMin;      // 0.2%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3604> TRACKBAR2BalancedIlluminationMax;     // 5.5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 131> TRACKBAR2BalancedIlluminationMin;      // 0.2%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3604> TRACKBAR3BalancedIlluminationMax;     // 5.5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 131> TRACKBAR3BalancedIlluminationMin;      // 0.2%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 3604> TRACKBAR4BalancedIlluminationMax;     // 5.5%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 131> TRACKBAR4BalancedIlluminationMin;      // 0.2%

        /// Balanced Illumination values Mk II
        // IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
        // For version 1.1, they will be over-written from the non-A/B values in the table
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN1ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN1ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN1BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN1BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN2ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN2ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN2BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN2BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN3ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN3ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN3BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN3BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN4ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN4ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN4BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN4BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN5ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN5ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN5BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN5BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN6ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN6ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN6BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN6BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN7ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN7ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN7BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   327> BTN7BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN8ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   393> BTN8ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTN8BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   393> BTN8BBalancedIlluminationMin;

        static HamJet::RTE::Patterns::SmartType<uint16_t,  3604> LAMP1ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   131> LAMP1ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t,  3604> LAMP1BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,   131> LAMP1BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 26214> LAMP3ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,    65> LAMP3ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 26214> LAMP3BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,    65> LAMP3BBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 26214> LAMP4ABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,    65> LAMP4ABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 26214> LAMP4BBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t,    65> LAMP4BBalancedIlluminationMin;

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        BIUmainCalibration() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();
        static void UpdateExtendedFrom1v2();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::BIUmainEnvironmentHardwareTable* _pbiumainEnvironmentHardwareTable;

    }; // class BIUmainCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __BIUMAINCALIBRATION__
