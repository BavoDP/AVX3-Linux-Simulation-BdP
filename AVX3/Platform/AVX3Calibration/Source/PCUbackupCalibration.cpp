/// Class providing access to calibration data for the PCUbackup device.
/// The data is read from the PCUbackupEnvironmentHardwareTable
///
/// @file   PCUbackupCalibration.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Calibration/PCUbackupCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<Voltage::BaseT, Voltage::Error> PCUbackupCalibration::InternalADCVREF;
ErrorNo PCUbackupCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::PCUbackupEnvironmentHardwareTable *PCUbackupCalibration::_ppcubackupEnvironmentHardwareTable = nullptr;

// Local functions
void PCUbackupCalibration::Init()
{
    _ppcubackupEnvironmentHardwareTable = PCUbackupEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < PCUbackupEnvironmentHardwareTable::FormatMinor)
    // Once PCUbackupEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( PCUbackupEnvironmentHardwareTable::FormatMinor == 0, "PCUbackupEnvironmentHardwareTable validation requires updating" );

    if ( _ppcubackupEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ppcubackupEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ppcubackupEnvironmentHardwareTable->Header, PCUbackupEnvironmentHardwareTable::FormatMajor ) )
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
        if ( _ppcubackupEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void PCUbackupCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _ppcubackupEnvironmentHardwareTable->InternalADCVREF;
}

void PCUbackupCalibration::LockInterface()
{
    InternalADCVREF.Lock();
}
