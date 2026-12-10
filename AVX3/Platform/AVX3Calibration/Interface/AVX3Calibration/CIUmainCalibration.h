/// Class providing access to calibration data for the CIU main device.
/// The data is read from the CIUmainEnvironmentHardwareTable
///
/// @file   CIUmainCalibration.h
/// @date   21/06/2016
///

#ifndef __CIUMAINCALIBRATION__
#define __CIUMAINCALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/CIUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class CIUmainCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If accessed before Init() default values are returned.

        /// Angular range of Axis 1 from the midpoint on the low side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> Axis1RangeLow;
        /// Angular range of Axis 1 from the midpoint on the high side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> Axis1RangeHigh;

        /// Field value at the low calibration point on MLX1
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> MLX1Low;
        /// Axis position at the low calibration point on MLX1
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> Axis1Low;

        /// Field value at the mid calibration point on MLX1
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> MLX1Mid;
        /// Axis position at the mid calibration point on MLX1
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> Axis1Mid;

        /// Field value at the high calibration point on MLX1
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> MLX1High;
        /// Axis position at the high calibration point on MLX1
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> Axis1High;

        /// Angular range of Axis 2 from the midpoint on the low side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> Axis2RangeLow;
        /// Angular range of Axis 2 from the midpoint on the high side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> Axis2RangeHigh;

        /// Field value at the low calibration point on MLX2
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> MLX2Low;
        /// Axis position at the low calibration point on MLX2
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> Axis2Low;

        /// Field value at the mid calibration point on MLX2
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> MLX2Mid;
        /// Axis position at the mid calibration point on MLX2
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> Axis2Mid;

        /// Field value at the high calibration point on MLX2
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> MLX2High;
        /// Axis position at the high calibration point on MLX2
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> Axis2High;

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        /// BTN3 not pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTN3NotPressedThreshold;
        /// BTN3 pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTN3PressedThreshold;

        /// Balanced Illuminaton
        // IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNBalancedIlluminationMax;    // 100%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 262> BTNBalancedIlluminationMin;      // 0.4%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 49151> CTRLBalancedIlluminationMax;   // 75%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 131> CTRLBalancedIlluminationMin;     // 0.2%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 49151> LOCKBalancedIlluminationMax;   // 75%
        static HamJet::RTE::Patterns::SmartType<uint16_t, 131> LOCKBalancedIlluminationMin;     // 0.2%

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        CIUmainCalibration() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::CIUmainEnvironmentHardwareTable* _pciumainEnvironmentHardwareTable;

    }; // class CIUmainCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __CIUMAINCALIBRATION__
