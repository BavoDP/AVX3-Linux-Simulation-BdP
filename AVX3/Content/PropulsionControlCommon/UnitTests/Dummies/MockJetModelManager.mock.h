/// Just enough to get a Throttle Calibration into the JetModelManager
///

#pragma once

#include "JetModelManager.h"

namespace MockJetModelManager
{
    static constexpr auto Capacity = AVX3::JetModelManager::ThrottleTableCapacity;
    void InitialiseThrottleLookup( const HamJet::RTE::Utilities::Point2D( &points )[Capacity] );
}
