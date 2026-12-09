/// Manages the Measurements for the other classes in this Node.
///

#pragma once

// Includes
#include "Measurements.h"
#include "DataItem.h"
#include "HJFileSystem/File.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HamRTime/ErrorNo.h"

#include "JetControlMeasurements.h"

// Types
namespace AVX3
{
    class JCUControlMeasurements : public Measurements
    {
    public:
        // This is meant to just initialise the *class* - NOT to load any Measurements.
        static void Init();

        // Setup the Measurements class for this particular JCU Location and Function (if known)
        static void Setup( HamJet::Types::HJTypes::NodeNumber nodeNumber,
                           HamJet::Types::HJTypes::PropulsionLineLocation location = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown,
                           bool hasReverse = false, bool hasSteering = false );

        /// Save the given JetSetupAxisMeasurements
        static bool SaveJetSetupAxisMeasurements( HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements& values );


        /// Handle a request for the Jet Axis Set-up Data.
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgment message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgment.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetupAxisMeasurements)
        ///
        static bool HandleJetSetupAxisMeasurementsRequest( const HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurementsParameterPairs& fields,
                                                           HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                           HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a command to set the Jet Axis Set-up Data.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgment message that can be filled out by the function
        /// @return         whether or not to send the acknowledgment.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetupAxisMeasurements)
        ///
        static bool HandleJetSetupAxisMeasurementsCommand( const HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurementsParameterPairs& fields,
                                                           HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        /// Private constructor as this class is only meant to be instantiated by itself.
        /// It is a Highlander that mimics a static class.
        JCUControlMeasurements() = default;
        virtual ~JCUControlMeasurements() = default;

        HamJet::Types::HJTypes::FileID GetFileID( uint32_t index ) const override;

        void ResetMeasurements() override;
        bool LoadMeasurements() override;
        void PullUpdatedTrigger() const override { MeasurementsUpdated(); }
        bool SetupIsValid() const override;

        static bool LoadJetSetupAxisMeasurements( HamJet::Types::HJTypes::JetAxis jetAxis );
        static bool ApplyJetSetupAxisMeasurements( HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements values );

        // PENDING: CAP
        // For Edison only!
        const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* FindBackupNodeNetworkInfo() const override;

    };

}
