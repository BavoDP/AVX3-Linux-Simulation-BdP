/// Backup Availability state-machine
///
/// Based on various pieces of information this determines the availability state of the inputs of 
/// a BIUConsole. They can be Active, Standby or Inactive.
///
/// @file BackupAvailabilitySTM.cpp
/// @date 23/05/2016
///

//Includes
#include "BackupAvailabilitySTM.h"

namespace AVX3 
{
    void BackupAvailabilitySTM::Reset()
    {
        _state = BaseBackupAvailabilitySTM::State::Standby;
    }

    /// IStateMachine Changed() function implementation.
    ///
    void BackupAvailabilitySTM::Changed( State previous, State current ) const
    {
        StateChanged(_index, previous, current);
    }

    /// IStateMachine Emit() function implementation.
    ///
    void BackupAvailabilitySTM::Emit( Signal signal ) const
    {
        SignalEmitted(_index, signal);
    }

    bool BackupAvailabilitySTM::RequestingBackup() /*override*/
    {
        return ( _prequestingBackup != nullptr ) ? *_prequestingBackup : false;
    }

    void BackupAvailabilitySTM::SetInControl( bool inControl )
    {
        if ( _inControl != inControl )
        {
            _inControl = inControl;

            if ( _inControl )
            {
                // We can't be locked out if 'in control', unlock now.
                Unlocked();
            }

            // Always trigger this transition to take the effect of InControl/NotInControl changed.
            ControlTransferred();
        }
    }

} // namespace AVX3
