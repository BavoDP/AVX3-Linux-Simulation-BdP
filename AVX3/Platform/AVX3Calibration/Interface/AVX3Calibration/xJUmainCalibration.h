/// Class providing access to calibration data for the xJU main device.
/// The data is read from the xJUmainEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/xJUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class xJUmainCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If accessed before Init() default values are returned.
        /// Angular range of Axis R from the midpoint to the low end
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT,
                                                HamJet::Types::HJTypes::AngleDegrees::Error> AxisRRangeLow;
        /// Angular range of Axis R from the midpoint to the high end
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT,
                                                HamJet::Types::HJTypes::AngleDegrees::Error> AxisRRangeHigh;
        /// Field value at the low calibration point on Axis R
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldRLow;
        /// Axis position at the low calibration point on MLX1
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisRLow;
        /// Field value at the mid calibration point on Axis R
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldRMid;
        /// Axis position at the mid calibration point on Axis R
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisRMid;
        /// Field value at the high calibration point on Axis R
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldRHigh;
        /// Axis position at the high calibration point on Axis R
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisRHigh;

        /// Angular range of Axis X from the midpoint to the low end
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT,
                                                HamJet::Types::HJTypes::AngleDegrees::Error> AxisXRangeLow;
        /// Angular range of Axis X from the midpoint to the high end
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT,
                                                HamJet::Types::HJTypes::AngleDegrees::Error> AxisXRangeHigh;
        /// Field value at the low calibration point on Axis X
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldXLow;
        /// Axis position at the low calibration point on Axis X
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisXLow;
        /// Field value at the mid calibration point on Axis X
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldXMid;
        /// Axis position at the mid calibration point on Axis X
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisXMid;
        /// Field value at the high calibration point on Axis X
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldXHigh;
        /// Axis position at the high calibration point on Axis X
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisXHigh;

        /// Angular range of Axis Y from the midpoint to the low end
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT,
                                                HamJet::Types::HJTypes::AngleDegrees::Error> AxisYRangeLow;
        /// Angular range of Axis Y from the midpoint to the high end
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT,
                                                HamJet::Types::HJTypes::AngleDegrees::Error> AxisYRangeHigh;
        /// Field value at the low calibration point on Axis Y
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldYLow;
        /// Axis position at the low calibration point on Axis Y
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisYLow;
        /// Field value at the mid calibration point on Axis Y
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldYMid;
        /// Axis position at the mid calibration point on Axis Y
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisYMid;
        /// Field value at the high calibration point on Axis Y
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT,
                                                HamJet::Types::HJTypes::FieldValue::Error> FieldYHigh;
        /// Axis position at the high calibration point on Axis Y
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT,
                                                HamJet::Types::HJTypes::SignalBipolar::Error> AxisYHigh;

        /// BTNVA not pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> BTNVANotPressedThreshold;
        /// BTNVA pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> BTNVAPressedThreshold;
        /// BTNSK not pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> BTNSKNotPressedThreshold;
        /// BTNSK pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> BTNSKPressedThreshold;
        /// BTNTC not pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> BTNTCNotPressedThreshold;
        /// BTNTC pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> BTNTCPressedThreshold;
        /// Dead-man switch engaged threshold voltage
        /// Switch ENGAGED (ON) means the Man is ALIVE
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> DMSWEngagedThreshold;
        /// Dead-man switch disengaged threshold voltage
        /// Switch DISENGAGED (OFF) means the Man is DEAD
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> DMSWDisengagedThreshold;

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        /// Illumination balancing values
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNVABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNVABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNSKBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNSKBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNTCBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNTCBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> WarningBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> WarningBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> Indication1BalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> Indication1BalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> Indication2BalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> Indication2BalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> CTRLBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> CTRLBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> LOCK1BalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> LOCK1BalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> LOCK2BalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> LOCK2BalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> JETanchorBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> JETanchorBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> SKBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> SKBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> VABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> VABalancedIlluminationMin;

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        xJUmainCalibration() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::xJUmainEnvironmentHardwareTable* _pxJUmainEnvironmentHardwareTable;

    };

}
}
}