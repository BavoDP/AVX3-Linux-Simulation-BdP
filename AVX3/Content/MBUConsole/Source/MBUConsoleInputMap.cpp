/// MBUConsoleInputMap for a MBU that maps inputs to functions
///

// Includes
#include "MBUConsoleInputMap.h"

#include "HJIdentity/NodeIdentity.h"
#include "AVX3Population/MBUmainPopulation.h"
#include "AVX3Calibration/MBUmainCalibration.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"

#include "Generated/HWMap.h"

using AVX3::Button;
using HamJet::Drivers::HWMap::ADCChannel;
using HamJet::Drivers::HWMap::InputPin;

using namespace AVX3;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types::HJTypes;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
ErrorNo MBUConsoleInputMap::Status = ErrorNotInitialised;

ADCButtonMapping MBUConsoleInputMap::ADCButtonMap[MBUADCButton::ADCButtonCount];
GPIOButtonMapping MBUConsoleInputMap::GPIOButtonMap[MBUGPIOButton::GPIOButtonCount];
AxisMapping MBUConsoleInputMap::AxisMap[AxisCount];


void MBUConsoleInputMap::Init()
{
    // Only map inputs if ALL inputs Calibration and Population values are not defaulted
    if (!MBUmainPopulation::BTNVAFitted.IsDefaulted() &&
        !MBUmainPopulation::BTNSKFitted.IsDefaulted() &&
        !MBUmainPopulation::BTNTCFitted.IsDefaulted() &&
        !MBUmainCalibration::AxisRRangeLow.IsDefaulted() &&
        !MBUmainCalibration::AxisRRangeHigh.IsDefaulted() &&
        !MBUmainCalibration::FieldRLow.IsDefaulted() &&
        !MBUmainCalibration::AxisRLow.IsDefaulted() &&
        !MBUmainCalibration::FieldRMid.IsDefaulted() &&
        !MBUmainCalibration::AxisRMid.IsDefaulted() &&
        !MBUmainCalibration::FieldRHigh.IsDefaulted() &&
        !MBUmainCalibration::AxisRHigh.IsDefaulted() &&
        !MBUmainCalibration::AxisXRangeLow.IsDefaulted() &&
        !MBUmainCalibration::AxisXRangeHigh.IsDefaulted() &&
        !MBUmainCalibration::FieldXLow.IsDefaulted() &&
        !MBUmainCalibration::AxisXLow.IsDefaulted() &&
        !MBUmainCalibration::FieldXMid.IsDefaulted() &&
        !MBUmainCalibration::AxisXMid.IsDefaulted() &&
        !MBUmainCalibration::FieldXHigh.IsDefaulted() &&
        !MBUmainCalibration::AxisXHigh.IsDefaulted() &&
        !MBUmainCalibration::AxisYRangeLow.IsDefaulted() &&
        !MBUmainCalibration::AxisYRangeHigh.IsDefaulted() &&
        !MBUmainCalibration::FieldYLow.IsDefaulted() &&
        !MBUmainCalibration::AxisYLow.IsDefaulted() &&
        !MBUmainCalibration::FieldYMid.IsDefaulted() &&
        !MBUmainCalibration::AxisYMid.IsDefaulted() &&
        !MBUmainCalibration::FieldYHigh.IsDefaulted() &&
        !MBUmainCalibration::AxisYHigh.IsDefaulted() &&
        // Is not used directly but the ADCInput class indirectly uses InternalADCVREF
        !MBUmainCalibration::InternalADCVREF.IsDefaulted())
    {
        AxisMapping axisR =
        {
            HWMap::ADCChannel::ADCMAG_R,
                              (AngleDegrees)MBUmainCalibration::AxisRRangeLow, (AngleDegrees)MBUmainCalibration::AxisRRangeHigh,
            {
                (FieldValue)MBUmainCalibration::FieldRLow, (SignalBipolar)MBUmainCalibration::AxisRLow,
                                (FieldValue)MBUmainCalibration::FieldRMid, (SignalBipolar)MBUmainCalibration::AxisRMid,
                (FieldValue)MBUmainCalibration::FieldRHigh, (SignalBipolar)MBUmainCalibration::AxisRHigh
            },
            true
        };
        AxisMapping axisX =
        {
            HWMap::ADCChannel::ADCMAG_X,
                              (AngleDegrees)MBUmainCalibration::AxisXRangeLow, (AngleDegrees)MBUmainCalibration::AxisXRangeHigh,
            {
                (FieldValue)MBUmainCalibration::FieldXLow, (SignalBipolar)MBUmainCalibration::AxisXLow,
                                (FieldValue)MBUmainCalibration::FieldXMid, (SignalBipolar)MBUmainCalibration::AxisXMid,
                (FieldValue)MBUmainCalibration::FieldXHigh, (SignalBipolar)MBUmainCalibration::AxisXHigh
            },
            true
        };
        AxisMapping axisY =
        {
            HWMap::ADCChannel::ADCMAG_Y,
                              (AngleDegrees)MBUmainCalibration::AxisYRangeLow, (AngleDegrees)MBUmainCalibration::AxisYRangeHigh,
            {
                (FieldValue)MBUmainCalibration::FieldYLow, (SignalBipolar)MBUmainCalibration::AxisYLow,
                              (FieldValue)MBUmainCalibration::FieldYMid, (SignalBipolar)MBUmainCalibration::AxisYMid,
                (FieldValue)MBUmainCalibration::FieldYHigh, (SignalBipolar)MBUmainCalibration::AxisYHigh
            },
            true
        };

        // Populate AxisMap
        // Axis 0 = Surge = Axis Y
        AxisMap[MBUAxis::Surge] = axisY;
        // Axis 1 = Sway = Axis X
        AxisMap[MBUAxis::Sway] = axisX;
        // Axis 2 = Yaw = Axis Rotation (Axis R)
        AxisMap[MBUAxis::Yaw] = axisR;


        // Populate ButtonMap
        ADCButtonMap[MBUADCButton::VirtualAnchorToggleButton] = { ADCChannel::ADCBTN_VA, Button::Function::VirtualAnchorToggle,
            (Voltage)MBUmainCalibration::BTNVAPressedThreshold,
            (Voltage)MBUmainCalibration::BTNVANotPressedThreshold };

        ADCButtonMap[MBUADCButton::StationKeepingToggleButton] = { ADCChannel::ADCBTN_SK, Button::Function::StationKeepingToggle,
            (Voltage)MBUmainCalibration::BTNSKPressedThreshold,
            (Voltage)MBUmainCalibration::BTNSKNotPressedThreshold };

        if ( MBUmainPopulation::BTNTCFitted )
        {
            ADCButtonMap[MBUADCButton::TakeControlButton] = { ADCChannel::ADCBTN_TC, Button::Function::TakeControl,
                (Voltage)MBUmainCalibration::BTNTCPressedThreshold,
                (Voltage)MBUmainCalibration::BTNTCNotPressedThreshold };
        }

        // GPIO Buttons are always fitted.
        {
            GPIOButtonMap[MBUGPIOButton::MouseboatHoldToggleButton] = { InputPin::InputSW_HOLD, Button::Function::MouseboatHoldToggle };
            GPIOButtonMap[MBUGPIOButton::MouseboatGainDecrementButton] = { InputPin::InputSW_MINUS, Button::Function::MouseboatGainDecrement };
            GPIOButtonMap[MBUGPIOButton::MouseboatGainIncrementButton] = { InputPin::InputSW_PLUS, Button::Function::MouseboatGainIncrement };
        }
        Status = ErrorOK;
    }
    else
    {
        Status = ErrorInvalid;
    }
}
