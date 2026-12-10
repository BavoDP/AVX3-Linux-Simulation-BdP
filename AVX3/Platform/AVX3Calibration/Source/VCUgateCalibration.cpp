/// Class providing access to calibration data for the VCUgate device.
/// The data is read from the VCUgateEnvironmentHardwareTable
///
/// @file   VCUgateCalibration.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Calibration/VCUgateCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> VCUgateCalibration::InternalADCVREF;
ErrorNo VCUgateCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::VCUgateEnvironmentHardwareTable *VCUgateCalibration::_pvcugateEnvironmentHardwareTable = nullptr;

// Local functions
void VCUgateCalibration::Init()
{
    _pvcugateEnvironmentHardwareTable = VCUgateEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < VCUgateEnvironmentHardwareTable::FormatMinor)
    // Once VCUgateEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( VCUgateEnvironmentHardwareTable::FormatMinor == 0, "VCUgateEnvironmentHardwareTable validation requires updating" );

    if ( _pvcugateEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pvcugateEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pvcugateEnvironmentHardwareTable->Header, VCUgateEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _pvcugateEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void VCUgateCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pvcugateEnvironmentHardwareTable->InternalADCVREF;
}

void VCUgateCalibration::LockInterface()
{
    InternalADCVREF.Lock();
}