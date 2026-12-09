/// Class providing access to calibration data for the ACUmain device.
/// The data is read from the ACUmainEnvironmentHardwareTable
///
#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/ACUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class ACUmainCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If called before Init() has been called, will return
        /// error values

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        ACUmainCalibration() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::ACUmainEnvironmentHardwareTable* _pacumainEnvironmentHardwareTable;

    };

}
}
}
