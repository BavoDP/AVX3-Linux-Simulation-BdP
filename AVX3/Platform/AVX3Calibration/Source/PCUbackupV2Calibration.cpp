/// Class providing access to calibration data for the PCUbackup-v2 device.
/// The data is read from the PCUbackupV2EnvironmentHardwareTable
///
/// @file   PCUbackupV2Calibration.cpp
/// @date   11/12/2018
///

// Includes
#include "AVX3Calibration/PCUbackupV2Calibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<Voltage::BaseT, Voltage::Error> PCUbackupV2Calibration::InternalADCVREF;
ErrorNo PCUbackupV2Calibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::PCUbackupV2EnvironmentHardwareTable *PCUbackupV2Calibration::_ppcubackupEnvironmentHardwareTable = nullptr;

// Local functions
void PCUbackupV2Calibration::Init()
{
    _ppcubackupEnvironmentHardwareTable = PCUbackupV2EnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < PCUbackupV2EnvironmentHardwareTable::FormatMinor)
    // Once PCUbackupV2EnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( PCUbackupV2EnvironmentHardwareTable::FormatMinor == 0, "PCUbackupEnvironmentHardwareTable validation requires updating" );

    if ( _ppcubackupEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ppcubackupEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ppcubackupEnvironmentHardwareTable->Header, PCUbackupV2EnvironmentHardwareTable::FormatMajor ) )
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

void PCUbackupV2Calibration::UpdateFrom1v0()
{
    InternalADCVREF = _ppcubackupEnvironmentHardwareTable->InternalADCVREF;
}

void PCUbackupV2Calibration::LockInterface()
{
    InternalADCVREF.Lock();
}
