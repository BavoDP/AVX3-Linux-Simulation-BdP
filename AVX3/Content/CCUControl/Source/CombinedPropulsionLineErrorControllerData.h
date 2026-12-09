/// See the .cpp file for the definition of the Error Map.
/// All that's required in the header is the definition of the Error Controller Data Type.
///

#pragma once

#include "ErrorControllerData.h"
#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemTracking/CombinedPropulsionLineFaultCache.h"

namespace AVX3
{
    using CombinedPropulsionLineErrorControllerData = ErrorControllerData
        <HamJet::SystemAccess::AVX3::CombinedPropulsionLineFaultCache,
        HamJet::Types::AVX3Types::PropulsionLineErrorID,
        HamJet::Protocols::AVX3Protocol::PropulsionLineErrorPage>;
}
