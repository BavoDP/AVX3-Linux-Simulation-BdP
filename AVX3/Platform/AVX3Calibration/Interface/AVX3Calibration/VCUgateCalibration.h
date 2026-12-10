/// Class providing access to calibration data for the VCUgate device.
/// The data is read from the VCUgateEnvironmentHardwareTable
///
/// @file   VCUgateCalibration.h
/// @date   03/10/2016
///

#ifndef __VCUGATECALIBRATION__
#define __VCUGATECALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/VCUgateEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class VCUgateCalibration
    {
    public:

        static void Init();

        // Status - is the calibration data OK?
        static ErrorNo Status;

        /// Accessors to the calibration data. If called before Init() has been called, will return
        /// error values

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;


    private:

        // Private constructor as this is a static class
        VCUgateCalibration() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::VCUgateEnvironmentHardwareTable* _pvcugateEnvironmentHardwareTable;

    }; // class VCUgateCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __VCUGATECALIBRATION__
