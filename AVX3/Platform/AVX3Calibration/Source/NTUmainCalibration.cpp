/// Class providing access to calibration data for the NTUmain device.
/// The data is read from the NTUmainEnvironmentHardwareTable
///
/// @file   NTUmainCalibration.cpp
/// @date   05/08/2016
///

// Includes
#include "AVX3Calibration/NTUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> NTUmainCalibration::InternalADCVREF;
ErrorNo NTUmainCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::NTUmainEnvironmentHardwareTable *NTUmainCalibration::_pntumainEnvironmentHardwareTable = nullptr;

// Local functions
void NTUmainCalibration::Init()
{
    _pntumainEnvironmentHardwareTable = NTUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < NTUmainEnvironmentHardwareTable::FormatMinor)
    // Once NTUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( NTUmainEnvironmentHardwareTable::FormatMinor == 0, "NTUmainEnvironmentHardwareTable validation requires updating" );

    if ( _pntumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pntumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pntumainEnvironmentHardwareTable->Header, NTUmainEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pntumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void NTUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pntumainEnvironmentHardwareTable->InternalADCVREF;
}

void NTUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
}
