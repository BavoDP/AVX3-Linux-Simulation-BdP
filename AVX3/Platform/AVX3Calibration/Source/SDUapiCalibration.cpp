/// Class providing access to calibration data for the SDUapi device.
/// The data is read from the SDUapiEnvironmentHardwareTable
///
/// @file   SDUapiCalibration.cpp
/// @date   25/11/2016
///

// Includes
#include "AVX3Calibration/SDUapiCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> SDUapiCalibration::InternalADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> SDUapiCalibration::APIADCVREF;
ErrorNo SDUapiCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::SDUapiEnvironmentHardwareTable *SDUapiCalibration::_psduapiEnvironmentHardwareTable = nullptr;

// Local functions
void SDUapiCalibration::Init()
{
    _psduapiEnvironmentHardwareTable = SDUapiEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < SDUapiEnvironmentHardwareTable::FormatMinor)
    // Once SDUapiEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( SDUapiEnvironmentHardwareTable::FormatMinor == 0, "SDUapiEnvironmentHardwareTable validation requires updating" );

    if ( _psduapiEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_psduapiEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_psduapiEnvironmentHardwareTable->Header, SDUapiEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else
    {
        // Everything is OK!
        Status = ErrorOK;
    }

    // Update the calibration fields as necessary
    if ( Status == ErrorOK )
    {
        if ( _psduapiEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void SDUapiCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _psduapiEnvironmentHardwareTable->InternalADCVREF;
    APIADCVREF = _psduapiEnvironmentHardwareTable->APIADCVREF;
}

void SDUapiCalibration::LockInterface()
{
    InternalADCVREF.Lock();
    APIADCVREF.Lock();
}