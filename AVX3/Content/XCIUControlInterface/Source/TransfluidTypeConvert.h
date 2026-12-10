/// Converts HJ Types into Transfluid Types, and vice versa.
///

#pragma once

// Includes
// ALWAYS #include Types before 'Convert' (or anything that might #include 'Convert').
// We include ALL Types that might be in play - even if we don't currently need them. This is to avoid getting caught out later...
// See #8246(http://hamctl/trac/ticket/8246) and HLDM:761
#include "TransfluidTypes/Types.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Geometry.h"


// Defines

// Types

namespace AVX3
{

// Numeric Type conversions => TransfluidType

// So far conversions are able to use Convert::TypeTo (the one that allows for no 'Error' value), however in future some may require a specific
// implementation due to differences in units and conventions between HJTypes and TransfluidTypes. If that happens, look at 'XCPTypeConvert.h'
// for inspiration.
// NOTE that this handling is not exhaustive, it only covers current use cases.
// Whenever using this function with new types it should be checked for completeness.
template<typename TransfluidT, typename FromT>
constexpr TransfluidT ToNumericTransfluidType( FromT other )
{
    using namespace HamJet::Types;
    using namespace HamJet::Data::Utilities;

    // Start with the Type Default...
    TransfluidT result;
    // No special handling performed, just use the basic conversion function - but with "Clamp-To-Range" AND the one that allows for no 'Error' value.
    (void)Convert::TypeTo<TransfluidT, FromT>( other, result );
    return result;
}


// Numeric Type conversions => Non-TransfluidTypes

// Same comments as for ToNumericTransfluidType apply... the key point being:
// "Whenever using this function with new types it should be checked for completeness."
template<typename ToT, typename TransfluidT>
constexpr ToT ToNumericNonTransfluidType( TransfluidT other )
{
    using namespace HamJet::Types;
    using namespace HamJet::Data::Utilities;

    // No special handling performed, just use the basic conversion function - but with "Clamp-To-Range".
    // This ensures that an in-range input will always result in an in-range output.
    return Convert::TypeTo<ToT, TransfluidT>( other );
}


// Enum Type conversions => TransfluidTypes

HamJet::Types::TransfluidTypes::DriveMode ToDriveMode( HamJet::Types::AVX3Types::VesselPowerMode value );


// Enum Type conversions => Non-TransfluidTypes

HamJet::Types::AVX3Types::PropulsionLinePowerMode ToPropulsionLinePowerMode( HamJet::Types::TransfluidTypes::DriveMode value );
HamJet::Types::HJTypes::GearboxState ToGearboxState( HamJet::Types::TransfluidTypes::GearState gear );

}
// namespace AVX3
