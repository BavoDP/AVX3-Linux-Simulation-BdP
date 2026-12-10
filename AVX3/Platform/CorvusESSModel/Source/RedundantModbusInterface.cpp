/// Gen 4 Corvus Energy Storage Systems provide a "backup" PC, which provides a set of secondary
/// Modbus TCP Servers. The same as the primary set, each Server corresponds to a single Battery System Controller,
/// which is responsible for a single Battery String Group.
///
/// We model this by each Battery String Group having a Battery System Controller as well as an optional
/// Backup Battery System Controller.
///
/// The Redundant Modbus Interface handles switching responsibility for each of these Model Items between the
/// primary and secondary Modbus Interfaces.
///

#include "CorvusESSModel/RedundantModbusInterface.h"

using namespace HamJet::Models::System::CorvusESS;

namespace
{
    // Given primary and secondary faults, where nullopt represents Not Fitted (neither Faulty nor OK),
    // the output of this function should, and has been checked to be:
    // Both Fitted
    // DetermineStatus( true, true ) => LostFunctionality
    // DetermineStatus( false, true ) => LostRedundancy
    // DetermineStatus( true, false ) => LostRedundancy
    // DetermineStatus( false, false ) => OK
    //
    // Primary Only
    // DetermineStatus( true, {} ) => LostFunctionality
    // DetermineStatus( false, {} ) => OK
    //
    // Secondary Only
    // DetermineStatus( {}, true ) => LostFunctionality
    // DetermineStatus( {}, false ) => OK
    //
    // None Fitted;
    // DetermineStatus( {}, {} ) => OK
    //
    RedundantModbusInterface::Status DetermineStatus( std::optional<bool> primaryFault,
                                                      std::optional<bool> secondaryFault )
    {
        // First up: If there are no Faults on any Fitted interfaces, we're OK (phew)
        if ( !( primaryFault.value_or( false ) ) &&
             !( secondaryFault.value_or( false ) ) )
        {
            return RedundantModbusInterface::Status::OK;
        }

        // Secondly: If we have a fault on all Fitted interfaces, we have Lost Functionality
        if ( primaryFault.value_or( true ) &&
             secondaryFault.value_or( true ) )
        {
            return RedundantModbusInterface::Status::LostFunctionality;
        }

        // Otherwise: We must have a Fault on one or the other interface we have Fitted, but not both.
        return RedundantModbusInterface::Status::LostRedundancy;
    }
}
void RedundantModbusInterface::StartPollingClients()
{
    _primary.StartPolling();
    _secondary.StartPolling();
}

void RedundantModbusInterface::Tick( BatteryStringGroup& stringGroup )
{
    auto& active = Get( _active );
    auto& backup = Get( Not( _active ) );
    // Advance the clocks first, when we leave this function we want any that were updated to have _ageInTicks of 0, not 1:
    active.Tick();
    backup.Tick();

    // Because there are multiple possible registers, we have to implement the logic manually here using the `FromValue` function:
    const auto& bsc = stringGroup.BatterySystemController();
    if ( const auto gen4 = bsc.Gen4Heartbeat();
         gen4.HasValue() )
    {
        active.UpdateHeartbeatFromValue( gen4.Value() );
    }
    else if ( const auto gen1 = bsc.Gen1Heartbeat();
              gen1.HasValue() )
    {
        active.UpdateHeartbeatFromValue( gen1.Value() );
    }
    else if ( gen4.IsNotFitted() &&
              gen1.IsNotFitted() )
    {
        active.SetHeartbeatNotFitted();
    }
    else
    {
        // Whichever register is fitted, it has no value.
        // Let the client expire
    }

    // Because the Backup register is only fitted for Gen4, we can use the simple `FromRegister` function:
    if ( const auto* pbackupBSC = stringGroup.BackupBatterySystemController();
         pbackupBSC != nullptr )
    {
        backup.UpdateHeartbeatFromRegister( pbackupBSC->Gen4Heartbeat() );
    }
    // else: Backup isn't fitted, no need to update anything. Backup will never be Functional.

    // PENDING: Only using the Heartbeat to switch means there can be a 3-second delay where a Connection/Communication Fault
    // will be reported, before the Heartbeat times out. We could also switch based on these Faults, or we may need to mask
    // them until we've had a chance to try and heal them.
    if ( active.IsDysfunctional().value_or( true ) &&
         backup.IsFunctional().value_or( false ) )
    {
        SwitchActiveModbusInterface( stringGroup );
    }
}

RedundantModbusInterface::Status RedundantModbusInterface::CommunicationStatus() const
{
    return DetermineStatus( _primary.HasCommunicationFault(), _secondary.HasCommunicationFault() );
}

RedundantModbusInterface::Status RedundantModbusInterface::ConnectionStatus() const
{
    return DetermineStatus( _primary.HasConnectionFault(), _secondary.HasConnectionFault() );
}

RedundantModbusInterface::Status RedundantModbusInterface::ConnectionReliabilityStatus() const
{
    return DetermineStatus( _primary.HasIntermittentConnection(), _secondary.HasIntermittentConnection() );
}

RedundantModbusInterface::Status RedundantModbusInterface::BSCStatus() const
{
    return DetermineStatus( _primary.IsDysfunctional(), _secondary.IsDysfunctional() );
}

void RedundantModbusInterface::SwitchActiveModbusInterface( BatteryStringGroup& stringGroup )
{
    // Switch: the newly active client is the current Backup client, and vice-versa
    const auto newActive = Not( _active );
    auto* pnewActiveClient = Get( newActive ).Client();
    auto* pnewBackupClient = Get( _active ).Client();

    if ( ( pnewActiveClient != nullptr ) &&
         ( pnewBackupClient != nullptr ) )
    {
        // Note: Clearing Data Items stops polling. We need to re-start once we've finished.
        pnewActiveClient->ClearDataItems();
        pnewBackupClient->ClearDataItems();

        stringGroup.BatterySystemController().SetClient( *pnewActiveClient );
        for ( auto& string : stringGroup.BatteryStrings() )
        {
            string.Item().SetClient( *pnewActiveClient );
        }
        stringGroup.BackupBatterySystemController()->SetClient( *pnewBackupClient );
        for ( auto& stack : stringGroup.BatteryStacks() )
        {
            stack.Item().SetClient( *pnewActiveClient );
        }

        // Now that the work has been done, flip the bit
        _active = newActive;

        // Resume Polling (we expect that if we are being Ticked, we have already started polling)
        StartPollingClients();
    }
    else
    {
        // Failed to switch clients. We probably shouldn't have tried.
        _DEBUG_ASSERT_( false );
    }
}
