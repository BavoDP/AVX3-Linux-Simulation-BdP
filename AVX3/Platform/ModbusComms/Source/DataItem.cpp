#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Timing/SystemTick.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/PrimaryTable.h"

using namespace HamJet::Comms::Modbus;

DataItem::DataItem( PrimaryTable table, DataItemAddress address ) :
    _status(), _table( table ), _address( address )
{
}

void ClientDataItem::WriteStarted()
{
    _DEBUG_ASSERT_( _status.Contains( StatusFlagID::IsWriteable ) );
    if ( _status.Contains( StatusFlagID::IsWriteable ) )
    {
        _status.Add( StatusFlagID::WriteInProgress );
        _status.Remove( StatusFlagID::WriteNeeded );
        // We don't clear WriteFailed until we see WriteSucceeded (or ClearWriteStatusFlags).
    }
}

void ClientDataItem::WriteSucceeded()
{
    _DEBUG_ASSERT_( _status.Contains( StatusFlagID::IsWriteable ) );
    if ( _status.Contains( StatusFlagID::IsWriteable ) )
    {
        // Do not clear WriteNeeded here, as it has either already been cleared by WriteStarted,
        // or the value was modified while the Write was In Progress.
        // In the latter case we want to retain the WriteNeeded flag so we try to write the new value.
        _status.Remove( {
            {
                StatusFlagID::WriteInProgress,
                StatusFlagID::WriteFailed
            } } );

        // A WriteSucceeded is as good as an Update: the Server has confirmed it has set the value,
        // even if we have since changed it again.
        ConfirmUpdated();
    }
}

void ClientDataItem::WriteFailed()
{
    _DEBUG_ASSERT_( _status.Contains( StatusFlagID::IsWriteable ) );
    if ( _status.Contains( StatusFlagID::IsWriteable ) )
    {
        // Note: We may have already set WriteNeeded again if the value was modified while the Write was In Progress.
        _status.Add( {
            {
                StatusFlagID::WriteNeeded,
                StatusFlagID::WriteFailed,
            } } );
        _status.Remove( StatusFlagID::WriteInProgress );
    }
}

bool ClientDataItem::IsFunctional() const
{
    // A write must not have failed, and the value not expired to be considered functional
    return ( !_status.Contains( StatusFlagID::WriteFailed ) && !IsExpired() && IsFitted() );
}

/// Get the item status
///
DataItemStatus ClientDataItem::Status() const
{
    // Aggregate the flags into a single status value:
    if ( !IsFitted() )
    {
        return DataItemStatus::NotFitted;
    }
    else if ( IsExpired() )
    {
        return DataItemStatus::Expired;
    }
    else if ( _status.Contains( StatusFlagID::IsWriteable ) )
    {
        if ( _status.Contains( StatusFlagID::WriteFailed ) )
        {
            return DataItemStatus::WriteFailed;
        }
        else if ( _status.Contains( StatusFlagID::WriteInProgress ) )
        {
            return DataItemStatus::WriteInProgress;
        }
        else if ( _status.Contains( StatusFlagID::WriteNeeded ) )
        {
            return DataItemStatus::WriteNeeded;
        }
        // else: no write flags set, fall through to end
    }
    // else: non-writeable, fall through to end

    // Here it all depends on whether we have been updated or not:
    return _status.Contains( StatusFlagID::EverUpdated ) ? DataItemStatus::OK : DataItemStatus::NeverUpdated;
}

void ClientDataItem::SetIsWriteableIfFitted()
{
    if ( IsFitted() )
    {
        _status.Add( StatusFlagID::IsWriteable );
    }
    // else: NotFitted items do not set the IsWriteable flag, so all checks for IsWriteable
    // can take advantage of this to omit redundant explicit checks for IsFitted.
}

void ClientDataItem::ConfirmUpdated()
{
    _lastUpdated = HamJet::RTE::Timing::SystemTick::GetTickCount();
    _status.Add( StatusFlagID::EverUpdated );
}

bool ClientDataItem::IgnoreUpdates() const
{
    // Only allow updates when there isn't a write pending or in progress.
    return _status.ContainsAny( {
        {
            StatusFlagID::WriteNeeded,
            StatusFlagID::WriteInProgress
        } } );
}

void ClientDataItem::ClearWriteStatusFlags()
{
    // If we're NotFitted, none of these flags will have been set anyway.

    // Clear the write status if it is set, preventing the register from being written.
    // The result will likely be a mismatch between the value here and the server's actual value,
    // which will be reconciled on the next Read of this Data Item.
    // The status of this data item will revert to the status as if the write was never demanded,
    // which may mean instant expiry in the unlikely case that the pending Write blocked updates
    // for long enough for the last Read value to expire.
    _status.Remove( {
        {
            DataItem::StatusFlagID::WriteNeeded,
            DataItem::StatusFlagID::WriteInProgress,
            DataItem::StatusFlagID::WriteFailed
        } } );
}

bool ClientDataItem::IsExpired() const
{
    return ( _status.Contains( StatusFlagID::EverUpdated ) &&
             ( HamJet::RTE::Timing::SystemTick::GetTickCount() - _lastUpdated ) > ExpiryTime );
}
