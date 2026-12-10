/// CIUConsoleInputMap for a CIU that maps inputs to functions
///
/// @file   CIUConsoleInputMap.cpp
/// @date   29/06/16
///

// Includes
#include "CIUConsoleInputMap.h"

#include "NodeIdentity.h"
#include "AVX3Population/CIUmainPopulation.h"
#include "AVX3Calibration/CIUmainCalibration.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJIdentity/NodeIdentity.h"

#include "Generated/HWMap.h"

using AVX3::Button;
using HamJet::Drivers::HWMap::ADCChannel;

using namespace AVX3;
using namespace HamJet::Characteristics;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
ErrorNo CIUConsoleInputMap::Status = ErrorNotInitialised;

ADCButtonMapping CIUConsoleInputMap::ButtonMap[ButtonCount];
AxisMapping CIUConsoleInputMap::AxisMap[AxisCount];


void CIUConsoleInputMap::Init()
{
    // Only map inputs if ALL inputs Calibration and Population values are not defaulted
    if (!CIUmainPopulation::MLX1Fitted.IsDefaulted() &&
        !CIUmainPopulation::MLX2Fitted.IsDefaulted() &&
        !CIUmainPopulation::BTN3Fitted.IsDefaulted() &&
        !CIUmainCalibration::Axis1RangeLow.IsDefaulted() &&
        !CIUmainCalibration::Axis1RangeHigh.IsDefaulted() &&
        !CIUmainCalibration::MLX1Low.IsDefaulted() &&
        !CIUmainCalibration::Axis1Low.IsDefaulted() &&
        !CIUmainCalibration::MLX1Mid.IsDefaulted() &&
        !CIUmainCalibration::Axis1Mid.IsDefaulted() &&
        !CIUmainCalibration::MLX1High.IsDefaulted() &&
        !CIUmainCalibration::Axis1High.IsDefaulted() &&
        !CIUmainCalibration::Axis2RangeLow.IsDefaulted() &&
        !CIUmainCalibration::Axis2RangeHigh.IsDefaulted() &&
        !CIUmainCalibration::MLX2Low.IsDefaulted() &&
        !CIUmainCalibration::Axis2Low.IsDefaulted() &&
        !CIUmainCalibration::MLX2Mid.IsDefaulted() &&
        !CIUmainCalibration::Axis2Mid.IsDefaulted() &&
        !CIUmainCalibration::MLX2High.IsDefaulted() &&
        !CIUmainCalibration::Axis2High.IsDefaulted())
    {
        AxisMapping Axis1 =
        {
            HWMap::ADCRotation1,
            (AngleDegrees)CIUmainCalibration::Axis1RangeLow,
            (AngleDegrees)CIUmainCalibration::Axis1RangeHigh,
            {
                (FieldValue)CIUmainCalibration::MLX1Low,
                (SignalBipolar)CIUmainCalibration::Axis1Low,
                (FieldValue)CIUmainCalibration::MLX1Mid,
                (SignalBipolar)CIUmainCalibration::Axis1Mid,
                (FieldValue)CIUmainCalibration::MLX1High,
                (SignalBipolar)CIUmainCalibration::Axis1High
            },
            false
        };

        AxisMapping Axis2 =
        {
            HWMap::ADCRotation2,
            (AngleDegrees)CIUmainCalibration::Axis2RangeLow, (AngleDegrees)CIUmainCalibration::Axis2RangeHigh,
            {
                (FieldValue)CIUmainCalibration::MLX2Low,
                (SignalBipolar)CIUmainCalibration::Axis2Low,
                (FieldValue)CIUmainCalibration::MLX2Mid,
                (SignalBipolar)CIUmainCalibration::Axis2Mid,
                (FieldValue)CIUmainCalibration::MLX2High,
                (SignalBipolar)CIUmainCalibration::Axis2High
            },
            false
        };

        switch (NodeIdentity::UnitType())
        {
        case HamJet::Types::AVX3Types::UnitType::HJU:
        case HamJet::Types::AVX3Types::UnitType::HWU:
        case HamJet::Types::AVX3Types::UnitType::HTU:
            _DEBUG_ASSERT_(CIUmainPopulation::MLX1Fitted == true);
            _DEBUG_ASSERT_(CIUmainPopulation::MLX2Fitted == false);

            // Populate AxisMap
            if (CIUmainPopulation::MLX1Fitted)
            {
                AxisMap[0] = Axis1;
            }

            // Populate ButtonMap
            if (CIUmainPopulation::BTN3Fitted)
            {
                ButtonMap[CIUButton::TakeControlButton] =
                {
                    ADCChannel::ADCBTN3,
                    Button::Function::TakeControl,
                    (Voltage)CIUmainCalibration::BTN3PressedThreshold,
                    (Voltage)CIUmainCalibration::BTN3NotPressedThreshold
                };
            }

            break;

        case HamJet::Types::AVX3Types::UnitType::DLU:
            _DEBUG_ASSERT_(CIUmainPopulation::MLX1Fitted == true);
            _DEBUG_ASSERT_(CIUmainPopulation::MLX2Fitted == true);

            // Each node has Axis1 as their 'local' axis but AxisMap must be consistent between them
            switch (Identity::NodeIdentity::NodeNumber())
            {
            case 0:

                // Populate AxisMap
                if (CIUmainPopulation::MLX1Fitted)
                {
                    AxisMap[0] = Axis1;
                }
                if (CIUmainPopulation::MLX2Fitted)
                {
                    AxisMap[1] = Axis2;
                }

                break;

            case 1:

                // Populate AxisMap
                if (CIUmainPopulation::MLX2Fitted)
                {
                    AxisMap[0] = Axis2;
                }
                if (CIUmainPopulation::MLX1Fitted)
                {
                    AxisMap[1] = Axis1;
                }

                break;

            default:

                // Do nothing, leave mappings as None
                break;
            }
            break;

        default:

            // Do nothing, leave mappings as None
            break;
        }

        Status = ErrorOK;
    }
    else
    {
        Status = ErrorInvalid;
    }
}
