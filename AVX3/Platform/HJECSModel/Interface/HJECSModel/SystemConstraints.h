/// The constraints on an HJ ECS Model
///
#pragma once

#include <stdint.h>

namespace HamJet::Models::System::HJECS::SystemConstraints
{
    // Currently only 1 Electrical System per Model:
    constexpr uint32_t MaximumElectricalSystems = 1;
    // Currently only 1 Controller per Electrical System:
    constexpr uint32_t MaximumControllersPerElectricalSystem = 1;
}

