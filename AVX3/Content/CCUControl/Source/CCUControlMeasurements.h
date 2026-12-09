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
#include "VesselControlMeasurements.h"
#include "PropulsionControlMeasurements.h"


// Types
namespace AVX3
{
class CCUControlMeasurements : public Measurements
{
public:
    // This is meant to just initialise the *class* - NOT to load any Measurements.
    static void Init();

    // Setup the Measurements class for this particular CCU Location (if known)
    static void Setup( HamJet::Types::HJTypes::NodeNumber nodeNumber,
                       HamJet::Types::HJTypes::PropulsionLineLocation location = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown );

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
    static bool HandleThreeAxisControlThrottleMeasurementsCommand(
                                                  const HamJet::Protocols::AVX3Protocol::ThreeAxisControlThrottleMeasurementsParameterPairs& fields,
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
    static bool HandleThreeAxisControlSwayMeasurementsCommand(
                                                  const HamJet::Protocols::AVX3Protocol::ThreeAxisControlSwayMeasurementsParameterPairs& fields,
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
    static bool HandleEngineSetupThrottleResponseRequest( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs& fields,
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
    static bool HandleEngineSetupThrottleResponseCommand( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs& fields,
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

    /// Handle a request for the Static Cavitation Protection Data.
    ///
    /// @param sourceNetwork    the network on which the request was received
    /// @param sourceAddress    the address from which the request was received
    /// @param ack              acknowledgement message that can be filled out by the function
    /// @return                 whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNStaticCavitationProtectionMeasurements)
    ///
    static bool HandleStaticCavitationProtectionRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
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

    /// Handle a request for the Propulsion-Line Axis Set-up Data.
    ///
    /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineSetupAxisMeasurements)
    ///
    static bool HandlePropulsionLineSetupAxisRequest( const HamJet::Protocols::AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs& fields,
                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                      HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Handle a command to set Propulsion-Line Axis Set-up Data.
    ///
    /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineSetupAxisMeasurements)
    ///
    static bool HandlePropulsionLineSetupAxisCommand( const HamJet::Protocols::AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs& fields,
                                                      HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Save the given JetSetupAxisMeasurements
    /// Needs to be public for access from JetControlMeasurements
    static bool SaveJetSetupAxisMeasurements( const HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements& values );

private:
    /// Private constructor as this class is only meant to be instantiated by itself.
    /// It is a Highlander that mimics a static class.
    CCUControlMeasurements() = default;
    virtual ~CCUControlMeasurements() = default;

    // Save these measurement into local members for use by CCUControlParameters
    static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::ThreeAxisControlSwayMeasurements& values );
    static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::ThreeAxisControlThrottleMeasurements& values );
    static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::JetThrustEnvelope& values );
    static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::VesselThrottleMeasurements & values );
    static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::PropulsionLineSetupAxisMeasurements& values );
    static bool ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements& values );
    static bool ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurements& values );
    static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::EngineSetupThrottleControllerCoefficients& values );
    static void ApplyMeasurements( const HamJet::Protocols::AVX3Protocol::StaticCavitationProtectionMeasurements& values );

    HamJet::Types::HJTypes::FileID GetFileID( uint32_t index ) const override;

    void ResetMeasurements() override;
    bool LoadMeasurements() override;
    void PullUpdatedTrigger() const override { MeasurementsUpdated(); }
    // DO NOT Erase Measurements on change of position for CCUControl - CCUControl is only erased by change of Vessel Identifier...
    void OnChangeOfPositionDetected() override;
    // This may be the Leading CCUControl - and it can't Restore from itself...
    const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* FindBackupNodeNetworkInfo() const override;
    bool SetupIsValid() const override;

    static bool LoadThreeAxisControlThrottleMeasurements();
    static bool LoadThreeAxisControlSwayMeasurements();
    static bool LoadVesselThrottleMeasurements();
    static bool LoadThrustEnvelope();
    static bool LoadPropulsionLineMeasurements();
    static bool LoadJetSetupAxisMeasurements( HamJet::Types::HJTypes::JetAxis jetAxis );

};

}
