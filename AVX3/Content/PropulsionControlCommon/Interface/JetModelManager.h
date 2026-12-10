/// Manages the instantiation, configuration and operation of the JetModel to convert
/// between thrusts and steering, reverse and shaft speeds ... and back again.
///

#pragma once

// Includes
#include "JetMechanics.h"
#include "HJThrustModels/JetModel.h"
#include "HJTypes/Types.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/SystemModel.h"


// Types
namespace AVX3
{
    class JetModelManager
    {
    public:
        static constexpr uint8_t ThrottleTableCapacity = 11;

        /// Get whether the Jet Model Manager has been completely initialised and is ready to provide
        /// Thrust Vector Control
        ///
        static bool ThrustVectorControlMethodIsAvailable();

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// @attribute Handler(MeasurementsUpdated, Function)
        ///
        static void HandleMeasurementsUpdated();

        /// Converts vectored (azimuth/magnitude) force into steering, reverse and shaft speed.
        ///
        /// @param azimuth              angle of thrust, ranges +/- 180 (-180 astern, -90 port, 0 ahead, 90 starboard, 180 astern)
        /// @param magnitude            magnitude of thrust
        /// @param maxMagnitude         scale to the magnitude, reverts to the thrust envelope when not in range
        /// @param minimumShaftSpeed    desired minimum jet shaft speed
        /// @param steering             on return, the steering required to produce the requested X&Y thrusts,
        ///                             or PercentageBipolar.Error if unable to calculate the steering required
        /// @param reverse              on return, the reverse required to produce the requested X&Y thrusts
        ///                             or PercentageBipolar.Error if unable to calculate the reverse required
        /// @param shaftSpeed           on return, the jet shaft RPM required to produce the requested X&Y thrusts
        ///                             or RPM.Error if unable to calculate the RPM required
        ///
        static void PolarToSRT( HamJet::Types::HJTypes::AngleDegreesBipolar azimuth,
                                HamJet::Types::HJTypes::PercentageUnipolar magnitude,
                                HamJet::Types::HJTypes::ThrustLong maxMagnitude,
                                HamJet::Types::HJTypes::RPM minimumShaftSpeed,
                                HamJet::Types::HJTypes::PercentageBipolar& steering,
                                HamJet::Types::HJTypes::PercentageBipolar& reverse,
                                HamJet::Types::HJTypes::RPM& shaftSpeed );

        /// Converts vectored (X/Y) force into steering, reverse and shaft speed.
        ///
        /// @param x                    X thrust, scaled to the AheadMax/AsternMax values of the thrust envelope
        /// @param y                    Y thrust, scaled to the SwayMax value of the thrust envelope
        /// @param minimumShaftSpeed    desired minimum jet shaft speed
        /// @param steering             on return, the steering required to produce the requested X&Y thrusts,
        ///                             or PercentageBipolar.Error if unable to calculate the steering required
        /// @param reverse              on return, the reverse required to produce the requested X&Y thrusts
        ///                             or PercentageBipolar.Error if unable to calculate the reverse required
        /// @param shaftSpeed           on return, the jet shaft RPM required to produce the requested X&Y thrusts
        ///                             or RPM.Error if unable to calculate the RPM required
        ///
        static void CartesianToSRT( HamJet::Types::HJTypes::PercentageBipolar x,
                                    HamJet::Types::HJTypes::PercentageBipolar y,
                                    HamJet::Types::HJTypes::RPM minimumShaftSpeed,
                                    HamJet::Types::HJTypes::PercentageBipolar& steering,
                                    HamJet::Types::HJTypes::PercentageBipolar& reverse,
                                    HamJet::Types::HJTypes::RPM& shaftSpeed );

        /// Converts steering, reverse and shaft speed into vectored (azimuth/magnitude) force
        ///
        /// @param steering     steering, ranges +/-100% (-100% for full port, 0 dead ahead, +100% for full starboard)
        /// @param reverse      reverse, ranges +/- 100% (-100% for full reverse, 0 for the Bucket zero-speed setting, and +100% for full ahead)
        /// @param shaftSpeed   jet shaft speed
        /// @param azimuth      on return, the calculated angle of the thrust vector,
        ///                     or AngleDegreesBipolar.Error if unable to calculate the thrust vector
        /// @param magnitude    on return, the calculated magnitude of the thrust vector,
        ///                     or Signal.Error if unable to calculate the thrust vector
        /// @param maxMagnitude scale to the magnitude, reverts to the thrust envelope when not in range
        ///
        static void SRTToPolar( HamJet::Types::HJTypes::PercentageBipolar steering,
                                HamJet::Types::HJTypes::PercentageBipolar reverse,
                                HamJet::Types::HJTypes::RPM shaftSpeed,
                                HamJet::Types::HJTypes::AngleDegreesBipolar& azimuth,
                                HamJet::Types::HJTypes::Signal& magnitude,
                                HamJet::Types::HJTypes::ThrustLong maxMagnitude );

        /// Converts steering, reverse and shaft speed into vectored (X/Y) force
        ///
        /// @param steering     steering, ranges +/-100% (-100% for full port, 0 dead ahead, +100% for full starboard)
        /// @param reverse      reverse, ranges +/- 100% (-100% for full reverse, 0 for the Bucket zero-speed setting, and +100% for full ahead)
        /// @param shaftSpeed   jet shaft speed
        /// @param x            on return, the calculated X component of the thrust vector,
        ///                     or SignalBipolar.Error if unable to calculate the thrust vector
        /// @param y            on return, the calculated Y component of the thrust vector,
        ///                     or SignalBipolar.Error if unable to calculate the thrust vector
        ///
        static void SRTToCartesian( HamJet::Types::HJTypes::PercentageBipolar steering,
                                    HamJet::Types::HJTypes::PercentageBipolar reverse,
                                    HamJet::Types::HJTypes::RPM shaftSpeed,
                                    HamJet::Types::HJTypes::SignalBipolar& x,
                                    HamJet::Types::HJTypes::SignalBipolar& y );

        /// Use the Throttle Lookup to determine the correct Physical Throttle percent to provide the given shaft speed.
        /// May be done even without full Thrust Vector Control Method support, as long as the Throttle Calibration is present.
        ///
        static PhysicalThrottle ShaftRPMToEngineThrottle( JetShaftRPM shaftSpeed );

        /// Use the Throttle Lookup to estimate the RPM resulting from a given Physical Throttle percent.
        /// May be done even without full Thrust Vector Control Method support, as long as the Throttle Calibration is present.
        ///
        static JetShaftRPM EngineThrottleToShaftRPM( PhysicalThrottle throttle );

        /// Handle a request for the Jet Thrust Envelope
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        ///
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetThrustEnvelope)
        ///
        static bool HandleJetThrustEnvelopeRequest( const HamJet::Protocols::AVX3Protocol::JetThrustEnvelopeParameterPairs& fields,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        ///
        /// @attribute Handler(HeadingAndVelocityFeedbackUpdated, Function)
        ///
        static void HandleHeadingAndVelocityFeedbackUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    private:
        /// delete default constructors/destructor/assignment operator as this is a static class
        JetModelManager() = delete;
        JetModelManager( const JetModelManager& rhs ) = delete;
        JetModelManager& operator=( const JetModelManager& rhs ) = delete;
        ~JetModelManager() = delete;

        static void UpdateJetModel();

        static ErrorNo _jetModelStatus;
        static HamJet::Models::Control::JetModel  _jetModel;
        static HamJet::Models::Control::JetThrustEnvelope _envelope;
        using ThrottleLookup = HamJet::Data::Utilities::BidirectionalLookup< HamJet::Types::HJTypes::RPM,
                                                                             HamJet::Types::HJTypes::PercentageUnipolar,
                                                                             ThrottleTableCapacity>;
        static bool _throttleLookupIsRequired;
        static ThrottleLookup _throttleLookup;
        static float _vesselSpeed;
    };
}
