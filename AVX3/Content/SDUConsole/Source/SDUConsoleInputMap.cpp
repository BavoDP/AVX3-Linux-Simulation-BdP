/// Mapping for SDU button inputs
///

// Includes
#include "SDUConsoleInputMap.h"
#include "ConsoleModelManager.h"
#include "AVX3Calibration/SDUmainCalibration.h"

#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Characteristics::Calibration;
using HamJet::Drivers::HWMap::ADCChannel;
using namespace HamJet::Types::HJTypes;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
ErrorNo SDUConsoleInputMap::Status = ErrorNotInitialised;
ADCButtonMapping SDUConsoleInputMap::ButtonMap[SDUButton::ButtonCount];

void SDUConsoleInputMap::Init()
{
    Button::Function Softkey1Function = Button::Function::DisplaySoftButton;
    Button::Function Softkey2Function = Button::Function::DisplaySoftButton;
    Button::Function Softkey3Function = Button::Function::DisplaySoftButton;
    Button::Function Softkey4Function = Button::Function::DisplaySoftButton;
    Button::Function Softkey5Function = Button::Function::DisplaySoftButton;

    // Note that the softkeys are in order from left to right
    ButtonMap[SDUButton::SoftButton0] = { ADCChannel::ADCBTN1, Softkey1Function, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[SDUButton::SoftButton1] = { ADCChannel::ADCBTN2, Softkey2Function, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[SDUButton::SoftButton2] = { ADCChannel::ADCBTN3, Softkey3Function, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[SDUButton::SoftButton3] = { ADCChannel::ADCBTN4, Softkey4Function, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[SDUButton::SoftButton4] = { ADCChannel::ADCBTN5, Softkey5Function, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[SDUButton::AlarmAckOrSilenceButton] = { ADCChannel::ADCBTN6, Button::Function::AlarmAckOrSilence, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[SDUButton::DownButton] = { ADCChannel::ADCBTN7, Button::Function::DisplayNavigateDown, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[SDUButton::SelectButton] = { ADCChannel::ADCBTN8, Button::Function::DisplayNavigateSelect, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };
    ButtonMap[SDUButton::UpButton] = { ADCChannel::ADCBTN9, Button::Function::DisplayNavigateUp, (Voltage)SDUmainCalibration::BTNPressedThreshold, (Voltage)SDUmainCalibration::BTNNotPressedThreshold };

    Status = ErrorOK;
}
