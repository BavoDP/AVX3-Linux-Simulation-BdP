/// Manages the Measurements for the other classes in this Node.
///

#pragma once

// Includes
#include "Measurements.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/SystemConstraints.h"

#include "VesselControlMeasurements.h"


// Types
namespace AVX3
{
    class VCUControlMeasurements : public Measurements
    {
    public:
        // This is meant to just initialise the *class* - NOT to load any Measurements.
        static void Init();

        // Setup the Measurements class for the VCUControl
        static void Setup();

        /// Handle a request for the Jet Thrust Envelope.
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetThrustEnvelope)
        ///
        static bool HandleJetThrustEnvelopeRequest( const HamJet::Protocols::AVX3Protocol::JetThrustEnvelopeParameterPairs& fields,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a command to set the Jet Thrust Envelope.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetThrustEnvelope)
        ///
        static bool HandleJetThrustEnvelopeCommand( const HamJet::Protocols::AVX3Protocol::JetThrustEnvelopeParameterPairs& fields,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for a Vessel Thrust Allocation Envelope, given an allocation method.
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselThrustAllocationEnvelope)
        ///
        static bool HandleVesselThrustAllocationEnvelopeRequest( const HamJet::Protocols::AVX3Protocol::VesselThrustAllocationEnvelopeParameterPairs& fields,
                                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                 HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );


        /// Handle a request for the Three Axis Control Setup Throttle Measurements.
        ///
        /// @param sourceNetwork    The network on which the request was received
        /// @param sourceAddress    The source Address of the request
        /// @param ack              A reference to the acknowledgement message to be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNThreeAxisControlThrottleMeasurements)
        ///
        static bool HandleThreeAxisControlThrottleMeasurementsRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                       HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the Three Axis Control Setup Throttle Measurements.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNThreeAxisControlThrottleMeasurements)
        ///
        static bool HandleThreeAxisControlThrottleMeasurementsCommand( const HamJet::Protocols::AVX3Protocol::ThreeAxisControlThrottleMeasurementsParameterPairs& fields,
                                                                       HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for the Three Axis Control Setup Sway Measurements.
        ///
        /// @param sourceNetwork    The network on which the request was received
        /// @param sourceAddress    The source Address of the request
        /// @param ack              A reference to the acknowledgement message to be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNThreeAxisControlSwayMeasurements)
        ///
        static bool HandleThreeAxisControlSwayMeasurementsRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                   HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the Three Axis Control Setup Sway Measurements.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNThreeAxisControlSwayMeasurements)
        ///
        static bool HandleThreeAxisControlSwayMeasurementsCommand( const HamJet::Protocols::AVX3Protocol::ThreeAxisControlSwayMeasurementsParameterPairs& fields,
                                                                   HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for the Vessel Throttle Measurements.
        ///
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselThrottleMeasurements)
        ///
        static bool HandleVesselThrottleMeasurementsRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                             HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the Vessel Throttle Measurements.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselThrottleMeasurements)
        ///
        static bool HandleVesselThrottleMeasurementsCommand( const HamJet::Protocols::AVX3Protocol::VesselThrottleMeasurementsParameterPairs& fields,
                                                             HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        /// Private constructor as this class is only meant to be instantiated by itself.
        /// It is a Highlander that mimics a static class.
        VCUControlMeasurements() = default;
        virtual ~VCUControlMeasurements() = default;

        // Save these measurement into local members for use by VCUControlParameters
        static void ApplyMeasurements(const HamJet::Protocols::AVX3Protocol::JetThrustEnvelope& values);
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::ThreeAxisControlSwayMeasurements& values );
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::ThreeAxisControlThrottleMeasurements& values );
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::VesselThrottleMeasurements & values );

        // The VCUControl does Backup and Restore a bit differently - the Backup is just the Peers's actual Measurements
        // So the File IDs don't involve any of that 'Classifier' malarkey which distinguishes one instance from another...
        HamJet::Types::HJTypes::FileID GetFileID( uint32_t index ) const override;
        HamJet::Types::HJTypes::FileID LocalFileIDFrom( HamJet::Types::HJTypes::FileID backupFileID ) const override;

        void ResetMeasurements() override;
        bool LoadMeasurements() override;
        void PullUpdatedTrigger() const override { MeasurementsUpdated(); }
        // DO NOT Erase Measurements on change of position for VCUControl - VCUControl is only erased by change of Vessel Identifier...
        void OnChangeOfPositionDetected() override;
        // This may be the Leading VCUControl - and it can't Restore from itself...
        const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* FindBackupNodeNetworkInfo() const override;
        // The VCUControl is a Measurements Backup, so uses it's own copy as the Peer's Backup - so the Setup File is the main Measurements file...
        HamJet::Types::HJTypes::FileID BackupSetupFileID() const override { return SetupFileID; }
        // The VCUControl is a Measurements Backup, so the Peer's own copy will be our Backup...
        HamJet::Types::HJTypes::DirectoryID BackupDirectory() const override
        {
            return _StorageNVDirectoryID;
        }

    };

}
// namespace AVX3
