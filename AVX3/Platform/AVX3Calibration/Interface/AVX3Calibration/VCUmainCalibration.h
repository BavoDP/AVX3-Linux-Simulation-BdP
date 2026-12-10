/// Class providing access to calibration data for the VCUmain device.
/// The data is read from the VCUmainEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/VCUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class VCUmainCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If accessed before Init() default values are returned.

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        /// INVENSENSE Quaternion orientation with respect to the unit
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSEQw;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSEQx;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSEQy;
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::UnityScalarBipolarLong::BaseT, HamJet::Types::HJTypes::UnityScalarBipolarLong::Error> INVENSENSEQz;

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        VCUmainCalibration() = delete;

        static void UpdateFrom1v0();

        static void UpdateExtendedFrom1v1();

        static void Default1v1Extensions();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::VCUmainEnvironmentHardwareTable* _pvcumainEnvironmentHardwareTable;

    };

}
}
}
