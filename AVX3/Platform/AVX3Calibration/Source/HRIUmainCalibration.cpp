/// Class providing access to calibration data for the HRIU main device.
/// The data is read from the HRIUmainEnvironmentHardwareTable
///

// Includes
#include "AVX3Calibration/HRIUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data


SmartType<Voltage::BaseT, Voltage::Error> HRIUmainCalibration::InternalADCVREF;

ErrorNo HRIUmainCalibration::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::HRIUmainEnvironmentHardwareTable *HRIUmainCalibration::_phriumainEnvironmentHardwareTable = nullptr;

// Local functions
void HRIUmainCalibration::Init()
{
    _phriumainEnvironmentHardwareTable = HRIUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < HRIUmainEnvironmentHardwareTable::FormatMinor)
    // Once HRIUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(HRIUmainEnvironmentHardwareTable::FormatMinor == 0, "HRIUmainEnvironmentHardwareTable validation requires updating");

    if (_phriumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_phriumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_phriumainEnvironmentHardwareTable->Header, HRIUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else
    {
        // Everything is OK!
        Status = ErrorOK;
    }

    // Update the calibration fields as necessary
    if ((Status == ErrorOK) || (Status == ErrorTruncated))
    {
        if (_phriumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void HRIUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _phriumainEnvironmentHardwareTable->InternalADCVREF;
}

void HRIUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
}