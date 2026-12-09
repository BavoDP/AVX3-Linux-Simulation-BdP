/// Defines the Adjustments Interface required by the Vessel Control Common library.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"


// Types
namespace AVX3
{
    class VesselControlAdjustments
    {
    public:
        static ErrorNo Status();

        // Accessor methods for Adjustments - All values are guaranteed to be 'In Range' (or 'Is Valid' for Enum types).
        // Even tho' these are short (maybe one-line) functions, we still put them in the .cpp file
        // so that they can be mocked by Unit Tests (and we mock them mercilessly!).

        // This will automagically return the correct value WRT Night Vision Mode
        static HamJet::Types::HJTypes::IlluminationStep AreaIlluminationLevel( uint_fast8_t areaIndex );
        static HamJet::Types::HJTypes::Discrete NightVisionMode();
        static HamJet::Types::HJTypes::PercentageShort Gain();
        static HamJet::Types::HJTypes::PercentageShort VesselIdleThrottle();
        static HamJet::Types::HJTypes::PercentageShortBipolar VesselZeroSpeed();
        static HamJet::Types::HJTypes::PercentageShortBipolar VesselDeadAhead();
        static HamJet::Types::HJTypes::PercentageShort EngineSync();

        /// Attempt to Increment or Decrement the ThreeAxisGain Adjustment.
        /// This one is specifically public as it is done by MouseBoat Button Handling.
        ///
        static bool IncDecThreeAxisGain( HamJet::Types::HJTypes::IncDec change );


        /// Get the Idle Throttle Adjustment in terms of ABSOLUTE Throttle.
        /// Done as a "Percentage, Short" instead of Percentage for better matching to 3-Axis
        /// Control Parameter types.
        static HamJet::Types::HJTypes::PercentageShort IdleThrottleAdjustment();

        /// Get the Zero-Speed Adjustment in terms of ABSOLUTE Reverse Percentage.
        static HamJet::Types::HJTypes::PercentageBipolar ZeroSpeedAdjustment();

        /// Get the Dead-Ahead Adjustment in terms of ABSOLUTE Steering Percentage.
        static HamJet::Types::HJTypes::PercentageBipolar DeadAheadAdjustment();

        /// Get the Engine Sync Adjustment in terms of ABSOLUTE Throttle.
        static HamJet::Types::HJTypes::PercentageUnipolar EngineSyncAdjustment();

        /// Attempt to Increment or Decrement an Area Illumination Level Adjustment.
        /// This one is specifically public as it is done by Operator HMI Input Handling.
        /// It will automagically change the correct value WRT Night Vision Mode.
        ///
        static bool IncDecAreaIllumination( uint_fast8_t areaIndex, HamJet::Types::HJTypes::IncDec change );

    private:
        VesselControlAdjustments() = delete;
    };

}
// namespace AVX3
