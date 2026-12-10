/// Diagnostics Request functions for VDRIUExternalInterface.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsGen.py
/// XML Model:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/Diagnostics.h.tmpl -o Source/Generated/VDRIUExternalInterfaceDiagnostics.h ../..//Platform/AVX3DiagnosticsDefinition/VDRIUExternalInterfaceDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/ACUacDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/CommonDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/SourceDiagnostics.xml
///
/// $generated
///

#pragma once

// Includes
#include <stdint.h>

#include "NMEA2000Protocol/Protocol.h"
#include "HJProtocol/Protocol.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/SystemModel.h"

// Defines & Macros

// Types

namespace AVX3
{
/// Diagnostics Request functions for VDRIUExternalInterface.
///
class VDRIUExternalInterfaceDiagnostics
{
public:

    /// Set System Model
    ///
    static void SetSystemModel( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );





    /// Handle a request for ANY Value Diagnostic.
    ///
    /// @param fields           const reference to the Parameter Pairs defining the request
    /// @param sourceNetwork    the network on which the request was received
    /// @param sourceAddress    the address from which the request was received
    /// @param ack              acknowledgement message that can be filled out by the function
    ///
    /// @return                 whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(ComplexRequest, HamJet::Protocols::HJProtocol::PGNumber::PGNValueDiagnostic)
    ///
    static bool HandleValueDiagnosticRequest( const HamJet::Protocols::HJProtocol::ValueDiagnosticParameterPairs& fields,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                              HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Handle a request for ANY Level Diagnostic.
    ///
    /// @param fields           const reference to the Parameter Pairs defining the request
    /// @param sourceNetwork    the network on which the request was received
    /// @param sourceAddress    the address from which the request was received
    /// @param ack              acknowledgement message that can be filled out by the function
    ///
    /// @return                 whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(ComplexRequest, HamJet::Protocols::HJProtocol::PGNumber::PGNLevelDiagnostic)
    ///
    static bool HandleLevelDiagnosticRequest( const HamJet::Protocols::HJProtocol::LevelDiagnosticParameterPairs& fields,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                              HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Handle a request for ANY Level Diagnostic Range.
    ///
    /// @param fields           const reference to the Parameter Pairs defining the request
    /// @param sourceNetwork    the network on which the request was received
    /// @param sourceAddress    the address from which the request was received
    /// @param ack              acknowledgement message that can be filled out by the function
    ///
    /// @return                 whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(ComplexRequest, HamJet::Protocols::HJProtocol::PGNumber::PGNLevelDiagnosticRange)
    ///
    static bool HandleLevelDiagnosticRangeRequest( const HamJet::Protocols::HJProtocol::LevelDiagnosticRangeParameterPairs& fields,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                   HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Handle a request for ANY Text Diagnostic.
    ///
    /// @param fields           const reference to the Parameter Pairs defining the request
    /// @param sourceNetwork    the network on which the request was received
    /// @param sourceAddress    the address from which the request was received
    /// @param ack              acknowledgement message that can be filled out by the function
    ///
    /// @return                 whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(ComplexRequest, HamJet::Protocols::HJProtocol::PGNumber::PGNTextDiagnostic)
    ///
    static bool HandleTextDiagnosticRequest( const HamJet::Protocols::HJProtocol::TextDiagnosticParameterPairs& fields,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                             HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Handle a request for ANY Source Diagnostic.
    ///
    /// @param fields           const reference to the Parameter Pairs defining the request
    /// @param sourceNetwork    the network on which the request was received
    /// @param sourceAddress    the address from which the request was received
    /// @param ack              acknowledgement message that can be filled out by the function
    ///
    /// @return                 whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSourceDiagnostic)
    ///
    static bool HandleSourceDiagnosticRequest( const HamJet::Protocols::AVX3Protocol::SourceDiagnosticParameterPairs& fields,
                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                               HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

private:
    /// Private constructor as this is a static class
    VDRIUExternalInterfaceDiagnostics() = delete;
    ~VDRIUExternalInterfaceDiagnostics() = delete;

    static bool IsAVX3SourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode );

    static bool IsExternalElectricalSystemSourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode );

    static bool IsXCPESourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode );

    static HamJet::Models::SystemModels::AVX3::SystemModel* _psystemModel;
};

}
// namespace AVX3


// Global Data

// Functions
