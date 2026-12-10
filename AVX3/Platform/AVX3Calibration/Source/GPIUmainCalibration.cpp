/// Class providing access to calibration data for the GPIUmain device.
/// The data is read from the GPIUmainEnvironmentHardwareTable,
///

// Includes
#include "AVX3Calibration/GPIUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<Voltage::BaseT, Voltage::Error> GPIUmainCalibration::InternalADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> GPIUmainCalibration::AIOMonitorADCVREF;

ErrorNo GPIUmainCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::GPIUmainEnvironmentHardwareTable *GPIUmainCalibration::_ptableData = nullptr;


// Local functions
void GPIUmainCalibration::Init()
{
    _ptableData = GPIUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < GPIUmainEnvironmentHardwareTable::FormatMinor)
    // Once GPIUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( GPIUmainEnvironmentHardwareTable::FormatMinor == 0, "GPIUmainEnvironmentHardwareTable validation requires updating" );

    if ( ( _ptableData == nullptr ) || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ptableData->Header ) )
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ptableData->Header, GPIUmainEnvironmentHardwareTable::FormatMajor ) )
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
    if ( ( Status == ErrorOK ) || ( Status == ErrorTruncated ) )
    {
        if ( _ptableData->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void GPIUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _ptableData->InternalADCVREF;
    AIOMonitorADCVREF = _ptableData->AIOMonitorADCVREF;
}

void GPIUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
    AIOMonitorADCVREF.Lock();
}
