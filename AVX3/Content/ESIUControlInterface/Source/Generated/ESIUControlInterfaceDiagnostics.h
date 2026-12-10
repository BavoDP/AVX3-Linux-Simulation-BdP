/// Diagnostics Request functions for ESIUControlInterface.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsGen.py
/// XML Model:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/Diagnostics.h.tmpl -o Source/Generated/ESIUControlInterfaceDiagnostics.h ../..//Platform/AVX3DiagnosticsDefinition/ESIUControlInterfaceDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/EIUethDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/CommonDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/SourceDiagnostics.xml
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
#include "DanfossECSModel/DanfossECSModel.h"
#include "CorvusESSModel/CorvusESSModel.h"
#include "HJECSModel/ClientSide.h"
#include "XCPElectricalSystemModel.h"

// Defines & Macros

// Types

namespace AVX3
{
/// Diagnostics Request functions for ESIUControlInterface.
///
class ESIUControlInterfaceDiagnostics
{
public:

    /// Set System Model
    ///
    static void SetSystemModel( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

    /// Set Danfoss ECS Model
    ///
    static void SetDanfossECSModel( HamJet::Models::System::DanfossECS::DanfossECSModel& model );
    static void ClearDanfossECSModel() { _pdanfossECSModel = nullptr; }

    /// Set Corvus ESS Model
    ///
    static void SetCorvusESSModel( HamJet::Models::System::CorvusESS::CorvusESSModel& model );
    static void ClearCorvusESSModel() { _pcorvusESSModel = nullptr; }

    /// Set HJ ECS Model
    ///
    static void SetHJECSModel( HamJet::Models::System::HJECS::Client::HJECSModel& model );
    static void ClearHJECSModel() { _phJECSModel = nullptr; }

    /// Set XCP Electrical System Model
    ///
    static void SetXCPElectricalSystemModel( XCPElectricalSystemModel::ElectricalSystemModel& model );
    static void ClearXCPElectricalSystemModel() { _pxcpElectricalSystemModel = nullptr; }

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
    ESIUControlInterfaceDiagnostics() = delete;
    ~ESIUControlInterfaceDiagnostics() = delete;

    static bool IsAVX3SourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode );

    static bool IsExternalElectricalSystemSourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode );

    static bool IsXCPESourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode );

    static HamJet::Models::SystemModels::AVX3::SystemModel* _psystemModel;
    static HamJet::Models::System::DanfossECS::DanfossECSModel* _pdanfossECSModel;
    static HamJet::Models::System::CorvusESS::CorvusESSModel* _pcorvusESSModel;
    static HamJet::Models::System::HJECS::Client::HJECSModel* _phJECSModel;
    static XCPElectricalSystemModel::ElectricalSystemModel* _pxcpElectricalSystemModel;
};

}
// namespace AVX3


// Global Data

// Functions
