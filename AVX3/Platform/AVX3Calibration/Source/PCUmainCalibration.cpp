/// Class providing access to calibration data for the PCUmain device.
/// The data is read from the PCUmainEnvironmentHardwareTable
///
/// @file   PCUmainCalibration.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Calibration/PCUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
SmartType<Voltage::BaseT, Voltage::Error> PCUmainCalibration::InternalADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> PCUmainCalibration::ThrottleMonitorPADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> PCUmainCalibration::ThrottleMonitorSADCVREF;
SmartType<Voltage::BaseT, 3400> PCUmainCalibration::BiasVREF;
SmartType<Voltage::BaseT, 300> PCUmainCalibration::BiasDiodeV;
ErrorNo PCUmainCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::PCUmainEnvironmentHardwareTable *PCUmainCalibration::_ppcumainEnvironmentHardwareTable = nullptr;

// Local functions
void PCUmainCalibration::Init()
{
    _ppcumainEnvironmentHardwareTable = PCUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < PCUmainEnvironmentHardwareTable::FormatMinor)
    // Once PCUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( PCUmainEnvironmentHardwareTable::FormatMinor == 0, "PCUmainEnvironmentHardwareTable validation requires updating");

    if ( _ppcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ppcumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ppcumainEnvironmentHardwareTable->Header, PCUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    // NOTE:- Uncomment once PCUmainEnvironmentHardwareTable::FormatMinor is no longer 0 (and remove the static_assert above as well)
    //else if ( _ppcumainEnvironmentHardwareTable->Header.Format.Minor < PCUmainEnvironmentHardwareTable::FormatMinor )
    //{
    //    // Some fields are OK. Keep defaults for all others
    //    Status = ErrorTruncated;
    //}
    else
    {
        // Everything is OK!
        Status = ErrorOK;
    }

    // Update the calibration fields as necessary
    if ( ( Status == ErrorOK ) || ( Status == ErrorTruncated ) )
    {
        if ( _ppcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }
    // Lock down the entire interface
    LockInterface();
}

void PCUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _ppcumainEnvironmentHardwareTable->InternalADCVREF;
    ThrottleMonitorPADCVREF = _ppcumainEnvironmentHardwareTable->ThrottleMonitorPADCVREF;
    ThrottleMonitorSADCVREF = _ppcumainEnvironmentHardwareTable->ThrottleMonitorSADCVREF;
}

void PCUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
    ThrottleMonitorPADCVREF.Lock();
    ThrottleMonitorSADCVREF.Lock();
    // These stay at their defaults until we extend the EnvironmentHardwareTable to include them...
    BiasVREF.Lock();
    BiasDiodeV.Lock();
}
