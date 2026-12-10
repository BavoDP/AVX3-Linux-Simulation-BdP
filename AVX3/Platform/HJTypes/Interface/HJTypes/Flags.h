#pragma once

#include "HamRTime/Collections/Flags.h"
#include "HJTypes/Types.h"

namespace HamJet::Types::HJTypes
{
    using ElectricMachineModeFlags = HamJet::RTE::Collections::Flags8<HamJet::Types::HJTypes::ElectricMachineMode>;

    using DPPriorityFlags = HamJet::RTE::Collections::Flags8<HamJet::Types::HJTypes::DirectPropulsionControlPriority>;
}
