/// Class providing access to calibration data for the EIUeth device.
/// The data is read from the EIUethEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/EIUethEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class EIUethCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If accessed before Init() default values are returned.

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        // The default MAC address is set to 00:00:00:00:00:00 rather than
        // FF:FF:FF:FF:FF:FF as the first is an invalid address while the
        // second is a the broadcast address and this could have unintended
        // consequences.
        static HamJet::RTE::Patterns::SmartType<uint16_t, 0> MACAddressHigh;
        static HamJet::RTE::Patterns::SmartType<uint32_t, 0> MACAddressLow;


        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        EIUethCalibration() = delete;

        static void LockInterface();

        static void UpdateFrom1v0();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::EIUethEnvironmentHardwareTable* _peiuethEnvironmentHardwareTable;

    };

}
}
}
