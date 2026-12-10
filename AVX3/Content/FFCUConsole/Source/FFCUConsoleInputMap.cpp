/// FFCUConsoleInputMap for a FFCU that maps inputs to functions
///

// Includes
#include "FFCUConsoleInputMap.h"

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


// Local data
ErrorNo FFCUConsoleInputMap::Status = ErrorNotInitialised;

ADCButtonMapping FFCUConsoleInputMap::ADCButtonMap[ADCButton::ButtonCount];
AxisMapping FFCUConsoleInputMap::AxisInputMap[ADCAxis::InputCount];


void FFCUConsoleInputMap::Init()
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
        // This is the specific FFCU Configuration
        if ( !xJUmainPopulation::AxisRFitted &&
             // X (MAG_0) and Y (MAG_1) Axes are the Orthogonal Pair
             xJUmainPopulation::AxisXFitted &&
             xJUmainPopulation::AxisYFitted &&
             xJUmainPopulation::BTNTCFitted &&
             xJUmainPopulation::BTNVAFitted )
        {
            // FFCU!!!
        }
        else
        {
            // Invalid or not yet supported
            Status = ErrorInvalid;
        }

        if ( Status != ErrorInvalid )
        {
            // Populate AxisInputMap - There is only one Axis - but it has TWO Inputs (an Orthogonal Pair)
            AxisInputMap[ADCAxis::MAG_0Input] =
            {
                xJUmainPopulation::AxisXSPIFitted ? HWMap::ADCChannel::ADCMAG_0
                                                  : HWMap::ADCChannel::ADCBUF_X,
                AngleDegrees::NotFitted, AngleDegrees::NotFitted,
                {
                    (FieldValue)xJUmainCalibration::FieldXLow, (SignalBipolar)xJUmainCalibration::AxisXLow,
                    FieldValue::NotFitted, SignalBipolar::NotFitted,
                    (FieldValue)xJUmainCalibration::FieldXHigh, (SignalBipolar)xJUmainCalibration::AxisXHigh
                },
                // The non-SPI axes are Ratiometric
                !xJUmainPopulation::AxisXSPIFitted
            };

            AxisInputMap[ADCAxis::MAG_1Input] =
            {
                xJUmainPopulation::AxisYSPIFitted ? HWMap::ADCChannel::ADCMAG_1
                                                  : HWMap::ADCChannel::ADCBUF_Y,
                AngleDegrees::NotFitted, AngleDegrees::NotFitted,
                {
                    (FieldValue)xJUmainCalibration::FieldYLow, (SignalBipolar)xJUmainCalibration::AxisYLow,
                    FieldValue::NotFitted, SignalBipolar::NotFitted,
                    (FieldValue)xJUmainCalibration::FieldYHigh, (SignalBipolar)xJUmainCalibration::AxisYHigh
                },
                // The non-SPI axes are Ratiometric
                !xJUmainPopulation::AxisYSPIFitted
            };

            // Populate ButtonMap - always the same TWO for a FFCU...
            ADCButtonMap[ADCButton::ActivateButton] = { ADCChannel::ADCBTN_TC, Button::Function::JETfighterActivate,
                                                        (Voltage)xJUmainCalibration::BTNTCPressedThreshold,
                                                        (Voltage)xJUmainCalibration::BTNTCNotPressedThreshold };
            ADCButtonMap[ADCButton::IdleThrottleButton] = { ADCChannel::ADCBTN_VA, Button::Function::JETfighterIdleThrottle,
                                                            (Voltage)xJUmainCalibration::BTNVAPressedThreshold,
                                                            (Voltage)xJUmainCalibration::BTNVANotPressedThreshold };

            Status = ErrorOK;
        }
    }
    else
    {
        Status = ErrorInvalid;
    }
}
