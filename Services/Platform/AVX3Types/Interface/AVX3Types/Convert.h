/// Conversion functions for converting between AVX3 Types.
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3Types/Types.h"


namespace HamJet {
namespace Types {
namespace AVX3Types {
namespace Convert
{
/// Conversion functions for converting between AVX3 Types.
///

    /// Translation from Node Type => Unit Type
    ///
    UnitType ToUnitType( NodeType nodeType );

    /// Translation from Node Type => App Type
    ///
    AppType ToAppType( NodeType nodeType );

    /// Translation from Unit + App Type => Node Type
    ///
    NodeType ToNodeType( UnitType unitType, AppType appType );

    /// Translation from App Type => Unit Type
    ///
    UnitType ToUnitType( AppType appType );

}
}
}
}
// namespace HamJet::Types::AVX3Types::Convert
