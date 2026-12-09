/// Class providing access to calibration data for the CIU main device.
/// The data is read from the CIUmainEnvironmentHardwareTable
///
/// @file   CIUmainCalibration.cpp
/// @date   21/06/2016
///

// Includes
#include "AVX3Calibration/CIUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data

SmartType<AngleDegrees::BaseT, AngleDegrees::Error> CIUmainCalibration::Axis1RangeLow;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> CIUmainCalibration::Axis1RangeHigh;
SmartType<FieldValue::BaseT, FieldValue::Error> CIUmainCalibration::MLX1Low;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> CIUmainCalibration::Axis1Low;
SmartType<FieldValue::BaseT, FieldValue::Error> CIUmainCalibration::MLX1Mid;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> CIUmainCalibration::Axis1Mid;
SmartType<FieldValue::BaseT, FieldValue::Error> CIUmainCalibration::MLX1High;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> CIUmainCalibration::Axis1High;

SmartType<AngleDegrees::BaseT, AngleDegrees::Error> CIUmainCalibration::Axis2RangeLow;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> CIUmainCalibration::Axis2RangeHigh;
SmartType<FieldValue::BaseT, FieldValue::Error> CIUmainCalibration::MLX2Low;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> CIUmainCalibration::Axis2Low;
SmartType<FieldValue::BaseT, FieldValue::Error> CIUmainCalibration::MLX2Mid;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> CIUmainCalibration::Axis2Mid;
SmartType<FieldValue::BaseT, FieldValue::Error> CIUmainCalibration::MLX2High;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> CIUmainCalibration::Axis2High;

SmartType<Voltage::BaseT, Voltage::Error> CIUmainCalibration::InternalADCVREF;

SmartType<Voltage::BaseT, Voltage::Error> CIUmainCalibration::BTN3NotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> CIUmainCalibration::BTN3PressedThreshold;

SmartType<uint16_t, 65535> CIUmainCalibration::BTNBalancedIlluminationMax;
SmartType<uint16_t, 262> CIUmainCalibration::BTNBalancedIlluminationMin;
SmartType<uint16_t, 49151> CIUmainCalibration::CTRLBalancedIlluminationMax;
SmartType<uint16_t, 131> CIUmainCalibration::CTRLBalancedIlluminationMin;
SmartType<uint16_t, 49151> CIUmainCalibration::LOCKBalancedIlluminationMax;
SmartType<uint16_t, 131> CIUmainCalibration::LOCKBalancedIlluminationMin;

ErrorNo CIUmainCalibration::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::CIUmainEnvironmentHardwareTable *CIUmainCalibration::_pciumainEnvironmentHardwareTable = nullptr;

// Local functions
void CIUmainCalibration::Init()
{
    _pciumainEnvironmentHardwareTable = CIUmainEnvironmentHardwareTable::Get();

    if (_pciumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pciumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pciumainEnvironmentHardwareTable->Header, CIUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if (_pciumainEnvironmentHardwareTable->Header.Format.Minor < CIUmainEnvironmentHardwareTable::FormatMinor)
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
        if (_pciumainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();

            if (_pciumainEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void CIUmainCalibration::UpdateFrom1v0()
{
    Axis1RangeLow = _pciumainEnvironmentHardwareTable->Axis1RangeLow;
    Axis1RangeHigh = _pciumainEnvironmentHardwareTable->Axis1RangeHigh;
    MLX1Low = _pciumainEnvironmentHardwareTable->MLX1Low;
    Axis1Low = _pciumainEnvironmentHardwareTable->Axis1Low;
    MLX1Mid = _pciumainEnvironmentHardwareTable->MLX1Mid;
    Axis1Mid = _pciumainEnvironmentHardwareTable->Axis1Mid;
    MLX1High = _pciumainEnvironmentHardwareTable->MLX1High;
    Axis1High = _pciumainEnvironmentHardwareTable->Axis1High;

    Axis2RangeLow = _pciumainEnvironmentHardwareTable->Axis2RangeLow;
    Axis2RangeHigh = _pciumainEnvironmentHardwareTable->Axis2RangeHigh;
    MLX2Low = _pciumainEnvironmentHardwareTable->MLX2Low;
    Axis2Low = _pciumainEnvironmentHardwareTable->Axis2Low;
    MLX2Mid = _pciumainEnvironmentHardwareTable->MLX2Mid;
    Axis2Mid = _pciumainEnvironmentHardwareTable->Axis2Mid;
    MLX2High = _pciumainEnvironmentHardwareTable->MLX2High;
    Axis2High = _pciumainEnvironmentHardwareTable->Axis2High;

    InternalADCVREF = _pciumainEnvironmentHardwareTable->InternalADCVREF;

    BTN3NotPressedThreshold = _pciumainEnvironmentHardwareTable->BTN3NotPressedThreshold;
    BTN3PressedThreshold = _pciumainEnvironmentHardwareTable->BTN3PressedThreshold;
}

void CIUmainCalibration::UpdateExtendedFrom1v1()
{
    BTNBalancedIlluminationMax = _pciumainEnvironmentHardwareTable->BTNBalancedIlluminationMax;
    BTNBalancedIlluminationMin = _pciumainEnvironmentHardwareTable->BTNBalancedIlluminationMin;
    CTRLBalancedIlluminationMax = _pciumainEnvironmentHardwareTable->CTRLBalancedIlluminationMax;
    CTRLBalancedIlluminationMin = _pciumainEnvironmentHardwareTable->CTRLBalancedIlluminationMin;
    LOCKBalancedIlluminationMax = _pciumainEnvironmentHardwareTable->LOCKBalancedIlluminationMax;
    LOCKBalancedIlluminationMin = _pciumainEnvironmentHardwareTable->LOCKBalancedIlluminationMin;
}

void CIUmainCalibration::LockInterface()
{
    Axis1RangeLow.Lock();
    Axis1RangeHigh.Lock();

    MLX1Low.Lock();
    Axis1Low.Lock();
    MLX1Mid.Lock();
    Axis1Mid.Lock();
    MLX1High.Lock();
    Axis1High.Lock();

    Axis2RangeLow.Lock();
    Axis2RangeHigh.Lock();

    MLX2Low.Lock();
    Axis2Low.Lock();
    MLX2Mid.Lock();
    Axis2Mid.Lock();
    MLX2High.Lock();
    Axis2High.Lock();

    InternalADCVREF.Lock();

    BTN3NotPressedThreshold.Lock();
    BTN3PressedThreshold.Lock();

    BTNBalancedIlluminationMax.Lock();
    BTNBalancedIlluminationMin.Lock();
    CTRLBalancedIlluminationMax.Lock();
    CTRLBalancedIlluminationMin.Lock();
    LOCKBalancedIlluminationMax.Lock();
    LOCKBalancedIlluminationMin.Lock();
}