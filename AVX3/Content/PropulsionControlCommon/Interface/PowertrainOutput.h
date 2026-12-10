///
///

#pragma once

#include "ParallelHybridOutputController.h"
#include "ExternalHybridOutputController.h"
#include "ElectricOnlyOutputController.h"
#include "DieselOnlyOutputController.h"
#include "HJDataUtilities/Builder.h"


namespace AVX3
{
    class PowertrainOutput
    {
    public:

        /// Handle new Parameters being loaded - Used to build the Controller instance.
        /// NOTE that we expect this to be ALWAYS called on ANY attempt to load a Node Record - REGARDLESS of the state or the usefulness
        /// of that Node Record.
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Handle Measurements being updated - Passed to the current Controller instance.
        ///
        /// @attribute Handler(MeasurementsUpdated, Function)
        ///
        static void HandleMeasurementsUpdated();

        /// Handle the System Model being updated - Passed to the current Controller instance.
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// Handle Propulsion-Line Mode Updated - Used for synchronising to the peer when in stand-down
        ///
        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Updates from the Electric Machine via the System Model.
        ///
        /// @attribute Handler(ElectricMachineFeedbackUpdated, Function)
        static void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Common 'Update' function for the underlying Controller - Passed to the current Controller instance.
        /// Must be called at the `OutputController::ExpectedUpdatePeriod` to keep working as designed.
        ///
        static void Update( Protected<LinearThrottle> throttleOutput,
                            Protected<JetShaftRPM> shaftSpeedOutput,
                            HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                            HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                            ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                            bool isExpectedUpdate );

        static OutputController& Controller();

    private:
        /// Private deleted constructor as this is a static class
        PowertrainOutput() = delete;

        /// True to enable extended Debug/Trace message output.
        static constexpr bool _Trace = false;

        /// The Propulsion-Type-dependent implementation.
        /// Only one can be in use at a time.
        using ControllerImplementation = HamJet::Data::Utilities::Builder<OutputController, OutputController,
                                                                          ParallelHybridOutputController, ExternalHybridOutputController,
                                                                          ElectricOnlyOutputController, DieselOnlyOutputController>;
        static ControllerImplementation _controller;

    };

}
