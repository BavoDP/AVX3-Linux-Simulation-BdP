/// The constraints on a Coruvs ESS System
/// PENDING IPA - Only includes the BSC for now - more to add if needed
/// PENDING FBA - Add DanfossECSSystemContraintsExceeded fault
///
#pragma once

#include <stdint.h>

namespace HamJet {
namespace Models {
namespace System {
namespace CorvusESS
{

class SystemConstraints
{
public:
    static constexpr uint32_t MaximumBatterySystemControllers = 12;

    static constexpr uint32_t MaximumBatteryStringGroups = 12;
    static constexpr uint32_t MaximumBatteryStringsPerGroup = 2;
    static constexpr uint32_t MaximumBatteryStacks = 12;
    static constexpr uint32_t MaximumBatteryStacksPerGroup = 1;
    // PENDING: Currently we only support a 1:1 relationship between Battery Stacks and String Groups.
    // The Corvus system however supports N:M relationships: a Battery String Group can be spread over multiple Stacks,
    // but also a single Battery Stack can contain multiple String Groups.
    // Corvus also supports N:M relationships between Strings and Stacks too: Where a String Group is spread over multiple Stacks,
    // each String in that Group could also be spread over multiple Stacks, and/or each Stack could contain Modules for multiple Strings.
    // However this is not currently captured in our model, which focuses on the String Group (Battery System Controller) to Stack relationship only.
    // We don't currently have a need to identify which Stack an individual String is contained in.
    // We can write code in anticipation of supporting spreading a Battery String Group over multiple Stacks easily,
    // by using MaximumBatteryStacksPerGroup above.
    // However writing code in anticipation of supporting having a single Battery Stack containing multiple String Groups
    // as well is harder to do correctly: It would mean needing to aggregate multiple sources of the same Stack data.
    // We have chosen not to do this just yet, so this SystemConstraint can be checked instead, in places where this assumption is relied upon.
    static constexpr uint32_t MaximumBatteryStringGroupsPerStack = 1;
    // Maximum number of battery strings in the energy storage system.
    static constexpr uint32_t MaximumBatteryStrings = 12;
};

}
}
}
}

