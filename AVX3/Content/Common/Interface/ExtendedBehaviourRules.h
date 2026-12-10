/// Rules determining whether to behave in a specific way.
/// Which messages are part of this set is node specific, but the criteria is common.
///

#pragma once

// Includes
#include "HJTypes/Types.h"


// Defines & Macros

// Types

namespace AVX3::ExtendedBehaviourRules
{

    /// Only send extended Advanced Control messages if we are Overridden and in an Advanced Controls Mode.
    ///
    constexpr bool ExtendedAdvancedControlMessagesShouldBeSent( bool isOverridden, HamJet::Types::HJTypes::ControlMode controlMode )
    {
        return ( ( isOverridden ) &&
                 ( ( controlMode == HamJet::Types::HJTypes::ControlMode::Velocity ) ||
                   ( controlMode == HamJet::Types::HJTypes::ControlMode::VirtualAnchor ) ||
                   ( controlMode == HamJet::Types::HJTypes::ControlMode::StationKeeping ) ||
                   ( controlMode == HamJet::Types::HJTypes::ControlMode::StabilisedHelm ) ||
                   ( controlMode == HamJet::Types::HJTypes::ControlMode::HeadingAndVelocity ) ||
                   ( controlMode == HamJet::Types::HJTypes::ControlMode::AdvancedControlExternal ) ) );
    }

    /// Only send extended Feedback messages if we are Overridden and in Advanced Control External Mode.
    ///
    constexpr bool ExtendedFeedbackMessagesShouldBeSent( bool isOverridden, HamJet::Types::HJTypes::ControlMode controlMode )
    {
        return ( ( isOverridden ) &&
                 ( controlMode == HamJet::Types::HJTypes::ControlMode::AdvancedControlExternal ) );
    }

}
// namespace AVX3::ExtendedBehaviourRules
