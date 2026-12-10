/// PropulsionLine Mode state-machine.
///
/// Based on the control requests from various demand sources this state-machine determines the mode of a Propulsion-Line.
/// Modes can be Initial, ThrottleShutdown, Local, Backup, Remote or Direct (1, 2, or 3).
///

#pragma once

//Includes
#include "Generated/BasePropulsionLineModeSTM.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Patterns/Hermit.h"


namespace AVX3
{
    class PropulsionLineModeSTM : public BasePropulsionLineModeSTM, public HamJet::RTE::Patterns::Hermit<PropulsionLineModeSTM>
    {
    public:
        PropulsionLineModeSTM()
        {
            StartMachine();
        };

        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed( State previous, State current ) const override;

        /// Handle Heartbeat parameter group messages
        /// Used to ensure the PCU follows the LCU's Overridden and Stopped states when in Local.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat)
        ///
        static void HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Indicates the mode that this propulsion-line is in.
        ///
        static HamJet::Types::AVX3Types::PropulsionLineMode Mode();

        struct ModeResult
        {
            HamJet::Types::AVX3Types::PropulsionLineMode Mode;
            HamJet::Types::HJTypes::DirectPropulsionControlPriority Priority;
        };

        /// Indicates the mode that this propulsion-line will fall into when the current mode stops requesting.
        /// When Mode == Direct, Priority indicates which DP system will become active next
        ///
        static ModeResult NextMode( bool remoteThrottleIsAtIdle );

        /// Indicates if Throttle Shutdown should 'ramp' to Idle or not
        ///
        bool ThrottleShutdownRampsToIdle() { return _throttleShutdownRampsToIdle; }

    private:
        /// IStateMachine Emit() function implementation.
        /// Calls the SignalEmitted() Trigger function.
        ///
        void Emit( Signal signal ) const override;

        /// Passes on PropulsionLineModeSTM state changes to any handlers.
        ///
        /// @attribute Trigger(PropulsionLineModeSTMChanged, Function)
        ///
        static void StateChanged( State previous, State current );

        /// Passes on signals emitted by the PropulsionLineModeSTM to any handlers.
        ///
        /// @attribute Trigger(PropulsionLineModeSTMSignal, Function)
        ///
        static void SignalEmitted( Signal signal );

        // Guard Function overrides
        bool IsStopped() override;
        bool HybridOutputIsFailsafe() override;
        bool IsEmergencyDisengageLatched() override;
        bool BackupIsRequesting() override;
        bool Direct1IsAllowed() override;
        bool Direct2IsAllowed() override;
        bool Direct3IsAllowed() override;
        bool Direct1IsRequesting() override;
        bool Direct2IsRequesting() override;
        bool Direct3IsRequesting() override;
        bool IdleThrottleOnLossOfJetControl() override;
        bool ComingFromDP() override { return Mode() == HamJet::Types::AVX3Types::PropulsionLineMode::Direct; };
        bool PropulsionOutputsAreValid() override;

        // Action Function overrides
        void DisableThrottleShutdownRamp() override { _throttleShutdownRampsToIdle = false; }
        void EnableShutdownThrottleRamp() override { _throttleShutdownRampsToIdle = true; }

        bool _throttleShutdownRampsToIdle = true;
    };

}
