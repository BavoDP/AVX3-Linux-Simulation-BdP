/// Class providing access to calibration data for the PCUmain-v2 device.
/// The data is read from the PCUmainV2EnvironmentHardwareTable
///
/// @file   PCUmainV2Calibration.cpp
/// @date   12/12/2018
///

// Includes
#include "AVX3Calibration/PCUmainV2Calibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> PCUmainV2Calibration::InternalADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> PCUmainV2Calibration::ThrottleMonitorPADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> PCUmainV2Calibration::ThrottleMonitorSADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> PCUmainV2Calibration::MicroPowerMonitorADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> PCUmainV2Calibration::GBMonitorControlADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> PCUmainV2Calibration::BiasVREF;
SmartType<Voltage::BaseT, Voltage::Error> PCUmainV2Calibration::BiasDiodeV;
ErrorNo PCUmainV2Calibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::PCUmainV2EnvironmentHardwareTable *PCUmainV2Calibration::_ppcumainEnvironmentHardwareTable = nullptr;

// Local functions
void PCUmainV2Calibration::Init()
{
    _ppcumainEnvironmentHardwareTable = PCUmainV2EnvironmentHardwareTable::Get();

    if ( _ppcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_ppcumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_ppcumainEnvironmentHardwareTable->Header, PCUmainV2EnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if ( _ppcumainEnvironmentHardwareTable->Header.Format.Minor < PCUmainV2EnvironmentHardwareTable::FormatMinor )
    {
        // Some fields are OK. Keep defaults for all others
        Status = ErrorTruncated;
    }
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
            if ( _ppcumainEnvironmentHardwareTable->Header.Format.Minor >= 1 )
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void PCUmainV2Calibration::UpdateFrom1v0()
{
    InternalADCVREF = _ppcumainEnvironmentHardwareTable->InternalADCVREF;
    ThrottleMonitorPADCVREF = _ppcumainEnvironmentHardwareTable->ThrottleMonitorPADCVREF;
    ThrottleMonitorSADCVREF = _ppcumainEnvironmentHardwareTable->ThrottleMonitorSADCVREF;
    MicroPowerMonitorADCVREF = _ppcumainEnvironmentHardwareTable->MicroPowerMonitorADCVREF;
    GBMonitorControlADCVREF = _ppcumainEnvironmentHardwareTable->GBMonitorControlADCVREF;
    BiasVREF = _ppcumainEnvironmentHardwareTable->BiasVREF;
    BiasDiodeV = _ppcumainEnvironmentHardwareTable->BiasDiodeV;
}

void PCUmainV2Calibration::UpdateExtendedFrom1v1()
{
    // Nothing.
}

void PCUmainV2Calibration::LockInterface()
{
    InternalADCVREF.Lock();
    ThrottleMonitorPADCVREF.Lock();
    ThrottleMonitorSADCVREF.Lock();
    MicroPowerMonitorADCVREF.Lock();
    GBMonitorControlADCVREF.Lock();
    BiasVREF.Lock();
    BiasDiodeV.Lock();
}
