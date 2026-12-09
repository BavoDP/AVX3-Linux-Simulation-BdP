/// Class that helps the GUI to model steering, dual reverse and dual throttle state (input/demand/feedback/output) from a Targeted Control Set.
/// Gets the data we want for the ViewModel out of the System Model TargetedControlSet Layout element (makes it look much like a Standard Control Set).
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/TargetedControlSet.h"
#include "GUI/StandardControlSetViewModel.h"
#include "HJTypes/Types.h"


// Types

namespace AVX3
{

class TargetedControlSetModel
{
public:
    /// Get the OVERALL Steering Input Signal from a Targeted Control Set.
    /// Automatically handles nullptr, unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetSteeringInput( HamJet::Models::SystemModels::AVX3::TargetedControlSet* pcontrolSet );

    /// Get the Reverse Input Signal that would match the given Input Target from a Targeted Control Set.
    /// Automatically handles nullptr, combined or unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetReverseInput( HamJet::Models::SystemModels::AVX3::TargetedControlSet* pcontrolSet,
                                                                  HamJet::Types::HJTypes::InputTarget target );

    /// Get the Throttle Input Signal that would match the given Input Target from a Standard Control Set
    /// Automatically handles nullptr, combined or unbound inputs, and non-functional sources.
    ///
    static HamJet::Types::HJTypes::SignalBipolar GetThrottleInput( HamJet::Models::SystemModels::AVX3::TargetedControlSet* pcontrolSet,
                                                                   HamJet::Types::HJTypes::InputTarget target );

    /// Get the Lever Type for the Targeted Control Set Reverse and Throttle Inputs.
    /// ALL Targeted Control Sets are regarded as 'Separate' unless there is only ONE Jet - in which case it will be 'Mixed'.
    /// They are never ever 'Combined'.
    /// Defaults to Unknown for nullptr.
    ///
    static StandardControlSetViewModel::LeverType GetLeverType( HamJet::Models::SystemModels::AVX3::TargetedControlSet* pcontrolSet );

    /// Get the Mixed Lever orientation for the Targeted Control Set.
    ///
    static StandardControlSetViewModel::MixedLeverOrientation GetMixedLeverOrientation(
                                                                            HamJet::Models::SystemModels::AVX3::TargetedControlSet* pcontrolSet );

private:

    static HamJet::Types::HJTypes::SignalBipolar AverageInputs( HamJet::Models::SystemModels::AVX3::TargetedControlSet* pcontrolSet,
                                                                HamJet::Types::HJTypes::ControlSurface surface );

    static HamJet::Types::HJTypes::SignalBipolar AverageInputs( HamJet::Models::SystemModels::AVX3::TargetedControlSet* pcontrolSet,
                                                                HamJet::Types::HJTypes::ControlSurface surface,
                                                                const HamJet::Types::HJTypes::PropulsionLineLocation (&locations)[3] );

    static HamJet::Types::HJTypes::SignalBipolar ExtractSignal( HamJet::Models::SystemModels::AVX3::TargetedControlSetInputs& inputSignals,
                                                                HamJet::Types::HJTypes::ControlSurface surface );

};

}
// namespace AVX3