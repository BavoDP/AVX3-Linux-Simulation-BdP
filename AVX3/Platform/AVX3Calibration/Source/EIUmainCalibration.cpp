/// Class providing access to calibration data for the EIUmain device.
/// The data is read from the EIUmainEnvironmentHardwareTable
///

// Includes
#include "AVX3Calibration/EIUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> EIUmainCalibration::InternalADCVREF;

ErrorNo EIUmainCalibration::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::EIUmainEnvironmentHardwareTable *EIUmainCalibration::_peiumainEnvironmentHardwareTable = nullptr;

// Local functions
void EIUmainCalibration::Init()
{
    _peiumainEnvironmentHardwareTable = EIUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < EIUmainEnvironmentHardwareTable::FormatMinor)
    // Once EIUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(EIUmainEnvironmentHardwareTable::FormatMinor == 0, "EIUmainEnvironmentHardwareTable validation requires updating");

    if (_peiumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_peiumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_peiumainEnvironmentHardwareTable->Header, EIUmainEnvironmentHardwareTable::FormatMajor))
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
        if (_peiumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void EIUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _peiumainEnvironmentHardwareTable->InternalADCVREF;
}

void EIUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
}
