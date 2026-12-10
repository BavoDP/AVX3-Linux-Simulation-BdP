/// Class providing access to calibration data for the XIUmain device.
/// The data is read from the XIUmainEnvironmentHardwareTable
///
/// @file   XIUmainCalibration.h
/// @date   18/10/2016
///

#ifndef __XIUMAINCALIBRATION__
#define __XIUMAINCALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/XIUmainEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class XIUmainCalibration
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
        XIUmainCalibration() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::XIUmainEnvironmentHardwareTable* _pxiumainEnvironmentHardwareTable;

    }; // class XIUmainCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __XIUMAINCALIBRATION__
