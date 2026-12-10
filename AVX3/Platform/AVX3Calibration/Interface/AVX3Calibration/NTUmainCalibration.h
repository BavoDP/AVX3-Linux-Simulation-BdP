/// Class providing access to calibration data for the NTU main device.
/// The data is read from the NTUmainEnvironmentHardwareTable
///
/// @file   NTUmainCalibration.h
/// @date   05/08/2016
///

#ifndef __NTUMAINCALIBRATION__
#define __NTUMAINCALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/NTUmainEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class NTUmainCalibration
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
        NTUmainCalibration() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::NTUmainEnvironmentHardwareTable* _pntumainEnvironmentHardwareTable;

    }; // class NTUmainCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __NTUMAINCALIBRATION__
