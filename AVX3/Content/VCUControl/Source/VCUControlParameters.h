/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "HJThrustModels/JetThrustEnvelope.h"

#include "VesselControlParameters.h"

// Defines

// Types
namespace AVX3
{
    class VCUControlParameters
    {
    public:
        static void Init();

        /// Vessel Configuration

        /// Autopilot Parameters

        /// StandardControl Parameters

        /// ThreeAxisControl Parameters
        static HamJet::Types::HJTypes::PercentageShort InitialMaximumSwayThrottle();
        static HamJet::Types::HJTypes::PercentageShort InitialMaximumAheadThrottle();
        static HamJet::Types::HJTypes::PercentageShort InitialMaximumAsternThrottle();
        static HamJet::Types::HJTypes::PercentageShort InitialMaximumYawThrottle();
        static HamJet::Types::HJTypes::AngleDegrees InitialHelmCompensation();
        static HamJet::Types::HJTypes::PercentageShort InitialSidewaysAheadDemand();

        // This is an outright Throttle Percentage Limit (which can specify the upper limit of the allowable span)
        static HamJet::Types::HJTypes::PercentageShort InitialThreeAxisMaximumThrottle();

        /// HMI Parameters

        /// JetOffsets Parameters

        /// AdvancedControls Parameters

        /// Gearbox Configuration

        /// Engine Control Parameters

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

    };

}
