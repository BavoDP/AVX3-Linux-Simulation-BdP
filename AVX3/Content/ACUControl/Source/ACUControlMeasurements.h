/// Manages the Measurements for the other classes in this Node.
///

#pragma once

// Includes
#include "Measurements.h"
#include "DataItem.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types
namespace AVX3
{
    class ACUControlMeasurements : public Measurements
    {
    public:
        // This is meant to just initialise the *class* - NOT to load any Measurements.
        static void Init();

        // Setup the Measurements class for the ACUControl
        static void Setup();

        /// Vessel Thrust Allocation Envelopes (indexed by Control Allocation Method)
        static HamJet::Types::HJTypes::VesselThrustAllocationEnvelope VesselThrustAllocationEnvelope(
                                                                                HamJet::Types::HJTypes::ControlAllocationMethod allocationMethod );

        static HamJet::Types::HJTypes::VesselThrustAllocationEnvelope ControllerThrustAllocationEnvelope(
                                                                                HamJet::Types::HJTypes::ControlAllocationMethod allocationMethod );

        /// GPS Characteristics
        static const char* GPSSoftwareVersion();
        static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetX();
        static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetY();
        static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetZ();


        static HamJet::Types::HJTypes::TimeInterval LatitudeDelay();
        static HamJet::Types::HJTypes::TimeInterval LongitudeDelay();
        static HamJet::Types::HJTypes::TimeInterval RollDelay();
        static HamJet::Types::HJTypes::TimeInterval PitchDelay();
        static HamJet::Types::HJTypes::TimeInterval YawDelay();
        static HamJet::Types::HJTypes::TimeInterval RollVelocityDelay();
        static HamJet::Types::HJTypes::TimeInterval PitchVelocityDelay();
        static HamJet::Types::HJTypes::TimeInterval YawVelocityDelay();
        static HamJet::Types::HJTypes::TimeInterval NorthVelocityDelay();
        static HamJet::Types::HJTypes::TimeInterval EastVelocityDelay();


        static HamJet::Types::HJTypes::TimeInterval RollFilterTimeConstant();
        static HamJet::Types::HJTypes::TimeInterval PitchFilterTimeConstant();
        static HamJet::Types::HJTypes::TimeInterval RollVelocityFilterTimeConstant();
        static HamJet::Types::HJTypes::TimeInterval PitchVelocityFilterTimeConstant();
        static HamJet::Types::HJTypes::TimeInterval NorthVelocityFilterTimeConstant();
        static HamJet::Types::HJTypes::TimeInterval EastVelocityFilterTimeConstant();

        /// Vessel Velocity Maximums
        static HamJet::Types::HJTypes::Velocity MaximumSurgeAheadVelocity();
        static HamJet::Types::HJTypes::Velocity MaximumSurgeAsternVelocity();
        static HamJet::Types::HJTypes::Velocity MaximumSwayVelocity();
        static HamJet::Types::HJTypes::AngularVelocity MaximumYawVelocity();

        /// Axis Controller Coefficients
        static HamJet::Types::HJTypes::VesselAxisControlGains SurgeGains();
        static HamJet::Types::HJTypes::VesselAxisControlGains SwayGains();
        static HamJet::Types::HJTypes::VesselAxisControlGains YawGains();


        /// Handle a request for the GPS Characteristics
        ///
        /// @param sourceNetwork    The network on which the request was received
        /// @param sourceAddress    The source Address of the request
        /// @param ack              A reference to the acknowledgement message to be filled out by the function
        /// @return                 Whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNGPSCharacteristics)
        ///
        static bool HandleGPSCharacteristicsRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                     HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the GPS Characteristics Measurements
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNGPSCharacteristics)
        ///
        static bool HandleGPSCharacteristicsCommand( const HamJet::Protocols::AVX3Protocol::GPSCharacteristicsParameterPairs& fields,
                                                     HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for the Vessel Thrust Allocation Envelopes, given an allocation method.
        ///
        /// @param fields           reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselThrustAllocationEnvelope)
        ///
        static bool HandleVesselThrustAllocationEnvelopeRequest(
                                                        const HamJet::Protocols::AVX3Protocol::VesselThrustAllocationEnvelopeParameterPairs& fields,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a command to set the Vessel Thrust Allocation Envelopes
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselThrustAllocationEnvelope)
        ///
        static bool HandleVesselThrustAllocationEnvelopeCommand(
                                                        const HamJet::Protocols::AVX3Protocol::VesselThrustAllocationEnvelopeParameterPairs& fields,
                                                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for Vessel Kinematics Measurements
        ///
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        ///
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselKinematicsMeasurements)
        ///
        static bool HandleVesselKinematicsMeasurementsRequest(
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                        HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the Vessel Kinematics Measurements
        ///
        /// The command will override any parameters already loaded from the node-record, but
        /// the commanded parameters are only set "volatile", and will be set to
        /// the values stored in the node records after a power cycle of if a new node record is received.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        ///
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselKinematicsMeasurements)
        ///
        static bool HandleVesselKinematicsMeasurementsCommand(
                                                        const HamJet::Protocols::AVX3Protocol::VesselKinematicsMeasurementsParameterPairs& fields,
                                                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for the Maximum Velocity Measurements
        ///
        /// @param sourceNetwork    the source Network of the request
        /// @param sourceAddress    the source Address of the request
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMaximumVelocityMeasurements)
        ///
        static bool HandleMaximumVelocityMeasurementsRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                              HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the Maximum Velocity Measurements
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMaximumVelocityMeasurements)
        ///
        static bool HandleMaximumVelocityMeasurementsCommand(
                                                            const HamJet::Protocols::AVX3Protocol::MaximumVelocityMeasurementsParameterPairs& fields,
                                                            HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for a set of Axis Controller Coefficients, given a vessel axis.
        ///
        /// @param fields           reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAxisControllerCoefficients)
        ///
        static bool HandleAxisControllerCoefficientsRequest( const HamJet::Protocols::AVX3Protocol::AxisControllerCoefficientsParameterPairs& fields,
                                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                             HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a command to set a set of Axis Controller Coefficients, for a particular vessel axis
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAxisControllerCoefficients)
        ///
        static bool HandleAxisControllerCoefficientsCommand( const HamJet::Protocols::AVX3Protocol::AxisControllerCoefficientsParameterPairs& fields,
                                                             HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Returns true if all measurements required for advanced controls are stored permanently
        ///
        static bool AllAdvancedControlsMeasurementsPermanent();

        // Vessel Dynamics Time Constants Measurements
        static HamJet::Types::HJTypes::VesselAxisTimeIntervals VesselSetPointFilterTimeConstants();
        static HamJet::Types::HJTypes::VesselAxisTimeIntervals VesselVelocityFilterTimeConstants();
        static HamJet::Types::HJTypes::VesselAxisTimeIntervals ThreeAxisInputFilterTimeConstants();

    private:
        /// Private constructor as this class is only meant to be instantiated by itself.
        /// It is a Highlander that mimics a static class.
        ACUControlMeasurements() = default;
        virtual ~ACUControlMeasurements() = default;

        /// Local copy of the GPS Characteristics
        static DataItems<char, HamJet::Protocols::AVX3Protocol::GPSCharacteristics::SoftwareVersionCapacity> _gpsSoftwareVersion;
        static bool _gpsSoftwareVersionIsPermanent;

        /// Local copy of Vessel Thrust Allocation Envelopes
        static DataItems<HamJet::Types::HJTypes::VesselThrustAllocationEnvelope,
                         (uint8_t)HamJet::Types::HJTypes::ControlAllocationMethod::Count> _vesselThrustAllocationEnvelopes;
        // Indexes should be parallel to the Thrust Allocation Envelopes' indexes
        static bool _vesselThrustAllocationEnvelopesArePermanent[(uint8_t)HamJet::Types::HJTypes::ControlAllocationMethod::Count];

        /// Local copy of the Vessel Kinematics Measurements
        static DataItem<HamJet::Types::HJTypes::LengthBipolar> _gpsAntennaOffsetX;
        static DataItem<HamJet::Types::HJTypes::LengthBipolar> _gpsAntennaOffsetY;
        static DataItem<HamJet::Types::HJTypes::LengthBipolar> _gpsAntennaOffsetZ;

        static DataItem<HamJet::Types::HJTypes::TimeInterval> _latitudeDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _longitudeDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _rollDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _pitchDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _yawDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _rollVelocityDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _pitchVelocityDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _yawVelocityDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _northVelocityDelay;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _eastVelocityDelay;

        static DataItem<HamJet::Types::HJTypes::TimeInterval> _rollFilterTimeConstant;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _pitchFilterTimeConstant;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _rollVelocityFilterTimeConstant;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _pitchVelocityFilterTimeConstant;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _northVelocityFilterTimeConstant;
        static DataItem<HamJet::Types::HJTypes::TimeInterval> _eastVelocityFilterTimeConstant;
        static bool _vesselKinematicsMeasurementsArePermanent;

        // Local copy of Vessel Dynamics Time Constants
        static DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> _vesselSetPointFilterTimeConstants;
        static DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> _vesselVelocityFilterTimeConstants;
        static DataItem<HamJet::Types::HJTypes::VesselAxisTimeIntervals> _threeAxisInputFilterTimeConstants;

        /// Local Copy of Vessel Velocity Maximums
        static DataItem<HamJet::Types::HJTypes::Velocity> _maximumSurgeAheadVelocity;
        static DataItem<HamJet::Types::HJTypes::Velocity> _maximumSurgeAsternVelocity;
        static DataItem<HamJet::Types::HJTypes::Velocity> _maximumSwayVelocity;
        static DataItem<HamJet::Types::HJTypes::AngularVelocity> _maximumYawVelocity;
        static bool _velocityMeasurementsArePermanent;

        /// Local Copy of Axis Controller Coefficients
        static DataItem<HamJet::Types::HJTypes::VesselAxisControlGains> _surgeGains;
        static DataItem<HamJet::Types::HJTypes::VesselAxisControlGains> _swayGains;
        static DataItem<HamJet::Types::HJTypes::VesselAxisControlGains> _yawGains;
        static bool _surgeCoefficientsArePermanent;
        static bool _swayCoefficientsArePermanent;
        static bool _yawCoefficientsArePermanent;

        // Save these measurement into local members for use by ACUControlParameters
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::GPSCharacteristics& values );
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::VesselThrustAllocationEnvelope& values );
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::VesselKinematicsMeasurements & values );
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::MaximumVelocityMeasurements& values );
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::AxisControllerCoefficients& values );

        HamJet::Types::HJTypes::FileID GetFileID( uint32_t index ) const override;

        void ResetMeasurements() override;
        bool LoadMeasurements() override;
        void PullUpdatedTrigger() const override { MeasurementsUpdated(); }
    };

}
