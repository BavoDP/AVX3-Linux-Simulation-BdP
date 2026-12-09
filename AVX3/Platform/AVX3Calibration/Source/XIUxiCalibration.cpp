/// Class providing access to calibration data for the XIUxi device.
/// The data is read from the XIUxiEnvironmentHardwareTable
///
/// @file   XIUxiCalibration.cpp
/// @date   18/10/2016
///

// Includes
#include "AVX3Calibration/XIUxiCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> XIUxiCalibration::InternalADCVREF;
ErrorNo XIUxiCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::XIUxiEnvironmentHardwareTable *XIUxiCalibration::_pxiuxiEnvironmentHardwareTable = nullptr;

// Local functions
void XIUxiCalibration::Init()
{
    _pxiuxiEnvironmentHardwareTable = XIUxiEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < XIUxiEnvironmentHardwareTable::FormatMinor)
    // Once XIUxiEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( XIUxiEnvironmentHardwareTable::FormatMinor == 0, "XIUxiEnvironmentHardwareTable validation requires updating" );

    if ( _pxiuxiEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pxiuxiEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pxiuxiEnvironmentHardwareTable->Header, XIUxiEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pxiuxiEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void XIUxiCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pxiuxiEnvironmentHardwareTable->InternalADCVREF;
}

void XIUxiCalibration::LockInterface()
{
    InternalADCVREF.Lock();
}
