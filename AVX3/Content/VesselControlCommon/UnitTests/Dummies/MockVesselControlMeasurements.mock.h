/// Mock the variables for VesselControlMeasurements.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"
#include "VesselControlMeasurements.h"
#include "SystemModelManager.h"

namespace MockMeasurements
{
   extern HamJet::Types::HJTypes::ThrustLong JetThrustEnvelopeMeasurement[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines][3];

   extern HamJet::Types::HJTypes::PercentageShort AdvancedControlsIdleJackMeasurement;
}