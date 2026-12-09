/// Class providing access to calibration data for the MBU main device.
/// The data is read from the MBUmainEnvironmentHardwareTable
///
/// @file   MBUmainCalibration.h
/// @date   11/05/2017
///

#ifndef __MBUMAINCALIBRATION__
#define __MBUMAINCALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/MBUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class MBUmainCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If accessed before Init() default values are returned.

        /// Angular range of Rotation Axis from the midpoint on the low side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> AxisRRangeLow;
        /// Angular range of Rotation Axis from the midpoint on the high side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> AxisRRangeHigh;

        /// Field value at the low calibration point on FieldR
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldRLow;
        /// Axis position at the low calibration point on FieldR
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisRLow;

        /// Field value at the mid calibration point on FieldR
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldRMid;
        /// Axis position at the mid calibration point on FieldR
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisRMid;

        /// Field value at the high calibration point on FieldR
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldRHigh;
        /// Axis position at the high calibration point on FieldR
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisRHigh;

        /// Angular range of Axis X from the midpoint on the low side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> AxisXRangeLow;
        /// Angular range of Axis X from the midpoint on the high side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> AxisXRangeHigh;

        /// Field value at the low calibration point on FieldX
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldXLow;
        /// Axis position at the low calibration point on FieldX
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisXLow;

        /// Field value at the mid calibration point on FieldX
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldXMid;
        /// Axis position at the mid calibration point on FieldX
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisXMid;

        /// Field value at the high calibration point on FieldX
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldXHigh;
        /// Axis position at the high calibration point on FieldX
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisXHigh;

        /// Angular range of Axis Y from the midpoint on the low side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> AxisYRangeLow;
        /// Angular range of Axis Y from the midpoint on the high side
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::AngleDegrees::BaseT, HamJet::Types::HJTypes::AngleDegrees::Error> AxisYRangeHigh;

        /// Field value at the low calibration point on FieldY
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldYLow;
        /// Axis position at the low calibration point on FieldY
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisYLow;

        /// Field value at the mid calibration point on FieldY
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldYMid;
        /// Axis position at the mid calibration point on FieldY
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisYMid;

        /// Field value at the high calibration point on FieldY
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::FieldValue::BaseT, HamJet::Types::HJTypes::FieldValue::Error> FieldYHigh;
        /// Axis position at the high calibration point on FieldY
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::SignalBipolar::BaseT, HamJet::Types::HJTypes::SignalBipolar::Error> AxisYHigh;

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        /// BTNVA not pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNVANotPressedThreshold;
        /// BTNVA pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNVAPressedThreshold;

        /// BTNSK not pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNSKNotPressedThreshold;
        /// BTNSK pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNSKPressedThreshold;

        /// BTNTC not pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNTCNotPressedThreshold;
        /// BTNTC pressed threshold voltage
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BTNTCPressedThreshold;


        /// Balanced Illuminaton
        // PENDING: Default values are set to ?
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNVABalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNVABalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNSKBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNSKBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNTCBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> BTNTCBalancedIlluminationMin;

        // The indicators on the Handle are 'ganged together' in terms of brightness to just 3 PWM Duty Cycles
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> HDLWarningBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> HDLWarningBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> HDLIndicationBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> HDLIndicationBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> HDLIndicationDIMBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> HDLIndicationDIMBalancedIlluminationMin;

        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> CTRLBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> CTRLBalancedIlluminationMin;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> LOCKBalancedIlluminationMax;
        static HamJet::RTE::Patterns::SmartType<uint16_t, 65535> LOCKBalancedIlluminationMin;

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        MBUmainCalibration() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::MBUmainEnvironmentHardwareTable* _pMBUmainEnvironmentHardwareTable;

    }; // class MBUmainCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __MBUMAINCALIBRATION__
