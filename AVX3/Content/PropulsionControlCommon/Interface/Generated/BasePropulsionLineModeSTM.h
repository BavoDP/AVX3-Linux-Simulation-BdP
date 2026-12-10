/// PropulsionLineModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m PropulsionLineModeSTM -Dpower_2_states=1 -o Interface/Generated/BasePropulsionLineModeSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/PropulsionLineModeSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BasePropulsionLineModeSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _PropulsionLineModeSTMState
    {
        /** For internal use */
        Invalid,
        ThrottleShutdownForceZeroThrust = 0x2,
        ThrottleShutdownForceIdle = 0x4,
        Backup = 0x8,
        RemoteWaitForDemandsChange = 0x10,
        RemoteFollowingDemands = 0x20,
        Local = 0x40,
        Direct1 = 0x80,
        Direct2 = 0x100,
        Direct3 = 0x200,
        Initial = 0x400,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BasePropulsionLineModeSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _PropulsionLineModeSTMSignal
    {
        EnteredBackup,
        EnteredDirect,
        EnteredLocal,
        EnteredRemote,
        EnteredThrottleShutdown,
        ForceIdleThrottle,
        StartDPNeutralTimer,
        StartEDisengageNeutralTimer,
    };
    class BasePropulsionLineModeSTM : protected HamJet::RTE::Patterns::IStateMachine<_PropulsionLineModeSTMState, _PropulsionLineModeSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _PropulsionLineModeSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _PropulsionLineModeSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfThrottleShutdown(State state) const;
        bool InThrottleShutdown() const;
        bool SubstateOfRemote(State state) const;
        bool InRemote() const;
        bool SubstateOfDirect(State state) const;
        bool InDirect() const;
        // Events


        void RequestingBackup(    );
        void NotRequestingBackup(    );
        void RemoteThrottleAtIdle(    );
        void Start(    );
        void BackupExpired(    );
        void RemoteExpired(    );
        void GearDisengagedAtSpeed(    );
        void Stopped(    );
        void EmergencyDisengage(    );
        void PeerInThrottleShutdown(    );
        void PeerInRemote(    );
        void PeerInBackup(    );
        void RequestingLocal(    );
        void PeerInLocal(    );
        void NotRequestingLocal(    );
        void LocalExpired(    );
        void LostJetControl(    );
        void ExitEngineLocal(    );
        void OutputControllerRequestingThrottleShutdown(    );
        void RemoteBackupControlDeactivated(    );
        void JETfighterDeactivated(    );
        void PeerInDirect1(    );
        void RequestingDirect1(    );
        void NotRequestingDirect1(    );
        void RequestingDirect2(    );
        void NotRequestingDirect2(    );
        void RequestingDirect3(    );
        void NotRequestingDirect3(    );
        void PeerInDirect2(    );
        void PeerInDirect3(    );
        void LostOperationality(    );
        void EnterEngineLocal(    );
        void Direct1ExpiredOrInvalid(    );
        void Direct2ExpiredOrInvalid(    );
        void Direct3ExpiredOrInvalid(    );
        void RemoteIsOverridingDirect1(    );
        void RemoteIsOverridingDirect2(    );
        void RemoteIsOverridingDirect3(    );
        void LostThrottleControl(    );
        void LostGearboxControl(    );
        void RemoteDemandChanged(    );
        void ShaftBrakeRequestingThrottleShutdown(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool BackupIsRequesting() = 0;
        virtual bool ComingFromDP() = 0;
        virtual bool Direct1IsAllowed() = 0;
        virtual bool Direct1IsRequesting() = 0;
        virtual bool Direct2IsAllowed() = 0;
        virtual bool Direct2IsRequesting() = 0;
        virtual bool Direct3IsAllowed() = 0;
        virtual bool Direct3IsRequesting() = 0;
        virtual bool HybridOutputIsFailsafe() = 0;
        virtual bool IdleThrottleOnLossOfJetControl() = 0;
        virtual bool IsEmergencyDisengageLatched() = 0;
        virtual bool IsStopped() = 0;
        virtual bool PropulsionOutputsAreValid() = 0;
        // Actions


        virtual void DisableThrottleShutdownRamp() = 0;
        virtual void EnableShutdownThrottleRamp() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
