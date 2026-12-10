/// ShaftBrakeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m ShaftBrakeSTM -Dpower_2_states=1 -o Interface/Generated/BaseShaftBrakeSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/ShaftBrakeSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseShaftBrakeSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ShaftBrakeSTMState
    {
        /** For internal use */
        Invalid,
        ShaftBrakeActiveDelay = 0x2,
        ShaftBrakeActiveRequest = 0x4,
        ShaftBrakeActiveMonitor = 0x8,
        ShaftBrakeUnavailable = 0x10,
        ShaftBrakeFailure = 0x20,
        ReduceThrottle = 0x40,
        DisengageGearbox = 0x80,
        GearShiftDeny = 0x100,
        ShaftBrakeInhibited = 0x200,
        ShaftBrakeDeactivateGearRequest = 0x400,
        ShaftBrakeDisabled = 0x800,
        ManualShaftBrakeInactive = 0x1000,
        ManualShaftBrakeActiveDelay = 0x2000,
        ManualShaftBrakeActiveDisengageGearbox = 0x4000,
        ManualShaftBrakeActive = 0x8000,
        ShaftBrakeDeactivate = 0x10000,
        NotificationShaftBrakeFailed = 0x20000,
        Stopped = 0x40000,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseShaftBrakeSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ShaftBrakeSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseShaftBrakeSTM : protected HamJet::RTE::Patterns::IStateMachine<_ShaftBrakeSTMState, _ShaftBrakeSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _ShaftBrakeSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _ShaftBrakeSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfNotificationShaftBrakeFailed(State state) const;
        bool InNotificationShaftBrakeFailed() const;
        bool SubstateOfAutoShaftBrakeActive(State state) const;
        bool InAutoShaftBrakeActive() const;
        bool SubstateOfAutoShaftBrakeInactive(State state) const;
        bool InAutoShaftBrakeInactive() const;
        bool SubstateOfShaftBrakeFailed(State state) const;
        bool InShaftBrakeFailed() const;
        bool SubstateOfShaftBrakeEngagedFault(State state) const;
        bool InShaftBrakeEngagedFault() const;
        bool SubstateOfManualShaftBrakeActive(State state) const;
        bool InManualShaftBrakeActive() const;
        // Events


        void ShaftEngagementFeedbackNeutral(    );
        void ShaftBrakeTimerExpired(    );
        void InputBrakeFailed(    );
        void InputBrakeInhibited(    );
        void InputBrakeEngaged(    );
        void InputBrakeNotEngaged(    );
        void InputBrakeNotFailed(    );
        void InputBrakeNotInhibited(    );
        void ActivateShaftBrake(    );
        void DeactivateShaftBrake(    );
        void ShaftEngagementDemandIsNeutralOrShiftInhibited(    );
        void GearDemandIsNotNeutral(    );
        void ShaftEngagementFeedbackNotNeutral(    );
        void Stop(    );
        void ShaftSpeedIsAboveThreshold(    );
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool GearShiftNotInhibited() = 0;
        virtual bool InputShaftBrakeEngaged() = 0;
        virtual bool IsManual() = 0;
        virtual bool IsNotFitted() = 0;
        virtual bool ShaftEngagementDemandIsNeutral() = 0;
        virtual bool ShaftEngagementFeedbackIsNeutral() = 0;
        virtual bool ShaftSpeedIsBelowOrEqualThreshold() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
