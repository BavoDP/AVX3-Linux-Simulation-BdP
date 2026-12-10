/// Class providing access to calibration data for the xJU main device.
/// The data is read from the xJUmainEnvironmentHardwareTable
///

// Includes
#include "AVX3Calibration/xJUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;

// Local data
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> xJUmainCalibration::AxisRRangeLow;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> xJUmainCalibration::AxisRRangeHigh;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldRLow;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisRLow;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldRMid;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisRMid;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldRHigh;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisRHigh;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> xJUmainCalibration::AxisXRangeLow;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> xJUmainCalibration::AxisXRangeHigh;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldXLow;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisXLow;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldXMid;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisXMid;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldXHigh;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisXHigh;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> xJUmainCalibration::AxisYRangeLow;
SmartType<AngleDegrees::BaseT, AngleDegrees::Error> xJUmainCalibration::AxisYRangeHigh;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldYLow;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisYLow;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldYMid;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisYMid;
SmartType<FieldValue::BaseT, FieldValue::Error> xJUmainCalibration::FieldYHigh;
SmartType<SignalBipolar::BaseT, SignalBipolar::Error> xJUmainCalibration::AxisYHigh;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::BTNVANotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::BTNVAPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::BTNSKNotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::BTNSKPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::BTNTCNotPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::BTNTCPressedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::DMSWEngagedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::DMSWDisengagedThreshold;
SmartType<Voltage::BaseT, Voltage::Error> xJUmainCalibration::InternalADCVREF;
SmartType<uint16_t, 65535> xJUmainCalibration::BTNVABalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::BTNVABalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::BTNSKBalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::BTNSKBalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::BTNTCBalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::BTNTCBalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::WarningBalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::WarningBalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::Indication1BalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::Indication1BalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::Indication2BalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::Indication2BalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::CTRLBalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::CTRLBalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::LOCK1BalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::LOCK1BalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::LOCK2BalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::LOCK2BalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::JETanchorBalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::JETanchorBalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::SKBalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::SKBalancedIlluminationMin;
SmartType<uint16_t, 65535> xJUmainCalibration::VABalancedIlluminationMax;
SmartType<uint16_t, 65535> xJUmainCalibration::VABalancedIlluminationMin;

ErrorNo xJUmainCalibration::Status = ErrorNotInitialised;

const HamJet::Structures::AVX3MemoryStructures::xJUmainEnvironmentHardwareTable *xJUmainCalibration::_pxJUmainEnvironmentHardwareTable = nullptr;


// Local functions
void xJUmainCalibration::Init()
{
    _pxJUmainEnvironmentHardwareTable = xJUmainEnvironmentHardwareTable::Get();

    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Header.Format.Minor < xJUmainEnvironmentHardwareTable::FormatMinor)
    // Once xJUmainEnvironmentHardwareTable::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert( xJUmainEnvironmentHardwareTable::FormatMinor == 0, "xJUmainEnvironmentHardwareTable validation requires updating" );

    if ( _pxJUmainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &_pxJUmainEnvironmentHardwareTable->Header ) )
    {
        _DEBUG_ASSERT_( false );
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &_pxJUmainEnvironmentHardwareTable->Header, xJUmainEnvironmentHardwareTable::FormatMajor ) )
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
    if ( (Status == ErrorOK) || (Status == ErrorTruncated) )
    {
        if ( _pxJUmainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void xJUmainCalibration::UpdateFrom1v0()
{
    AxisRRangeLow = _pxJUmainEnvironmentHardwareTable->AxisRRangeLow;
    AxisRRangeHigh = _pxJUmainEnvironmentHardwareTable->AxisRRangeHigh;
    FieldRLow = _pxJUmainEnvironmentHardwareTable->FieldRLow;
    AxisRLow = _pxJUmainEnvironmentHardwareTable->AxisRLow;
    FieldRMid = _pxJUmainEnvironmentHardwareTable->FieldRMid;
    AxisRMid = _pxJUmainEnvironmentHardwareTable->AxisRMid;
    FieldRHigh = _pxJUmainEnvironmentHardwareTable->FieldRHigh;
    AxisRHigh = _pxJUmainEnvironmentHardwareTable->AxisRHigh;
    AxisXRangeLow = _pxJUmainEnvironmentHardwareTable->AxisXRangeLow;
    AxisXRangeHigh = _pxJUmainEnvironmentHardwareTable->AxisXRangeHigh;
    FieldXLow = _pxJUmainEnvironmentHardwareTable->FieldXLow;
    AxisXLow = _pxJUmainEnvironmentHardwareTable->AxisXLow;
    FieldXMid = _pxJUmainEnvironmentHardwareTable->FieldXMid;
    AxisXMid = _pxJUmainEnvironmentHardwareTable->AxisXMid;
    FieldXHigh = _pxJUmainEnvironmentHardwareTable->FieldXHigh;
    AxisXHigh = _pxJUmainEnvironmentHardwareTable->AxisXHigh;
    AxisYRangeLow = _pxJUmainEnvironmentHardwareTable->AxisYRangeLow;
    AxisYRangeHigh = _pxJUmainEnvironmentHardwareTable->AxisYRangeHigh;
    FieldYLow = _pxJUmainEnvironmentHardwareTable->FieldYLow;
    AxisYLow = _pxJUmainEnvironmentHardwareTable->AxisYLow;
    FieldYMid = _pxJUmainEnvironmentHardwareTable->FieldYMid;
    AxisYMid = _pxJUmainEnvironmentHardwareTable->AxisYMid;
    FieldYHigh = _pxJUmainEnvironmentHardwareTable->FieldYHigh;
    AxisYHigh = _pxJUmainEnvironmentHardwareTable->AxisYHigh;
    BTNVANotPressedThreshold = _pxJUmainEnvironmentHardwareTable->BTNVANotPressedThreshold;
    BTNVAPressedThreshold = _pxJUmainEnvironmentHardwareTable->BTNVAPressedThreshold;
    BTNSKNotPressedThreshold = _pxJUmainEnvironmentHardwareTable->BTNSKNotPressedThreshold;
    BTNSKPressedThreshold = _pxJUmainEnvironmentHardwareTable->BTNSKPressedThreshold;
    BTNTCNotPressedThreshold = _pxJUmainEnvironmentHardwareTable->BTNTCNotPressedThreshold;
    BTNTCPressedThreshold = _pxJUmainEnvironmentHardwareTable->BTNTCPressedThreshold;
    DMSWEngagedThreshold = _pxJUmainEnvironmentHardwareTable->DMSWEngagedThreshold;
    DMSWDisengagedThreshold = _pxJUmainEnvironmentHardwareTable->DMSWDisengagedThreshold;
    InternalADCVREF = _pxJUmainEnvironmentHardwareTable->InternalADCVREF;
    BTNVABalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->BTNVABalancedIlluminationMax;
    BTNVABalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->BTNVABalancedIlluminationMin;
    BTNSKBalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->BTNSKBalancedIlluminationMax;
    BTNSKBalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->BTNSKBalancedIlluminationMin;
    BTNTCBalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->BTNTCBalancedIlluminationMax;
    BTNTCBalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->BTNTCBalancedIlluminationMin;
    WarningBalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->WarningBalancedIlluminationMax;
    WarningBalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->WarningBalancedIlluminationMin;
    Indication1BalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->Indication1BalancedIlluminationMax;
    Indication1BalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->Indication1BalancedIlluminationMin;
    Indication2BalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->Indication2BalancedIlluminationMax;
    Indication2BalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->Indication2BalancedIlluminationMin;
    CTRLBalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->CTRLBalancedIlluminationMax;
    CTRLBalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->CTRLBalancedIlluminationMin;
    LOCK1BalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->LOCK1BalancedIlluminationMax;
    LOCK1BalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->LOCK1BalancedIlluminationMin;
    LOCK2BalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->LOCK2BalancedIlluminationMax;
    LOCK2BalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->LOCK2BalancedIlluminationMin;
    JETanchorBalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->JETanchorBalancedIlluminationMax;
    JETanchorBalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->JETanchorBalancedIlluminationMin;
    SKBalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->SKBalancedIlluminationMax;
    SKBalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->SKBalancedIlluminationMin;
    VABalancedIlluminationMax = _pxJUmainEnvironmentHardwareTable->VABalancedIlluminationMax;
    VABalancedIlluminationMin = _pxJUmainEnvironmentHardwareTable->VABalancedIlluminationMin;
}

void xJUmainCalibration::LockInterface()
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
    BTNVANotPressedThreshold.Lock();
    BTNVAPressedThreshold.Lock();
    BTNSKNotPressedThreshold.Lock();
    BTNSKPressedThreshold.Lock();
    BTNTCNotPressedThreshold.Lock();
    BTNTCPressedThreshold.Lock();
    DMSWEngagedThreshold.Lock();
    DMSWDisengagedThreshold.Lock();
    InternalADCVREF.Lock();
    BTNVABalancedIlluminationMax.Lock();
    BTNVABalancedIlluminationMin.Lock();
    BTNSKBalancedIlluminationMax.Lock();
    BTNSKBalancedIlluminationMin.Lock();
    BTNTCBalancedIlluminationMax.Lock();
    BTNTCBalancedIlluminationMin.Lock();
    WarningBalancedIlluminationMax.Lock();
    WarningBalancedIlluminationMin.Lock();
    Indication1BalancedIlluminationMax.Lock();
    Indication1BalancedIlluminationMin.Lock();
    Indication2BalancedIlluminationMax.Lock();
    Indication2BalancedIlluminationMin.Lock();
    CTRLBalancedIlluminationMax.Lock();
    CTRLBalancedIlluminationMin.Lock();
    LOCK1BalancedIlluminationMax.Lock();
    LOCK1BalancedIlluminationMax.Lock();
    LOCK2BalancedIlluminationMin.Lock();
    LOCK2BalancedIlluminationMin.Lock();
    JETanchorBalancedIlluminationMax.Lock();
    JETanchorBalancedIlluminationMin.Lock();
    SKBalancedIlluminationMax.Lock();
    SKBalancedIlluminationMin.Lock();
    VABalancedIlluminationMax.Lock();
    VABalancedIlluminationMin.Lock();
}