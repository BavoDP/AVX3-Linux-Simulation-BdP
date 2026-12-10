/// ControlModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m ControlModeSTM -Dpower_2_states=1 -o Interface/Generated/BaseControlModeSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/ControlModeSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseControlModeSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ControlModeSTMState
    {
        /** For internal use */
        Invalid,
        StabilisedHelmWithNonZeroInput = 0x2,
        StabilisedHelmWithZeroInput = 0x4,
        StabilisedHelmWithZeroHelmInput = 0x8,
        StabilisedHelmHolding = 0x10,
        StabilisedHelmTransitingWithNonZeroInput = 0x20,
        StabilisedHelmTransitingWithZeroInput = 0x40,
        VelocityHoldWaitingForZeroInput = 0x80,
        HoldingVelocity = 0x100,
        VirtualAnchorWithNonZeroInput = 0x200,
        VirtualAnchorWithZeroInput = 0x400,
        VirtualAnchorHolding = 0x800,
        AdvancedControlExternalWaitingForZeroInput = 0x1000,
        FollowingAdvancedControlExternalInput = 0x2000,
        StationKeepingWithNonZeroInput = 0x4000,
        StationKeepingWithZeroInput = 0x8000,
        StationKeepingHolding = 0x10000,
        HeadingAndVelocityManoeuvring = 0x20000,
        HeadingAndVelocityHoldingZeroThrust = 0x40000,
        StandardThrustManoeuvringWithNonZeroInput = 0x80000,
        StandardThrustManoeuvringWithZeroInput = 0x100000,
        FollowingThreeAxisExternalInput = 0x200000,
        ThreeAxisExternalWaitingForZeroInput = 0x400000,
        ThreeAxisThrustManoeuvringWithNonZeroInput = 0x800000,
        ThreeAxisThrustManoeuvringWithZeroInput = 0x1000000,
        ThreeAxisThrustHoldingWithZeroInput = 0x2000000,
        ThreeAxisThrustHoldingWaitingForZeroInput = 0x4000000,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseControlModeSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ControlModeSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseControlModeSTM : protected HamJet::RTE::Patterns::IStateMachine<_ControlModeSTMState, _ControlModeSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _ControlModeSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _ControlModeSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfControlModeSTM(State state) const;
        bool InControlModeSTM() const;
        bool SubstateOfThrustVector(State state) const;
        bool InThrustVector() const;
        bool SubstateOfStandardThrustVector(State state) const;
        bool InStandardThrustVector() const;
        bool SubstateOfStabilisedHelm(State state) const;
        bool InStabilisedHelm() const;
        bool SubstateOfStabilisedHelmManoeuvring(State state) const;
        bool InStabilisedHelmManoeuvring() const;
        bool SubstateOfStabilisedHelmTransiting(State state) const;
        bool InStabilisedHelmTransiting() const;
        bool SubstateOfThreeAxisThrustVector(State state) const;
        bool InThreeAxisThrustVector() const;
        bool SubstateOfVelocity(State state) const;
        bool InVelocity() const;
        bool SubstateOfVelocityHolding(State state) const;
        bool InVelocityHolding() const;
        bool SubstateOfVirtualAnchor(State state) const;
        bool InVirtualAnchor() const;
        bool SubstateOfVirtualAnchorManoeuvring(State state) const;
        bool InVirtualAnchorManoeuvring() const;
        bool SubstateOfAdvancedControlExternal(State state) const;
        bool InAdvancedControlExternal() const;
        bool SubstateOfStationKeeping(State state) const;
        bool InStationKeeping() const;
        bool SubstateOfStationKeepingManoeuvring(State state) const;
        bool InStationKeepingManoeuvring() const;
        bool SubstateOfNavigationThrustVector(State state) const;
        bool InNavigationThrustVector() const;
        bool SubstateOfHeadingAndVelocity(State state) const;
        bool InHeadingAndVelocity() const;
        bool SubstateOfDirectSurface(State state) const;
        bool InDirectSurface() const;
        bool SubstateOfStandard(State state) const;
        bool InStandard() const;
        bool SubstateOfStandardThrust(State state) const;
        bool InStandardThrust() const;
        bool SubstateOfStandardThrustManoeuvring(State state) const;
        bool InStandardThrustManoeuvring() const;
        bool SubstateOfThreeAxis(State state) const;
        bool InThreeAxis() const;
        bool SubstateOfThreeAxisExternal(State state) const;
        bool InThreeAxisExternal() const;
        bool SubstateOfThreeAxisThrust(State state) const;
        bool InThreeAxisThrust() const;
        bool SubstateOfThreeAxisThrustManoeuvring(State state) const;
        bool InThreeAxisThrustManoeuvring() const;
        bool SubstateOfThreeAxisThrustHolding(State state) const;
        bool InThreeAxisThrustHolding() const;
        // Events


        void ThreeAxisControlSetInControl(    );
        void StandardControlSetInControl(    );
        void InControlSetTakeControlButtonPress(    );
        void HoldButtonPress(    );
        void VirtualAnchorButtonPress(    );
        void StationKeepingButtonPress(    );
        void InputReturnedToZero(    );
        void InputMovedToNonZero(    );
        void StandardControlCriteriaIsNoLongerMet(    );
        void Timeout(    );
        void EnterAdvancedControlExternalMode(    );
        void ExitAdvancedControlExternalMode(    );
        void SystemNotOverridden(    );
        void AdvancedControlCriteriaIsNoLongerMet(    );
        void EnterThreeAxisExternalMode(    );
        void ExitThrustExternalMode(    );
        void StabilisedHelmButtonPress(    );
        void HelmInputReturnedToZero(    );
        void HelmInputMovedToNonZero(    );
        void TransitingInputMovedToNonZero(    );
        void VesselIsStationary(    );
        void NavigationControlSetInControl(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool AdvancedControlCriteriaIsMet() = 0;
        virtual bool AutoTuneHasCompleted() = 0;
        virtual bool IsLeading() = 0;
        virtual bool StandardControlCriteriaIsMet() = 0;
        virtual bool VelocityHoldingExitToStationKeeping() = 0;
        virtual bool VelocityHoldingExitToVirtualAnchor() = 0;
        // Actions


        virtual void ClearVelocityHoldingExitMode() = 0;
        virtual void NotifyJETanchorAlarm() = 0;
        virtual void NotifyStationKeepingDenied() = 0;
        virtual void NotifyThreeAxisThrustHoldingDenied() = 0;
        virtual void NotifyVirtualAnchorDenied() = 0;
        virtual void SetVelocityHoldingExitToStationKeeping() = 0;
        virtual void SetVelocityHoldingExitToVirtualAnchor() = 0;
        virtual void StartTimer() = 0;
        virtual void StopTimer() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
