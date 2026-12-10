/// Class providing access to calibration data for the ACUmain device.
/// The data is read from the ACUmainEnvironmentHardwareTable
///
/// @file   ACUmainCalibration.cpp
/// @date   08/01/2018
///

// Includes
#include "AVX3Calibration/ACUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> ACUmainCalibration::InternalADCVREF;

ErrorNo ACUmainCalibration::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::ACUmainEnvironmentHardwareTable *ACUmainCalibration::_pacumainEnvironmentHardwareTable = nullptr;

// Local functions
void ACUmainCalibration::Init()
{
    _pacumainEnvironmentHardwareTable = ACUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < ACUmainEnvironmentHardwareTable::FormatMinor)
    // Once ACUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(ACUmainEnvironmentHardwareTable::FormatMinor == 0, "ACUmainEnvironmentHardwareTable validation requires updating");

    if (_pacumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pacumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pacumainEnvironmentHardwareTable->Header, ACUmainEnvironmentHardwareTable::FormatMajor))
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
        if (_pacumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void ACUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pacumainEnvironmentHardwareTable->InternalADCVREF;
}

void ACUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
}