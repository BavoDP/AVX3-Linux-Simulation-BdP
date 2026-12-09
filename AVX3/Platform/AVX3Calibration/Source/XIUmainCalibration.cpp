/// Class providing access to calibration data for the XIUmain device.
/// The data is read from the XIUmainEnvironmentHardwareTable
///
/// @file   XIUmainCalibration.cpp
/// @date   18/10/2016
///

// Includes
#include "AVX3Calibration/XIUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> XIUmainCalibration::InternalADCVREF;
ErrorNo XIUmainCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::XIUmainEnvironmentHardwareTable *XIUmainCalibration::_pxiumainEnvironmentHardwareTable = nullptr;

// Local functions
void XIUmainCalibration::Init()
{
    _pxiumainEnvironmentHardwareTable = XIUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < XIUmainEnvironmentHardwareTable::FormatMinor)
    // Once XIUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( XIUmainEnvironmentHardwareTable::FormatMinor == 0, "XIUmainEnvironmentHardwareTable validation requires updating" );

    if ( _pxiumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pxiumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pxiumainEnvironmentHardwareTable->Header, XIUmainEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pxiumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void XIUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pxiumainEnvironmentHardwareTable->InternalADCVREF;
}

void XIUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
}
