/// See the .cpp file for the definition of the Error Map.
/// All that's required in the header is the definition of the Error Controller Data Type.
///

#pragma once

#include "ErrorControllerData.h"
#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemTracking/PropulsionLineFaultCache.h"

namespace AVX3
{
    using PropulsionLineErrorControllerData = ErrorControllerData
        <HamJet::SystemAccess::AVX3::PropulsionLineFaultCache,
        HamJet::Types::AVX3Types::PropulsionLineErrorID,
        HamJet::Protocols::AVX3Protocol::PropulsionLineErrorPage>;
}
