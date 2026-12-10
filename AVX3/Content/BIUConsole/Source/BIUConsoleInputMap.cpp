/// Mapping for BIU button inputs
///
/// @file   BIUConsoleInputMap.cpp
/// @date   20/05/16
///

// Includes
#include "BIUConsoleInputMap.h"

#include "AVX3Calibration/BIUmainCalibration.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Types::HJTypes;

using HamJet::Drivers::HWMap::ADCChannel;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
ErrorNo BIUConsoleInputMap::Status = ErrorNotInitialised;
ADCButtonMapping BIUConsoleInputMap::ButtonMap[BIUButton::ButtonCount];


void BIUConsoleInputMap::Init()
{
    // These could be statically initialised, but it is done this way
    // to follow the same pattern as CIUConsole, and incase any calibration
    // or population options need to be taken into account in the future
    ButtonMap[BIUButton::BackupToggleButton] = { ADCChannel::ADCBTN1, Button::Function::BackupToggle,
                                                 (Voltage)BIUmainCalibration::BTNPressedThreshold,
                                                 (Voltage)BIUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[BIUButton::RPMIncrementButton] = { ADCChannel::ADCBTN2, Button::Function::RPMIncrement,
                                                 (Voltage)BIUmainCalibration::BTNPressedThreshold,
                                                 (Voltage)BIUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[BIUButton::RPMDecrementButton] = { ADCChannel::ADCBTN3, Button::Function::RPMDecrement,
                                                 (Voltage)BIUmainCalibration::BTNPressedThreshold,
                                                 (Voltage)BIUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[BIUButton::SteeringDecrementButton] = { ADCChannel::ADCBTN4, Button::Function::SteeringDecrement,
                                                      (Voltage)BIUmainCalibration::BTNPressedThreshold,
                                                      (Voltage)BIUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[BIUButton::SteeringIncrementButton] = { ADCChannel::ADCBTN5, Button::Function::SteeringIncrement,
                                                      (Voltage)BIUmainCalibration::BTNPressedThreshold,
                                                      (Voltage)BIUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[BIUButton::ReverseIncrementButton] = { ADCChannel::ADCBTN6, Button::Function::ReverseIncrement,
                                                     (Voltage)BIUmainCalibration::BTNPressedThreshold,
                                                     (Voltage)BIUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[BIUButton::ReverseDecrementButton] = { ADCChannel::ADCBTN7, Button::Function::ReverseDecrement,
                                                     (Voltage)BIUmainCalibration::BTNPressedThreshold,
                                                     (Voltage)BIUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[BIUButton::BackupGearboxControlButton] = { ADCChannel::ADCBTN8, Button::Function::BackupGearboxControl,
                                                         (Voltage)BIUmainCalibration::BTNPressedThreshold,
                                                         (Voltage)BIUmainCalibration::BTNNotPressedThreshold };

    Status = ErrorOK;
}
