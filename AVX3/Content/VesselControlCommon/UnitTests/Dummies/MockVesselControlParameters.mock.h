/// Mock the variables for VesselControlParameters.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"
#include "VesselControlParameters.h"
#include "SystemModelManager.h"

namespace MockParameters
{
   extern HamJet::Types::HJTypes::JetOffset JetOffsetsParam[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
   extern bool AdvancedControlsOnlyUseOuterPropulsionLinesParam;
}