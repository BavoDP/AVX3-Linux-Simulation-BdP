/// Manages the Measurements for the other classes in this Node.
///
///

#pragma once

// Includes
#include "Measurements.h"
#include "DataItem.h"
#include "HJFileSystem/File.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"


// Types
namespace AVX3
{
    class PCUPropulsionLineMeasurements : public Measurements
    {
    public:
        // This is meant to just initialise the *class* - NOT to load any Measurements.
        static void Init();

        // Set-up the Measurements class for this particular PCU Location (if known)
        static void SetUp( HamJet::Types::HJTypes::PropulsionLineLocation location = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown );

        /// Handle a request for the Throttle Surface Set-up Data.
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNEngineSetupThrottleResponseMeasurements)
        ///
        static bool HandleEngineSetupThrottleResponseRequest(
                                                const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs& fields,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a command to set the Throttle Surface Set-up Data.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNEngineSetupThrottleResponseMeasurements)
        ///
        static bool HandleEngineSetupThrottleResponseCommand(
                                                const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs& fields,
                                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for the Static Cavitation Protection Data.
        ///
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNStaticCavitationProtectionMeasurements)
        ///
        static bool HandleStaticCavitationProtectionRequest(
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the Static Cavitation Protection Data.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNStaticCavitationProtectionMeasurements)
        ///
        static bool HandleStaticCavitationProtectionCommand(
                                                const HamJet::Protocols::AVX3Protocol::StaticCavitationProtectionMeasurementsParameterPairs& fields,
                                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for the Throttle Controller Coefficients.
        /// Just a plain request as we don't filter on any fields.
        ///
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNEngineSetupThrottleControllerCoefficients)
        ///
        static bool HandleEngineSetupThrottleControllerCoefficientsRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the Throttle Surface Set-up Data.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNEngineSetupThrottleControllerCoefficients)
        ///
        static bool HandleEngineSetupThrottleControllerCoefficientsCommand(
            const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleControllerCoefficientsParameterPairs& fields,
            HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a request for the Propulsion-Line Axis Set-up Data.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineSetupAxisMeasurements)
        ///
        static bool HandlePropulsionLineSetupAxisRequest(
                                                const HamJet::Protocols::AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs& fields,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a command to set Propulsion-Line Axis Set-up Data.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineSetupAxisMeasurements)
        ///
        static bool HandlePropulsionLineSetupAxisCommand(
                                                const HamJet::Protocols::AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs& fields,
                                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        /// Private constructor as this class is only meant to be instantiated by itself.
        /// It is a Highlander that mimics a static class.
        PCUPropulsionLineMeasurements() = default;
        virtual ~PCUPropulsionLineMeasurements() = default;

        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurements& values );
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::PropulsionLineSetupAxisMeasurements& values );
        static void ApplyMeasurements( HamJet::Protocols::AVX3Protocol::StaticCavitationProtectionMeasurements values );
        static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleControllerCoefficients&  values );

        HamJet::Types::HJTypes::FileID GetFileID( uint32_t index ) const override;

        void ResetMeasurements() override;
        bool LoadMeasurements() override;
        void PullUpdatedTrigger() const override { MeasurementsUpdated(); }
        bool SetupIsValid() const override;

    };

}
