/// Class providing access to calibration data for the LCUmain device.
/// The data is read from the LCUmainEnvironmentHardwareTable.
///

// Includes
#include "AVX3Calibration/LCUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> LCUmainCalibration::InternalADCVREF;

SmartType<Voltage::BaseT, Voltage::Error> LCUmainCalibration::BTNNotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> LCUmainCalibration::BTNPressedThreshold;

SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED1to3BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED1to3BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED4BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED4BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED5to7and19BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED5to7and19BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED8to10BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED8to10BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED11to13and20BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED11to13and20BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED14BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED14BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED15BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED15BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED16BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED16BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED17BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED17BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LED18BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LED18BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LCDK1BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LCDK1BalancedIlluminationMin;
SmartType<uint16_t, UINT16_MAX> LCUmainCalibration::LCDK2BalancedIlluminationMax;
SmartType<uint16_t,          0> LCUmainCalibration::LCDK2BalancedIlluminationMin;

ErrorNo LCUmainCalibration::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::LCUmainEnvironmentHardwareTable *LCUmainCalibration::_plcumainEnvironmentHardwareTable = nullptr;


// Local functions
void LCUmainCalibration::Init()
{
    _plcumainEnvironmentHardwareTable = LCUmainEnvironmentHardwareTable::Get();

    if ( _plcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_plcumainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_plcumainEnvironmentHardwareTable->Header, LCUmainEnvironmentHardwareTable::FormatMajor ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if ( _plcumainEnvironmentHardwareTable->Header.Format.Minor < LCUmainEnvironmentHardwareTable::FormatMinor )
    {
        // Some fields are OK. Keep defaults for all others.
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
        if ( _plcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();

            if (_plcumainEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface
    LockInterface();
}

void LCUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _plcumainEnvironmentHardwareTable->InternalADCVREF;

    BTNNotPressedThreshold = _plcumainEnvironmentHardwareTable->BTNNotPressedThreshold;
    BTNPressedThreshold = _plcumainEnvironmentHardwareTable->BTNPressedThreshold;

    LED1to3BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED1to3BalancedIlluminationMax;
    LED1to3BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED1to3BalancedIlluminationMin;
    LED4BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED4BalancedIlluminationMax;
    LED4BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED4BalancedIlluminationMin;
    LED5to7and19BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED5to7and19BalancedIlluminationMax;
    LED5to7and19BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED5to7and19BalancedIlluminationMin;
    LED8to10BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED8to10BalancedIlluminationMax;
    LED8to10BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED8to10BalancedIlluminationMin;
    LED11to13and20BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED11to13and20BalancedIlluminationMax;
    LED11to13and20BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED11to13and20BalancedIlluminationMin;
    LED14BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED14BalancedIlluminationMax;
    LED14BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED14BalancedIlluminationMin;
    LED15BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED15BalancedIlluminationMax;
    LED15BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED15BalancedIlluminationMin;
    LED16BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED16BalancedIlluminationMax;
    LED16BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED16BalancedIlluminationMin;
    LED17BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED17BalancedIlluminationMax;
    LED17BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED17BalancedIlluminationMin;
    LED18BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LED18BalancedIlluminationMax;
    LED18BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LED18BalancedIlluminationMin;
    LCDK1BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LCDK1BalancedIlluminationMax;
    LCDK1BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LCDK1BalancedIlluminationMin;
    LCDK2BalancedIlluminationMax = _plcumainEnvironmentHardwareTable->LCDK2BalancedIlluminationMax;
    LCDK2BalancedIlluminationMin = _plcumainEnvironmentHardwareTable->LCDK2BalancedIlluminationMin;
}

void LCUmainCalibration::UpdateExtendedFrom1v1()
{
    // No additional calibration fields in 1.1
}


void LCUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();

    BTNNotPressedThreshold.Lock();
    BTNPressedThreshold.Lock();

    LED1to3BalancedIlluminationMax.Lock();
    LED1to3BalancedIlluminationMin.Lock();
    LED4BalancedIlluminationMax.Lock();
    LED4BalancedIlluminationMin.Lock();
    LED5to7and19BalancedIlluminationMax.Lock();
    LED5to7and19BalancedIlluminationMin.Lock();
    LED8to10BalancedIlluminationMax.Lock();
    LED8to10BalancedIlluminationMin.Lock();
    LED11to13and20BalancedIlluminationMax.Lock();
    LED11to13and20BalancedIlluminationMin.Lock();
    LED14BalancedIlluminationMax.Lock();
    LED14BalancedIlluminationMin.Lock();
    LED15BalancedIlluminationMax.Lock();
    LED15BalancedIlluminationMin.Lock();
    LED16BalancedIlluminationMax.Lock();
    LED16BalancedIlluminationMin.Lock();
    LED17BalancedIlluminationMax.Lock();
    LED17BalancedIlluminationMin.Lock();
    LED18BalancedIlluminationMax.Lock();
    LED18BalancedIlluminationMin.Lock();
    LCDK1BalancedIlluminationMax.Lock();
    LCDK1BalancedIlluminationMin.Lock();
    LCDK2BalancedIlluminationMax.Lock();
    LCDK2BalancedIlluminationMin.Lock();
}
