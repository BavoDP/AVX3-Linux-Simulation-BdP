/// xJUConsoleInputMap for an xJU that maps inputs to functions
///

// Includes
#include "xJUCommon/xJUConsoleInputMap.h"

#include "HJIdentity/NodeIdentity.h"
#include "AVX3Population/xJUmainPopulation.h"
#include "AVX3Calibration/xJUmainCalibration.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Enum.h"

#include "xJUCommon/Generated/HWMap.h"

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
using namespace HamJet::Data::Utilities;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
ErrorNo xJUConsoleInputMap::Status = ErrorNotInitialised;

ADCButtonMapping xJUConsoleInputMap::ADCButtonMap[ADCButton::ButtonCount];
AxisMapping xJUConsoleInputMap::AxisMap[MaximumAxisCount];


void xJUConsoleInputMap::Init()
{
    // Only map inputs if ALL inputs Calibration and Population values are not defaulted
    if ( !xJUmainPopulation::BTNVAFitted.IsDefaulted() &&
         !xJUmainPopulation::BTNSKFitted.IsDefaulted() &&
         !xJUmainPopulation::BTNTCFitted.IsDefaulted() &&
         !xJUmainCalibration::AxisRRangeLow.IsDefaulted() &&
         !xJUmainCalibration::AxisRRangeHigh.IsDefaulted() &&
         !xJUmainCalibration::FieldRLow.IsDefaulted() &&
         !xJUmainCalibration::AxisRLow.IsDefaulted() &&
         !xJUmainCalibration::FieldRMid.IsDefaulted() &&
         !xJUmainCalibration::AxisRMid.IsDefaulted() &&
         !xJUmainCalibration::FieldRHigh.IsDefaulted() &&
         !xJUmainCalibration::AxisRHigh.IsDefaulted() &&
         !xJUmainCalibration::AxisXRangeLow.IsDefaulted() &&
         !xJUmainCalibration::AxisXRangeHigh.IsDefaulted() &&
         !xJUmainCalibration::FieldXLow.IsDefaulted() &&
         !xJUmainCalibration::AxisXLow.IsDefaulted() &&
         !xJUmainCalibration::FieldXMid.IsDefaulted() &&
         !xJUmainCalibration::AxisXMid.IsDefaulted() &&
         !xJUmainCalibration::FieldXHigh.IsDefaulted() &&
         !xJUmainCalibration::AxisXHigh.IsDefaulted() &&
         !xJUmainCalibration::AxisYRangeLow.IsDefaulted() &&
         !xJUmainCalibration::AxisYRangeHigh.IsDefaulted() &&
         !xJUmainCalibration::FieldYLow.IsDefaulted() &&
         !xJUmainCalibration::AxisYLow.IsDefaulted() &&
         !xJUmainCalibration::FieldYMid.IsDefaulted() &&
         !xJUmainCalibration::AxisYMid.IsDefaulted() &&
         !xJUmainCalibration::FieldYHigh.IsDefaulted() &&
         !xJUmainCalibration::AxisYHigh.IsDefaulted() &&
         // Is not used directly but the ADCInput class indirectly uses InternalADCVREF
         !xJUmainCalibration::InternalADCVREF.IsDefaulted() )
    {
        if ( xJUmainPopulation::AxisRFitted &&
             xJUmainPopulation::AxisXFitted  &&
             xJUmainPopulation::AxisYFitted )
        {
            // All three axes are fitted = OK
        }
        else if ( xJUmainPopulation::AxisRFitted &&
                  !xJUmainPopulation::AxisXFitted &&
                  !xJUmainPopulation::AxisYFitted )
        {
            // SJU
        }
        else if ( xJUmainPopulation::AxisRFitted &&
                  xJUmainPopulation::AxisXFitted &&
                  !xJUmainPopulation::AxisYFitted )
        {
            // SMJU
        }
        else
        {
            // Invalid or not yet supported
            Status = ErrorInvalid;
        }

        if ( Status != ErrorInvalid )
        {
            if ( xJUmainPopulation::AxisRFitted )
            {
                AxisMap[Enum::Value( ThreeAxisInput::Yaw )] =
                {
                    xJUmainPopulation::AxisRSPIFitted ? HWMap::ADCChannel::ADCMAG_0 : HWMap::ADCChannel::ADCBUF_R,
                    (AngleDegrees)xJUmainCalibration::AxisRRangeLow, (AngleDegrees)xJUmainCalibration::AxisRRangeHigh,
                    {
                        (FieldValue)xJUmainCalibration::FieldRLow, (SignalBipolar)xJUmainCalibration::AxisRLow,
                        (FieldValue)xJUmainCalibration::FieldRMid, (SignalBipolar)xJUmainCalibration::AxisRMid,
                        (FieldValue)xJUmainCalibration::FieldRHigh, (SignalBipolar)xJUmainCalibration::AxisRHigh
                    },
                    // The non-SPI axes are Ratiometric
                    !xJUmainPopulation::AxisRSPIFitted
                };

            }

            if ( xJUmainPopulation::AxisXFitted )
            {
                AxisMap[Enum::Value( ThreeAxisInput::Surge )] =
                {
                    // PENDING: We don't know how X and Y will map to MAG_1 and MAG_2 (if ever), so this is just a guess
                    xJUmainPopulation::AxisXSPIFitted ? HWMap::ADCChannel::ADCMAG_1 : HWMap::ADCChannel::ADCBUF_X,
                    (AngleDegrees)xJUmainCalibration::AxisXRangeLow, (AngleDegrees)xJUmainCalibration::AxisXRangeHigh,
                    {
                        (FieldValue)xJUmainCalibration::FieldXLow, (SignalBipolar)xJUmainCalibration::AxisXLow,
                        (FieldValue)xJUmainCalibration::FieldXMid, (SignalBipolar)xJUmainCalibration::AxisXMid,
                        (FieldValue)xJUmainCalibration::FieldXHigh, (SignalBipolar)xJUmainCalibration::AxisXHigh
                    },
                    // The non-SPI axes are Ratiometric
                    !xJUmainPopulation::AxisXSPIFitted
                };
            }

            if ( xJUmainPopulation::AxisYFitted )
            {
                AxisMap[Enum::Value( ThreeAxisInput::Sway )] =
                {
                    // PENDING: We don't know how X and Y will map to MAG_1 and MAG_2 (if ever), so this is just a guess
                    xJUmainPopulation::AxisYSPIFitted ? HWMap::ADCChannel::ADCMAG_2 : HWMap::ADCChannel::ADCBUF_Y,
                    (AngleDegrees)xJUmainCalibration::AxisYRangeLow, (AngleDegrees)xJUmainCalibration::AxisYRangeHigh,
                    {
                        (FieldValue)xJUmainCalibration::FieldYLow, (SignalBipolar)xJUmainCalibration::AxisYLow,
                        (FieldValue)xJUmainCalibration::FieldYMid, (SignalBipolar)xJUmainCalibration::AxisYMid,
                        (FieldValue)xJUmainCalibration::FieldYHigh, (SignalBipolar)xJUmainCalibration::AxisYHigh
                    },
                    // The non-SPI axes are Ratiometric
                    !xJUmainPopulation::AxisYSPIFitted
                };
            }


            // Populate ButtonMap
            if ( xJUmainPopulation::BTNVAFitted )
            {
                ADCButtonMap[ADCButton::VirtualAnchorToggleButton] = { ADCChannel::ADCBTN_VA, Button::Function::VirtualAnchorToggle,
                    (Voltage)xJUmainCalibration::BTNVAPressedThreshold,
                    (Voltage)xJUmainCalibration::BTNVANotPressedThreshold };
            }

            if ( xJUmainPopulation::BTNSKFitted )
            {
                ADCButtonMap[ADCButton::StationKeepingToggleButton] = { ADCChannel::ADCBTN_SK, Button::Function::StationKeepingToggle,
                    (Voltage)xJUmainCalibration::BTNSKPressedThreshold,
                    (Voltage)xJUmainCalibration::BTNSKNotPressedThreshold };
            }

            if ( xJUmainPopulation::BTNTCFitted )
            {
                ADCButtonMap[ADCButton::TakeControlButton] = { ADCChannel::ADCBTN_TC, Button::Function::TakeControl,
                    (Voltage)xJUmainCalibration::BTNTCPressedThreshold,
                    (Voltage)xJUmainCalibration::BTNTCNotPressedThreshold };
            }
            Status = ErrorOK;
        }
    }
    else
    {
        Status = ErrorInvalid;
    }
}
