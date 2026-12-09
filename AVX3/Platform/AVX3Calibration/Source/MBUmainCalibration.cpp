/// Class providing access to calibration data for the MBU main device.
/// The data is read from the MBUmainEnvironmentHardwareTable
///
/// @file   MBUmainCalibration.cpp
/// @date   11/05/2017
///

// Includes
#include "AVX3Calibration/MBUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> MBUmainCalibration::AxisRRangeLow;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> MBUmainCalibration::AxisRRangeHigh;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldRLow;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisRLow;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldRMid;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisRMid;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldRHigh;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisRHigh;

SmartType<AngleDegrees::BaseT, AngleDegrees::Error> MBUmainCalibration::AxisXRangeLow;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> MBUmainCalibration::AxisXRangeHigh;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldXLow;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisXLow;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldXMid;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisXMid;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldXHigh;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisXHigh;

SmartType<AngleDegrees::BaseT, AngleDegrees::Error> MBUmainCalibration::AxisYRangeLow;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> MBUmainCalibration::AxisYRangeHigh;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldYLow;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisYLow;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldYMid;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisYMid;
SmartType<FieldValue::BaseT, FieldValue::Error> MBUmainCalibration::FieldYHigh;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> MBUmainCalibration::AxisYHigh;

SmartType<Voltage::BaseT, Voltage::Error> MBUmainCalibration::InternalADCVREF;

SmartType<Voltage::BaseT, Voltage::Error> MBUmainCalibration::BTNVANotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> MBUmainCalibration::BTNVAPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> MBUmainCalibration::BTNSKNotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> MBUmainCalibration::BTNSKPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> MBUmainCalibration::BTNTCNotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> MBUmainCalibration::BTNTCPressedThreshold;

SmartType<uint16_t, 65535> MBUmainCalibration::BTNVABalancedIlluminationMax;
SmartType<uint16_t, 65535> MBUmainCalibration::BTNVABalancedIlluminationMin;
SmartType<uint16_t, 65535> MBUmainCalibration::BTNSKBalancedIlluminationMax;
SmartType<uint16_t, 65535> MBUmainCalibration::BTNSKBalancedIlluminationMin;
SmartType<uint16_t, 65535> MBUmainCalibration::BTNTCBalancedIlluminationMax;
SmartType<uint16_t, 65535> MBUmainCalibration::BTNTCBalancedIlluminationMin;
SmartType<uint16_t, 65535> MBUmainCalibration::HDLWarningBalancedIlluminationMax;
SmartType<uint16_t, 65535> MBUmainCalibration::HDLWarningBalancedIlluminationMin;
SmartType<uint16_t, 65535> MBUmainCalibration::HDLIndicationBalancedIlluminationMax;
SmartType<uint16_t, 65535> MBUmainCalibration::HDLIndicationBalancedIlluminationMin;
SmartType<uint16_t, 65535> MBUmainCalibration::HDLIndicationDIMBalancedIlluminationMax;
SmartType<uint16_t, 65535> MBUmainCalibration::HDLIndicationDIMBalancedIlluminationMin;

SmartType<uint16_t, 65535> MBUmainCalibration::CTRLBalancedIlluminationMax;
SmartType<uint16_t, 65535> MBUmainCalibration::CTRLBalancedIlluminationMin;
SmartType<uint16_t, 65535> MBUmainCalibration::LOCKBalancedIlluminationMax;
SmartType<uint16_t, 65535> MBUmainCalibration::LOCKBalancedIlluminationMin;

ErrorNo MBUmainCalibration::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::MBUmainEnvironmentHardwareTable *MBUmainCalibration::_pMBUmainEnvironmentHardwareTable = nullptr;

// Local functions
void MBUmainCalibration::Init()
{
    _pMBUmainEnvironmentHardwareTable = MBUmainEnvironmentHardwareTable::Get();

    if (_pMBUmainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pMBUmainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pMBUmainEnvironmentHardwareTable->Header, MBUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if (_pMBUmainEnvironmentHardwareTable->Header.Format.Minor < MBUmainEnvironmentHardwareTable::FormatMinor)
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
        if (_pMBUmainEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void MBUmainCalibration::UpdateFrom1v0()
{
    AxisRRangeLow = _pMBUmainEnvironmentHardwareTable->AxisRRangeLow;
    AxisRRangeHigh = _pMBUmainEnvironmentHardwareTable->AxisRRangeHigh;
    FieldRLow = _pMBUmainEnvironmentHardwareTable->FieldRLow;
    AxisRLow = _pMBUmainEnvironmentHardwareTable->AxisRLow;
    FieldRMid = _pMBUmainEnvironmentHardwareTable->FieldRMid;
    AxisRMid = _pMBUmainEnvironmentHardwareTable->AxisRMid;
    FieldRHigh = _pMBUmainEnvironmentHardwareTable->FieldRHigh;
    AxisRHigh = _pMBUmainEnvironmentHardwareTable->AxisRHigh;

    AxisXRangeLow = _pMBUmainEnvironmentHardwareTable->AxisXRangeLow;
    AxisXRangeHigh = _pMBUmainEnvironmentHardwareTable->AxisXRangeHigh;
    FieldXLow = _pMBUmainEnvironmentHardwareTable->FieldXLow;
    AxisXLow = _pMBUmainEnvironmentHardwareTable->AxisXLow;
    FieldXMid = _pMBUmainEnvironmentHardwareTable->FieldXMid;
    AxisXMid = _pMBUmainEnvironmentHardwareTable->AxisXMid;
    FieldXHigh = _pMBUmainEnvironmentHardwareTable->FieldXHigh;
    AxisXHigh = _pMBUmainEnvironmentHardwareTable->AxisXHigh;

    AxisYRangeLow = _pMBUmainEnvironmentHardwareTable->AxisYRangeLow;
    AxisYRangeHigh = _pMBUmainEnvironmentHardwareTable->AxisYRangeHigh;
    FieldYLow = _pMBUmainEnvironmentHardwareTable->FieldYLow;
    AxisYLow = _pMBUmainEnvironmentHardwareTable->AxisYLow;
    FieldYMid = _pMBUmainEnvironmentHardwareTable->FieldYMid;
    AxisYMid = _pMBUmainEnvironmentHardwareTable->AxisYMid;
    FieldYHigh = _pMBUmainEnvironmentHardwareTable->FieldYHigh;
    AxisYHigh = _pMBUmainEnvironmentHardwareTable->AxisYHigh;

    InternalADCVREF = _pMBUmainEnvironmentHardwareTable->InternalADCVREF;

    BTNVANotPressedThreshold = _pMBUmainEnvironmentHardwareTable->BTNVANotPressedThreshold;
    BTNVAPressedThreshold = _pMBUmainEnvironmentHardwareTable->BTNVAPressedThreshold;
    BTNSKNotPressedThreshold = _pMBUmainEnvironmentHardwareTable->BTNSKNotPressedThreshold;
    BTNSKPressedThreshold = _pMBUmainEnvironmentHardwareTable->BTNSKPressedThreshold;
    BTNTCNotPressedThreshold = _pMBUmainEnvironmentHardwareTable->BTNTCNotPressedThreshold;
    BTNTCPressedThreshold = _pMBUmainEnvironmentHardwareTable->BTNTCPressedThreshold;

    BTNVABalancedIlluminationMax = _pMBUmainEnvironmentHardwareTable->BTNVABalancedIlluminationMax;
    BTNVABalancedIlluminationMin = _pMBUmainEnvironmentHardwareTable->BTNVABalancedIlluminationMin;
    BTNSKBalancedIlluminationMax = _pMBUmainEnvironmentHardwareTable->BTNSKBalancedIlluminationMax;
    BTNSKBalancedIlluminationMin = _pMBUmainEnvironmentHardwareTable->BTNSKBalancedIlluminationMin;
    BTNTCBalancedIlluminationMax = _pMBUmainEnvironmentHardwareTable->BTNTCBalancedIlluminationMax;
    BTNTCBalancedIlluminationMin = _pMBUmainEnvironmentHardwareTable->BTNTCBalancedIlluminationMin;

    HDLWarningBalancedIlluminationMax = _pMBUmainEnvironmentHardwareTable->HDLWarningBalancedIlluminationMax;
    HDLWarningBalancedIlluminationMin = _pMBUmainEnvironmentHardwareTable->HDLWarningBalancedIlluminationMin;
    HDLIndicationBalancedIlluminationMax = _pMBUmainEnvironmentHardwareTable->HDLIndicationBalancedIlluminationMax;
    HDLIndicationBalancedIlluminationMin = _pMBUmainEnvironmentHardwareTable->HDLIndicationBalancedIlluminationMin;
    HDLIndicationDIMBalancedIlluminationMax = _pMBUmainEnvironmentHardwareTable->HDLIndicationDIMBalancedIlluminationMax;
    HDLIndicationDIMBalancedIlluminationMin = _pMBUmainEnvironmentHardwareTable->HDLIndicationDIMBalancedIlluminationMin;

    CTRLBalancedIlluminationMax = _pMBUmainEnvironmentHardwareTable->CTRLBalancedIlluminationMax;
    CTRLBalancedIlluminationMin = _pMBUmainEnvironmentHardwareTable->CTRLBalancedIlluminationMin;
    LOCKBalancedIlluminationMax = _pMBUmainEnvironmentHardwareTable->LOCKBalancedIlluminationMax;
    LOCKBalancedIlluminationMin = _pMBUmainEnvironmentHardwareTable->LOCKBalancedIlluminationMin;
}

void MBUmainCalibration::LockInterface()
{
    AxisRRangeLow.Lock();
    AxisRRangeHigh.Lock();

    FieldRLow.Lock();
    AxisRLow.Lock();
    FieldRMid.Lock();
    AxisRMid.Lock();
    FieldRHigh.Lock();
    AxisRHigh.Lock();

    AxisXRangeLow.Lock();
    AxisXRangeHigh.Lock();

    FieldXLow.Lock();
    AxisXLow.Lock();
    FieldXMid.Lock();
    AxisXMid.Lock();
    FieldXHigh.Lock();
    AxisXHigh.Lock();

    AxisYRangeLow.Lock();
    AxisYRangeHigh.Lock();

    FieldYLow.Lock();
    AxisYLow.Lock();
    FieldYMid.Lock();
    AxisYMid.Lock();
    FieldYHigh.Lock();
    AxisYHigh.Lock();

    InternalADCVREF.Lock();

    BTNVABalancedIlluminationMax.Lock();
    BTNVABalancedIlluminationMin.Lock();
    BTNSKBalancedIlluminationMax.Lock();
    BTNSKBalancedIlluminationMin.Lock();
    BTNTCBalancedIlluminationMax.Lock();
    BTNTCBalancedIlluminationMin.Lock();

    HDLWarningBalancedIlluminationMax.Lock();
    HDLWarningBalancedIlluminationMin.Lock();
    HDLIndicationBalancedIlluminationMax.Lock();
    HDLIndicationBalancedIlluminationMin.Lock();
    HDLIndicationDIMBalancedIlluminationMax.Lock();
    HDLIndicationDIMBalancedIlluminationMin.Lock();

    CTRLBalancedIlluminationMax.Lock();
    CTRLBalancedIlluminationMin.Lock();
    LOCKBalancedIlluminationMax.Lock();
    LOCKBalancedIlluminationMin.Lock();
}