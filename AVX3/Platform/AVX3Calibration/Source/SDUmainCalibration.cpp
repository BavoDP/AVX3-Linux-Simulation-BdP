/// Class providing access to calibration data for the SDUmain device.
/// The data is read from the SDUmainEnvironmentHardwareTable
///
/// @file   SDUmainCalibration.cpp
/// @date   25/11/2016
///

// Includes
#include "AVX3Calibration/SDUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data

SmartType<Voltage::BaseT, Voltage::Error> SDUmainCalibration::InternalADCVREF;

SmartType<Voltage::BaseT, Voltage::Error> SDUmainCalibration::BTNNotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> SDUmainCalibration::BTNPressedThreshold;

SmartType<uint16_t, 65535> SDUmainCalibration::BTN1BalancedIlluminationMax;
SmartType<uint16_t, 3276> SDUmainCalibration::BTN1BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN2BalancedIlluminationMax;
SmartType<uint16_t, 3276> SDUmainCalibration::BTN2BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN3BalancedIlluminationMax;
SmartType<uint16_t, 3276> SDUmainCalibration::BTN3BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN4BalancedIlluminationMax;
SmartType<uint16_t, 3276> SDUmainCalibration::BTN4BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN5BalancedIlluminationMax;
SmartType<uint16_t, 3276> SDUmainCalibration::BTN5BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN6BalancedIlluminationMax;
SmartType<uint16_t, 2949> SDUmainCalibration::BTN6BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN7BalancedIlluminationMax;
SmartType<uint16_t, 9830> SDUmainCalibration::BTN7BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN8BalancedIlluminationMax;
SmartType<uint16_t, 9830> SDUmainCalibration::BTN8BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN9BalancedIlluminationMax;
SmartType<uint16_t, 9830> SDUmainCalibration::BTN9BalancedIlluminationMin;
SmartType<uint16_t, 65535> SDUmainCalibration::BTN10BalancedIlluminationMax;
SmartType<uint16_t, 196> SDUmainCalibration::BTN10BalancedIlluminationMin;

ErrorNo SDUmainCalibration::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::SDUmainEnvironmentHardwareTable *SDUmainCalibration::_psdumainEnvironmentHardwareTable = nullptr;

// Local functions
void SDUmainCalibration::Init()
{
    _psdumainEnvironmentHardwareTable = SDUmainEnvironmentHardwareTable::Get();

    if (_psdumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_psdumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_psdumainEnvironmentHardwareTable->Header, SDUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if (_psdumainEnvironmentHardwareTable->Header.Format.Minor < SDUmainEnvironmentHardwareTable::FormatMinor)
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
    if ((Status == ErrorOK) || (Status == ErrorTruncated))
    {
        if (_psdumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();

            if (_psdumainEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void SDUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _psdumainEnvironmentHardwareTable->InternalADCVREF;

    BTNNotPressedThreshold = _psdumainEnvironmentHardwareTable->BTNNotPressedThreshold;
    BTNPressedThreshold = _psdumainEnvironmentHardwareTable->BTNPressedThreshold;
}
void SDUmainCalibration::UpdateExtendedFrom1v1()
{
    BTN1BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN1BalancedIlluminationMax;
    BTN1BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN1BalancedIlluminationMin;
    BTN2BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN2BalancedIlluminationMax;
    BTN2BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN2BalancedIlluminationMin;
    BTN3BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN3BalancedIlluminationMax;
    BTN3BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN3BalancedIlluminationMin;
    BTN4BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN4BalancedIlluminationMax;
    BTN4BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN4BalancedIlluminationMin;
    BTN5BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN5BalancedIlluminationMax;
    BTN5BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN5BalancedIlluminationMin;
    BTN6BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN6BalancedIlluminationMax;
    BTN6BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN6BalancedIlluminationMin;
    BTN7BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN7BalancedIlluminationMax;
    BTN7BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN7BalancedIlluminationMin;
    BTN8BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN8BalancedIlluminationMax;
    BTN8BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN8BalancedIlluminationMin;
    BTN9BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN9BalancedIlluminationMax;
    BTN9BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN9BalancedIlluminationMin;
    BTN10BalancedIlluminationMax = _psdumainEnvironmentHardwareTable->BTN10BalancedIlluminationMax;
    BTN10BalancedIlluminationMin = _psdumainEnvironmentHardwareTable->BTN10BalancedIlluminationMin;
}

void SDUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();

    BTNNotPressedThreshold.Lock();
    BTNPressedThreshold.Lock();

    BTN1BalancedIlluminationMax.Lock();
    BTN1BalancedIlluminationMin.Lock();
    BTN2BalancedIlluminationMax.Lock();
    BTN2BalancedIlluminationMin.Lock();
    BTN3BalancedIlluminationMax.Lock();
    BTN3BalancedIlluminationMin.Lock();
    BTN4BalancedIlluminationMax.Lock();
    BTN4BalancedIlluminationMin.Lock();
    BTN5BalancedIlluminationMax.Lock();
    BTN5BalancedIlluminationMin.Lock();
    BTN6BalancedIlluminationMax.Lock();
    BTN6BalancedIlluminationMin.Lock();
    BTN7BalancedIlluminationMax.Lock();
    BTN7BalancedIlluminationMin.Lock();
    BTN8BalancedIlluminationMax.Lock();
    BTN8BalancedIlluminationMin.Lock();
    BTN9BalancedIlluminationMax.Lock();
    BTN9BalancedIlluminationMin.Lock();
    BTN10BalancedIlluminationMax.Lock();
    BTN10BalancedIlluminationMin.Lock();
}