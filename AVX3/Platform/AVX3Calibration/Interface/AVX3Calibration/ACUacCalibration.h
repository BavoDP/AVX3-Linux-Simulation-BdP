/// Class providing access to calibration data for the ACUac device.
/// The data is read from the ACUacEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/ACUacEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class ACUacCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If accessed before Init() default values are returned.

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        /// CHIMU Quaternion orientation with respect to the unit
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> CHIMUQw;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> CHIMUQx;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> CHIMUQy;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> CHIMUQz;

        /// XSENS Quaternion orientation with respect to the unit
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> XSENSQw;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> XSENSQx;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> XSENSQy;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> XSENSQz;

        /// INVENSENSE 1 Quaternion orientation with respect to the unit
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSE1Qw;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSE1Qx;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSE1Qy;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSE1Qz;

        /// INVENSENSE 2 Quaternion orientation with respect to the unit
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSE2Qw;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSE2Qx;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSE2Qy;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSE2Qz;

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        ACUacCalibration() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();
        static void UpdateExtendedFrom1v2();
        static void UpdateExtendedFrom1v3();
        static void Default1v3Extensions();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::ACUacEnvironmentHardwareTable* _pacuacEnvironmentHardwareTable;

    };

}
}
}
