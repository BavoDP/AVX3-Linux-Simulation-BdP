/// Class providing access to calibration data for the JCUmain device.
/// The data is read from the JCUmainEnvironmentHardwareTable
///
/// @file   JCUmainCalibration.cpp
/// @date   01/12/2016
///

// Includes
#include "AVX3Calibration/JCUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Local data

SmartType<Voltage::BaseT, Voltage::Error> JCUmainCalibration::InternalADCVREF;

// IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
SmartType<Voltage::BaseT, Convert::ConstantTo<Voltage>(2.4)> JCUmainCalibration::TTLSwitchOnThreshold;
SmartType<Voltage::BaseT, Convert::ConstantTo<Voltage>(2.4)> JCUmainCalibration::TTLSwitchOffThreshold;

SmartType<Gain::BaseT, Convert::ConstantTo<Gain>(1.544)> JCUmainCalibration::FLEXRESVoltageToResistanceCoefficientM;
SmartType<ResistanceVeryLow::BaseT, Convert::ConstantTo<ResistanceVeryLow>(90.42)> JCUmainCalibration::FLEXRESVoltageToResistanceCoefficientC;

SmartType<Voltage::BaseT, Convert::ConstantTo<Voltage>(0.100)> JCUmainCalibration::SimpleSwitchOffThreshold;

SmartType<Voltage::BaseT, Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>(0.12)> JCUmainCalibration::FLEX4TO20MAUnpluggedThresholdLow;
SmartType<Voltage::BaseT, HamJet::Types::HJTypes::Voltage::NotFitted> JCUmainCalibration::FLEX4TO20MAUnpluggedThresholdHigh;

SmartType<Voltage::BaseT, HamJet::Types::HJTypes::Voltage::NotFitted> JCUmainCalibration::FLEXRESUnpluggedThresholdLow;
SmartType<Voltage::BaseT, Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>(3.29)> JCUmainCalibration::FLEXRESUnpluggedThresholdHigh;

ErrorNo JCUmainCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::JCUmainEnvironmentHardwareTable *JCUmainCalibration::_pjcumainEnvironmentHardwareTable = nullptr;


// Local functions
void JCUmainCalibration::Init()
{
    _pjcumainEnvironmentHardwareTable = JCUmainEnvironmentHardwareTable::Get();

    if ( _pjcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pjcumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pjcumainEnvironmentHardwareTable->Header, JCUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if ( _pjcumainEnvironmentHardwareTable->Header.Format.Minor < JCUmainEnvironmentHardwareTable::FormatMinor )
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
    if ( (Status == ErrorOK) || (Status == ErrorTruncated) )
    {
        if ( _pjcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();

            if ( _pjcumainEnvironmentHardwareTable->Header.Format.Minor >= 2 )
            {
                UpdateExtendedFrom1v2();
            }
            if ( _pjcumainEnvironmentHardwareTable->Header.Format.Minor >= 3 )
            {
                UpdateExtendedFrom1v3();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}


void JCUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pjcumainEnvironmentHardwareTable->InternalADCVREF;
}

void JCUmainCalibration::UpdateExtendedFrom1v2()
{
    TTLSwitchOnThreshold = _pjcumainEnvironmentHardwareTable->TTLSwitchOnThreshold;
    TTLSwitchOffThreshold = _pjcumainEnvironmentHardwareTable->TTLSwitchOffThreshold;
}

void JCUmainCalibration::UpdateExtendedFrom1v3()
{
    FLEXRESVoltageToResistanceCoefficientC = _pjcumainEnvironmentHardwareTable->FLEXRESVoltageToResistanceCoefficientC;
    FLEXRESVoltageToResistanceCoefficientM = _pjcumainEnvironmentHardwareTable->FLEXRESVoltageToResistanceCoefficientM;

    SimpleSwitchOffThreshold = _pjcumainEnvironmentHardwareTable->SimpleSwitchOffThreshold;

    FLEX4TO20MAUnpluggedThresholdHigh = _pjcumainEnvironmentHardwareTable->FLEX4TO20MAUnpluggedThresholdHigh;
    FLEX4TO20MAUnpluggedThresholdLow = _pjcumainEnvironmentHardwareTable->FLEX4TO20MAUnpluggedThresholdLow;

    FLEXRESUnpluggedThresholdHigh = _pjcumainEnvironmentHardwareTable->FLEXRESUnpluggedThresholdHigh;
    FLEXRESUnpluggedThresholdLow = _pjcumainEnvironmentHardwareTable->FLEXRESUnpluggedThresholdLow;
}


void JCUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();
    TTLSwitchOnThreshold.Lock();
    TTLSwitchOffThreshold.Lock();
    FLEXRESVoltageToResistanceCoefficientC.Lock();
    FLEXRESVoltageToResistanceCoefficientM.Lock();
    SimpleSwitchOffThreshold.Lock();
    FLEX4TO20MAUnpluggedThresholdHigh.Lock();
    FLEX4TO20MAUnpluggedThresholdLow.Lock();
    FLEXRESUnpluggedThresholdHigh.Lock();
    FLEXRESUnpluggedThresholdLow.Lock();
}
