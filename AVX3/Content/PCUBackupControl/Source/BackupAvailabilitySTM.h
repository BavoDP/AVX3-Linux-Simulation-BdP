/// Backup Availabilty state-machine
///
/// Based on various inputs this determines the state of the inputs of 
/// a BIUConsole. They can be Active, Standby or Inactive.
///
/// @file BackupAvailabilitySTM.h
/// @date 23/05/2016
///

#ifndef __BACKAVAILABILITYSTM_H__
#define __BACKAVAILABILITYSTM_H__

//Includes
#include "Generated/BaseBackupAvailabilitySTM.h"
#include "stdint.h"

namespace AVX3
{
    class BackupAvailabilitySTM : public BaseBackupAvailabilitySTM
    {
    public:
        /// Construct a BackupAvailability STM with a given index
        /// This index is what will be reported by SignalEmitted
        ///
        BackupAvailabilitySTM( uint8_t index ) :
            _index(index)
        {
            StartMachine();
        };

        /// Reset the state machine to its initial state, without calling any Trigger functions
        ///
        void Reset();

        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed(State previous, State current) const override;

        /// Passes on BackupAvailabilitySTM state-machine changes to any handlers.
        ///
        /// @param index        Index of the BackupAvailabilitySTM instance that had a state change.
        /// @param previous     Previous state of the BackupAvailabilitySTM state machine.
        /// @param current      Current state of the BackupAvailabilitySTM state machine.
        ///
        /// @attribute Trigger(BackupAvailabilitySTMStateChanged, Function)
        ///
        static void StateChanged( uint8_t index, BackupAvailabilitySTM::State previous, BackupAvailabilitySTM::State current);

        /// IStateMachine Emit() function implementation.
        /// Calls the SignalEmitted() Trigger function.
        ///
        void Emit(Signal signal) const override;

        /// Passes on signals emitted by the BackupAvailabilitySTM to any handlers.
        ///
        /// @attribute Trigger(BackupAvailabilitySTMSignal, Function)
        ///
        static void SignalEmitted( uint8_t index, Signal signal );

        /// Setter and Getter on whether the local propulsion line is requesting backup or not.
        ///
        bool RequestingBackup() override;
        void LinkRequestingBackup(bool* prequestingBackup) { _prequestingBackup = prequestingBackup; };

        /// Setter and Getter on whether the backup control set is in control or not.
        /// We act as though we're in Control if no ControlStation is in Control or
        /// the in control backup control set lost comms.
        ///
        bool InControl() override { return _inControl; };
        void SetInControl( bool inControl );

    private:
        uint8_t _index;

        bool* _prequestingBackup;
        bool _inControl;
    };

} // namespace AVX3

#endif // __BACKAVAILABILITYSTM_H__