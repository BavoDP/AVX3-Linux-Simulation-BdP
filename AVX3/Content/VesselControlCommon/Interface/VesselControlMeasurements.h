/// Defines the Measurements Interface required by the Vessel Control Common library.
///

#pragma once

// Includes
#include "HJTypes/Types.h"


// Types
namespace AVX3
{

    class VesselControlMeasurements
    {
    public:
        // Accessor methods for Jet Thrust Envelopes (indexed by Propulsion-Line location)
        static HamJet::Types::HJTypes::ThrustLong JetThrustEnvelopeAheadMax( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Types::HJTypes::ThrustLong JetThrustEnvelopeAsternMax( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Types::HJTypes::ThrustLong JetThrustEnvelopeSwayMax( HamJet::Types::HJTypes::PropulsionLineLocation location );

        // Accessor methods for Three Axis Control Setup Measurements
        static HamJet::Types::HJTypes::PercentageShort MaximumSwayThrottle();
        static HamJet::Types::HJTypes::PercentageShort MaximumAheadThrottle();
        static HamJet::Types::HJTypes::PercentageShort MaximumAsternThrottle();
        static HamJet::Types::HJTypes::PercentageShort MaximumYawThrottle();
        static HamJet::Types::HJTypes::PercentageShort ThreeAxisMaximumThrottle();
        static HamJet::Types::HJTypes::AngleDegrees SwayHeadingCompensation();
        static HamJet::Types::HJTypes::PercentageShort SwaySurgeCompensation();

        // Accessor methods for Advanced Control Measurements
        static HamJet::Types::HJTypes::PercentageShort AdvancedControlsIdleThrottleJack();

    private:
        VesselControlMeasurements() = delete;
    };

}
// namespace AVX3
