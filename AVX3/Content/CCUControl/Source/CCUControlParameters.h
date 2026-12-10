/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"

#include "JetControlParameters.h"
#include "PropulsionControlParameters.h"
#include "VesselControlParameters.h"

// Types
namespace AVX3
{
    class CCUControlParameters : JetControlParameters
    {
    public:
        static void Init();

        /// ThreeAxisControl Parameters
        static HamJet::Types::HJTypes::PercentageShort InitialMaximumSwayThrottle();
        static HamJet::Types::HJTypes::PercentageShort InitialMaximumAheadThrottle();
        static HamJet::Types::HJTypes::PercentageShort InitialMaximumAsternThrottle();
        static HamJet::Types::HJTypes::PercentageShort InitialMaximumYawThrottle();
        static HamJet::Types::HJTypes::AngleDegrees InitialHelmCompensation();
        static HamJet::Types::HJTypes::PercentageShort InitialSidewaysAheadDemand();

        // This is an outright Throttle Percentage Limit (which can specify the upper limit of the allowable span)
        static HamJet::Types::HJTypes::PercentageShort InitialThreeAxisMaximumThrottle();

        /// Jet Shaft Speed Parameters
        static bool ShaftSpeedInputIsFitted();
        static HamJet::Types::HJTypes::ValidatedUInt8 JetShaftFeatureCount();
        static bool ShaftSpeedPowerIs12V();

        /// Jet Sensor Parameters
        static HamJet::Types::HJTypes::Gain HydraulicOilLevelInputGain();
        static bool HydraulicOilLevelPowerIs12V();
        static bool HydraulicOilLevelEnablePullUp();
        static bool HydraulicOilLevelEnablePullDown();

        static HamJet::Types::HJTypes::Gain HydraulicOilTemperatureInputGain();
        static bool HydraulicOilTemperaturePowerIs12V();
        static bool HydraulicOilTemperatureEnablePullUp();
        static bool HydraulicOilTemperatureEnablePullDown();

        static HamJet::Types::HJTypes::Gain HydraulicOilPressureInputGain();
        static bool HydraulicOilPressurePowerIs12V();
        static bool HydraulicOilPressureEnablePullUp();
        static bool HydraulicOilPressureEnablePullDown();

        static HamJet::Types::HJTypes::Gain BearingOilLevelInputGain();
        static bool BearingOilLevelPowerIs12V();
        static bool BearingOilLevelEnablePullUp();
        static bool BearingOilLevelEnablePullDown();

        static HamJet::Types::HJTypes::Gain BearingOilTemperatureInputGain();
        static bool BearingOilTemperaturePowerIs12V();
        static bool BearingOilTemperatureEnablePullUp();
        static bool BearingOilTemperatureEnablePullDown();

        static HamJet::Types::HJTypes::Gain BearingOilPressureInputGain();
        static bool BearingOilPressurePowerIs12V();
        static bool BearingOilPressureEnablePullUp();
        static bool BearingOilPressureEnablePullDown();

    private:

        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();
    };

}
// namespace AVX3
