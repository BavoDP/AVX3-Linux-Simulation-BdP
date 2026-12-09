#include "BackupAvailabilitySTM.h"
#include "BackupAvailabilityManager.h"

void AVX3::BackupAvailabilitySTM::StateChanged( uint8_t index, State previous, State current )
{
    ( void )previous;
    ( void )current;
}

void AVX3::BackupAvailabilitySTM::SignalEmitted( uint8_t index, Signal signal )
{
    BackupAvailabilityManager::HandleBackupAvailabilitySTMSignal( index, signal );
}