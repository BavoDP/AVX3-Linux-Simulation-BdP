/// Class that helps the GUI to model yaw, surge and sway state (input/demand/feedback/output)
/// Gets the data we want for the ViewModel out of the System Model ThreeAxisControlSet Layout element.
///
/// @file   ThreeAxisControlSetModel.h
/// @date   05/02/18
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "HJTypes/Types.h"
// Defines

// Types

namespace AVX3 {

class ThreeAxisControlSetModel
{
public:
    /// Get the Yaw Input for the given input target from a Three Axis Control Set
    /// Automatically handles nullptr, unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetYawInput( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* pthreeAxisControlSet);

    /// Get the Surge Input for the given input target from a Three Axis Control Set
    /// Automatically handles nullptr, unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetSurgeInput( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* pthreeAxisControlSet);

    /// Get the Sway Input from a Three Axis Control Set
    /// Automatically handles nullptr, unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetSwayInput( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* pthreeAxisControlSet );
};
}
