#include "ElectricalSystemSourceIdentifiers.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;

namespace
{
    constexpr auto FirstDiagnosticCode = static_cast<uint16_t>( DiagnosticCode::FirstElectricalSystemDiagnosticCode );
    constexpr auto LastDiagnosticCode = static_cast<uint16_t>( DiagnosticCode::LastElectricalSystemDiagnosticCode );
}

uint16_t ElectricalSystemSourceIdentifiers::Identifier( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionSubSection subSection, uint16_t field )
{

    constexpr uint32_t FieldMask = 0x01FF;
    constexpr uint32_t SubSectionMask = 0x0E00;

    constexpr uint16_t fieldRange = LastDiagnosticCode - FirstDiagnosticCode;

    // The scheme used below would generate 0 as a valid identifier, but DiagnsticCode::None == 0,
    // so we add one to the field number to avoid this.
    static_assert( EXTRACT_FROM_FLAG( 0xFFFF, FieldMask ) >=
                   fieldRange + 1,
                   "The maximum field range allowed by the Diagnostic Code exceeds the number of bits available in the FieldMask" );

    // Make sure we're within the allowed range.
    if ( field < fieldRange )
    {
        // We generate the diagnostic codes automatically using the field enum and the sub-section. This must match the codes generated
        // in FST, which should use the same method.
        return SHIFT_AND_MASK( static_cast<uint16_t>( subSection ), static_cast<uint16_t>( SubSectionMask ) ) |
               SHIFT_AND_MASK( static_cast<uint16_t>( field + 1 ), static_cast<uint16_t>( FieldMask ) );
    }

    return static_cast<uint16_t>( DiagnosticCode::Invalid );
}

// Create a source identifier from a a sub-section and a requested Diagnostic Code
uint16_t ElectricalSystemSourceIdentifiers::Identifier( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionSubSection subSection,
                                                        DiagnosticCode requestedDiagnosticCode )
{
    return Identifier( subSection, static_cast<uint16_t>( requestedDiagnosticCode ) - FirstDiagnosticCode );
}