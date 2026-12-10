/// Mapping for LCU Local Control button inputs
///
/// @file   LCULocalControlInputMap.cpp
/// @date   13/12/2018
///

// Includes
#include "LCULocalControlInputMap.h"
#include "Generated/HWMap.h"
#include "AVX3Calibration/LCUmainCalibration.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Types::HJTypes;

using HamJet::Drivers::HWMap::ADCChannel;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
ErrorNo LCULocalControlInputMap::Status = ErrorNotInitialised;
ADCButtonMapping LCULocalControlInputMap::ButtonMap[LCUButton::ButtonCount];


void LCULocalControlInputMap::Init()
{
    ButtonMap[LCUButton::LocalToggleButton] = { ADCChannel::ADCBTN5, Button::Function::LocalToggle, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::RPMIncrementButton] = { ADCChannel::ADCBTN6, Button::Function::RPMIncrement, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::RPMDecrementButton] = { ADCChannel::ADCBTN2, Button::Function::RPMDecrement, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::SteeringDecrementButton] = { ADCChannel::ADCBTN11, Button::Function::SteeringDecrement, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::SteeringIncrementButton] = { ADCChannel::ADCBTN9, Button::Function::SteeringIncrement, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::ReverseIncrementButton] = { ADCChannel::ADCBTN8, Button::Function::ReverseIncrement, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::ReverseDecrementButton] = { ADCChannel::ADCBTN13, Button::Function::ReverseDecrement, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::GearboxControlButton] = { ADCChannel::ADCBTN10, Button::Function::LocalGearboxControl, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::NavigateUpButton] = { ADCChannel::ADCBTN7, Button::Function::DisplayNavigateUp, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::NavigateDownButton] = { ADCChannel::ADCBTN1, Button::Function::DisplayNavigateDown, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::NavigateSelectButton] = { ADCChannel::ADCBTN4, Button::Function::DisplayNavigateSelect, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::NavigateEscapeButton] = { ADCChannel::ADCBTN3, Button::Function::DisplayNavigateEscape, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[LCUButton::AlarmSilenceButton] = { ADCChannel::ADCBTN12, Button::Function::AlarmAckOrSilence, (Voltage)LCUmainCalibration::BTNPressedThreshold, (Voltage)LCUmainCalibration::BTNNotPressedThreshold };

    Status = ErrorOK;
}
