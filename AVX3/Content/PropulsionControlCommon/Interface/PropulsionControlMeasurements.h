/// Defines the Measurements Interface required by the Propulsion Control Common library.
///
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"
#include "HJFileSystem/File.h"


// Types
namespace AVX3
{
    class PropulsionControlMeasurements
    {
    public:

        // Fixed size table of 11 elements:
        static constexpr uint_fast8_t EngineSetupThrottleResponseMeasurementCount = 11;
        // Validate against the protocol so we don't need to second guess access bounds:
        static_assert( HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurements::JetShaftSpeedCapacity ==
                       EngineSetupThrottleResponseMeasurementCount );
        static_assert( HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurements::ThrottleOutputCapacity ==
                       EngineSetupThrottleResponseMeasurementCount );


        /// Primary Throttle Measurements
        static const HamJet::Types::HJTypes::ShaftSpeedThrottleDemandPair* PrimaryShaftSpeedThrottleResponse();
        static HamJet::Types::HJTypes::ShaftSpeedThrottleDemandPair PrimaryShaftSpeedThrottleResponse( uint_fast8_t instance );

        static HamJet::Types::HJTypes::GainBipolarHigh StaticCavitationProtectionCoefficientA();
        static HamJet::Types::HJTypes::GainBipolarHigh StaticCavitationProtectionCoefficientB();
        static HamJet::Types::HJTypes::RPM StaticCavitationProtectionCoefficientC();

        static const auto NVPrimaryThrottleFileID =
            HJ_FILEID_FROM_PGN_AND_QUALIFIER( HamJet::Protocols::AVX3Protocol::PGNEngineSetupThrottleResponseMeasurements,
                                              HamJet::Types::HJTypes::ThrottleSurface::Primary );

        /// Throttle Controller Measurements
        static HamJet::Types::HJTypes::RPM ThrottleControllerMaximumTotalContribution();
        static HamJet::Types::HJTypes::GainLow ThrottleControllerProportionalGain();
        static HamJet::Types::HJTypes::GainLow ThrottleControllerIntegralGain();
        static HamJet::Types::HJTypes::Gain ThrottleControllerAntiWindup();

        static constexpr auto NVThrottleControllerFileID =
            HJ_FILEID_FROM_PGN( HamJet::Protocols::AVX3Protocol::PGNEngineSetupThrottleControllerCoefficients );

        // PENDING: Default to JetModel when nothing exists? Yes - we would like to and this could be done in FS with the new static data as well
        // (e.g. by having both a Capture and a Default button).
        // Steering Mid-Point as a Measurement corrects for slight errors in Jet mounting (e.g. if it's not completely square with the transom)
        // Reverse Mid-Point as a Measurement corrects for real-world tolerances as the number comes from a jet model simulation.
        /// Jet Mid-Point Measurements
        static HamJet::Types::HJTypes::PercentageUnipolar SteeringMidPosition();
        static HamJet::Types::HJTypes::PercentageUnipolar ReverseMidPosition();

        static const auto NVSteeringAxisFileID =
            HJ_FILEID_FROM_PGN_AND_QUALIFIER( HamJet::Protocols::AVX3Protocol::PGNPropulsionLineSetupAxisMeasurements,
                                              HamJet::Types::HJTypes::JetAxis::Steering );
        static const auto NVReverseAxisFileID =
            HJ_FILEID_FROM_PGN_AND_QUALIFIER( HamJet::Protocols::AVX3Protocol::PGNPropulsionLineSetupAxisMeasurements,
                                              HamJet::Types::HJTypes::JetAxis::Reverse );

        static const auto NVStaticCavitationProtectionFileID =
            HJ_FILEID_FROM_PGN( HamJet::Protocols::AVX3Protocol::PGNStaticCavitationProtectionMeasurements );
    };

}
