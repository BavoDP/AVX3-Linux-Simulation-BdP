#pragma once

#include "HJTypes/Types.h"
#include "AVx3Types/Types.h"

namespace AVX3
{
    namespace ElectricalSystemSourceIdentifiers
    {
        // Modbus Sources in the electrical system models are identified by a 16-bit Source Identifier,
        // which is a combination of a sub-section and a field number.

        // When making a Source Diagnostic request for a Modbus Source, the requester forms the Diagnostic Code
        // by adding the field number of the register (from the binding/layout struct) to
        // FirstElectricalSystemDiagnostic, and encodes the Model, System Function and Sub-Section into the Instance Code.

        // When handling a diagnostic response, the node app subtracts FirstDiagnositcCode from the
        // DiagnosticCode to determine the field number, and combines this with the sub-section from the Instance Code
        // to determine the Source Identifier. Requester's don't need to know how we encode Source Identifiers here -
        // that is purely an implementation detail of the node app.

        // Create a Source Identifier from a sub-section and field number.
        uint16_t Identifier( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionSubSection subSection, uint16_t field );

        // Create Source Identifier from a a sub-section and a requested Diagnostic Code.
        uint16_t Identifier( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionSubSection subSection,
                             HamJet::Types::AVX3Types::DiagnosticCode requestedDiagnosticCode );
    }
}

