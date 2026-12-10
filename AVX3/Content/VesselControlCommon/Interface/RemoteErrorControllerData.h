/// See the .cpp file for the definition of the Error Map.
/// All that's required in the header is the definition of the Error Controller Data Type.
///

#pragma once

#include "ErrorControllerData.h"
#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemTracking/RemoteFaultCache.h"

namespace AVX3
{
    using RemoteErrorControllerData = ErrorControllerData
        <HamJet::SystemAccess::AVX3::RemoteFaultCache,
        HamJet::Types::AVX3Types::RemoteErrorID,
        HamJet::Protocols::AVX3Protocol::RemoteErrorPage>;
}
