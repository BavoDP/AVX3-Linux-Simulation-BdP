/// Class that helps the GUI to model steering, dual reverse and dual throttle state (input/demand/feedback/output)
/// Gets the data we want for the ViewModel out of the System Model StandardControlSet Layout element.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "GUI/StandardControlSetViewModel.h"
#include "HJTypes/Types.h"


// Types

namespace AVX3
{

class StandardControlSetModel
{
public:
    /// Get the Steering Input from a Standard Control Set
    /// Automatically handles nullptr, unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetSteeringInput( HamJet::Models::SystemModels::AVX3::StandardControlSet* pstandardControlSet );

    /// Get the Reverse Input for the given input target from a Standard Control Set
    /// Automatically handles nullptr, combined or unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetReverseInput( HamJet::Models::SystemModels::AVX3::StandardControlSet* pstandardControlSet,
        HamJet::Types::HJTypes::InputTarget target );

    /// Get the Throttle Input for the given input target from a Standard Control Set
    /// Automatically handles nullptr, combined or unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetThrottleInput( HamJet::Models::SystemModels::AVX3::StandardControlSet* pstandardControlSet,
        HamJet::Types::HJTypes::InputTarget target );

    /// Get the Lever Type for the Standard Control Set Reverse and Throttle Inputs.
    /// Defaults to Unknown for nullptr.
    ///
    static StandardControlSetViewModel::LeverType GetLeverType( HamJet::Models::SystemModels::AVX3::StandardControlSet* pstandardControlSet );

    /// Get the Mixed Lever orientation for the Standard Control Set.
    /// Defaults to Unknown for nullptr.
    ///
    static StandardControlSetViewModel::MixedLeverOrientation GetMixedLeverOrientation(
        HamJet::Models::SystemModels::AVX3::StandardControlSet* pstandardControlSet );

    /// Get the Combined Input for the given input target from a Standard Control Set
    /// Automatically handles nullptr, separate or unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetCombinedInput( HamJet::Models::SystemModels::AVX3::StandardControlSet* pstandardControlSet,
                                                                   HamJet::Types::HJTypes::InputTarget target );

private:

    static HamJet::Types::HJTypes::SignalBipolar GetInput( HamJet::Models::SystemModels::AVX3::StandardControlSet* pstandardControlSet,
                                                           HamJet::Types::HJTypes::InputTarget target,
                                                           HamJet::Types::HJTypes::ControlSurface surface );

};

}
// namespace AVX3