/// Class providing access to calibration data for the PCUbackup-v2 device.
/// The data is read from the PCUbackupV2EnvironmentHardwareTable
///
/// @file   PCUbackupV2Calibration.h
/// @date   11/12/2018
///

#ifndef __PCUBACKUPV2CALIBRATION__
#define __PCUBACKUPV2CALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUbackupV2EnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
class PCUbackupV2Calibration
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
    PCUbackupV2Calibration() = delete;

    static void UpdateFrom1v0();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::PCUbackupV2EnvironmentHardwareTable* _ppcubackupEnvironmentHardwareTable;

}; // class PCUbackupV2Calibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __PCUBACKUPV2CALIBRATION__
