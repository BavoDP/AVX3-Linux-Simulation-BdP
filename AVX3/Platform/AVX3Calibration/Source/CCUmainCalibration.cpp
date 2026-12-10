/// Class providing access to calibration data for the CCU main device.
/// The data is read from the CCUmainEnvironmentHardwareTable
///

// Includes
#include "AVX3Calibration/CCUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> CCUmainCalibration::InternalADCVREF;
SmartType<Voltage::BaseT, Voltage::Error> CCUmainCalibration::BiasVREF;
SmartType<Voltage::BaseT, Voltage::Error> CCUmainCalibration::ThrottleActuatorVREF;

SmartType<Voltage::BaseT, Convert::ConstantTo<Voltage>( 2.4 )> CCUmainCalibration::TTLSwitchOnThreshold;
SmartType<Voltage::BaseT, Convert::ConstantTo<Voltage>( 2.4 )> CCUmainCalibration::TTLSwitchOffThreshold;

SmartType<Gain::BaseT, Convert::ConstantTo<Gain>( 6.4903 )> CCUmainCalibration::SNSVoltageToResistanceCoefficientM;
SmartType<ResistanceVeryLow::BaseT, Convert::ConstantTo<ResistanceVeryLow>( 3.7592 )> CCUmainCalibration::SNSVoltageToResistanceCoefficientC;
SmartType<HamJet::Types::HJTypes::Discrete, HamJet::Types::HJTypes::Discrete::Error> CCUmainCalibration::SNSVoltageToResistanceCoefficientCIsPositive;

SmartType<Voltage::BaseT, Convert::ConstantTo<Voltage>( 0.100 )> CCUmainCalibration::SimpleSwitchOffThreshold;

SmartType<Voltage::BaseT, Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 0.12 )> CCUmainCalibration::SNSUnpluggedThresholdLow;
SmartType<Voltage::BaseT, HamJet::Types::HJTypes::Voltage::NotFitted> CCUmainCalibration::SNSUnpluggedThresholdHigh;

SmartType<Voltage::BaseT, HamJet::Types::HJTypes::Voltage::NotFitted> CCUmainCalibration::PT100UnpluggedThresholdLow;
SmartType<Voltage::BaseT, Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.29 )> CCUmainCalibration::PT100UnpluggedThresholdHigh;

ErrorNo CCUmainCalibration::Status = ErrorNo::ErrorNotInitialised;

const CCUmainEnvironmentHardwareTable* CCUmainCalibration::_phardwareTable = nullptr;


// Local functions
void CCUmainCalibration::Init()
{
    _phardwareTable = CCUmainEnvironmentHardwareTable::Get();

    if ( _phardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_phardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_phardwareTable->Header, CCUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if ( _phardwareTable->Header.Format.Minor < CCUmainEnvironmentHardwareTable::FormatMinor )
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
        if ( _phardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();

            if ( _phardwareTable->Header.Format.Minor >= 1 )
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void CCUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _phardwareTable->InternalADCVREF;

    TTLSwitchOnThreshold = _phardwareTable->TTLSwitchOnThreshold;
    TTLSwitchOffThreshold = _phardwareTable->TTLSwitchOffThreshold;

    SNSVoltageToResistanceCoefficientM = _phardwareTable->SNSVoltageToResistanceCoefficientM;
    SNSVoltageToResistanceCoefficientC = _phardwareTable->SNSVoltageToResistanceCoefficientC;
    SNSVoltageToResistanceCoefficientCIsPositive = _phardwareTable->SNSVoltageToResistanceCoefficientCIsPositive;

    SimpleSwitchOffThreshold = _phardwareTable->SimpleSwitchOffThreshold;

    SNSUnpluggedThresholdHigh = _phardwareTable->SNSUnpluggedThresholdHigh;
    SNSUnpluggedThresholdLow = _phardwareTable->SNSUnpluggedThresholdLow;

    PT100UnpluggedThresholdHigh = _phardwareTable->PT100UnpluggedThresholdHigh;
    PT100UnpluggedThresholdLow = _phardwareTable->PT100UnpluggedThresholdLow;

    BiasVREF = _phardwareTable->BiasVREF;
}

void CCUmainCalibration::UpdateExtendedFrom1v1()
{
    ThrottleActuatorVREF = _phardwareTable->ThrottleActuatorVREF;
}


void CCUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();

    TTLSwitchOnThreshold.Lock();
    TTLSwitchOffThreshold.Lock();

    SNSVoltageToResistanceCoefficientM.Lock();
    SNSVoltageToResistanceCoefficientC.Lock();
    SNSVoltageToResistanceCoefficientCIsPositive.Lock();

    SimpleSwitchOffThreshold.Lock();

    SNSUnpluggedThresholdHigh.Lock();
    SNSUnpluggedThresholdLow.Lock();

    PT100UnpluggedThresholdHigh.Lock();
    PT100UnpluggedThresholdLow.Lock();
}