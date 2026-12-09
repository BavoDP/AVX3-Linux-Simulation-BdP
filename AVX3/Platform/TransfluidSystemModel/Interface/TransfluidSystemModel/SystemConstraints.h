/// The constraints on a Transfluid Lever-controlled Hybrid System
///
#pragma once

#include <stdint.h>

namespace  HamJet::Models::System::Transfluid
{

class SystemConstraints
{
public:
    // NOTE: Hard-coded to Twin-Jet ONLY (PortOuter + StarboardOuter)
    // Could potentially be up to HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines, but currently only as many
    // as we actually need (matches HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumExternalHybridControlInterfaces)
    static constexpr uint32_t MaximumHybridPropulsionLines = 2;
    // 1 for Us and 1 for Them
    static constexpr uint32_t MaximumCommandStations = 2;

};

}
