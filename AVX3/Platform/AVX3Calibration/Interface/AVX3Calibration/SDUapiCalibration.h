/// Class providing access to calibration data for the SDUapi device.
/// The data is read from the SDUapiEnvironmentHardwareTable
///
/// @file   SDUapiCalibration.h
/// @date   18/10/2016
///

#ifndef __SDUAPICALIBRATION__
#define __SDUAPICALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/SDUapiEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class SDUapiCalibration
    {
    public:

        static void Init();

        // Status - is the calibration data OK?
        static ErrorNo Status;

        /// Accessors to the calibration data. If called before Init() has been called, will return
        /// error values

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;


        /// Reference voltage for API Monitoring ADC
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> APIADCVREF;


    private:

        // Private constructor as this is a static class
        SDUapiCalibration() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::SDUapiEnvironmentHardwareTable* _psduapiEnvironmentHardwareTable;

    }; // class SDUapiCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __SDUAPICALIBRATION__
