/// The Logger
///
/// Handles triggers and adds messages to the relevant log
///

//Includes
#include <stdio.h>

#include "Logger.h"
#include "OperatingConditionManager.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "HJDataUtilities/String.h"
#include "HJDataUtilities/ByteRepresentation.h"
#include "HJTypes/Convert.h"

#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::Data::Utilities;
using HamJet::SystemAccess::AVX3::NodeTracker;

namespace AVX3
{
Logger::MessageRecord<AVX3Protocol::ControlSync> Logger::_controlSyncRecords[_ControlSyncSenderCount];
Logger::MessageRecord<Logger::RemoteDemandsCommon> Logger::_remoteDemandCommonRecords[_RemotePropulsionDemandSenderCount];
Logger::MessageRecord<AVX3Protocol::BackupPropulsionDemand> Logger::_backupPropulsionDemandRecords[_BackupPropulsionDemandSenderCount];
Logger::MessageRecord<AVX3Protocol::PropulsionLineStatus> Logger::_propulsionLineStatusRecords[_PropulsionLineStatusSenderCount];
Logger::MessageRecord<Logger::PropulsionGearboxFeedback> Logger::_controlFeedbackRecords[_PropulsionControlFeedbackSenderCount];
HamJet::Drivers::PipeDriver* Logger::_peventLogger = nullptr;

void Logger::Init( HamJet::Drivers::PipeDriver* peventLoggerPipe )
{
    _DEBUG_ASSERT_( peventLoggerPipe != nullptr );
    _peventLogger = peventLoggerPipe;

    // On Init, Log an Event (no Trigger) with our LastResetType
    HJTypes::ResetType lastReset = HJTypes::ResetType::Unknown;
    HamJet::Drivers::uPDriver* pdriver = HamJet::Drivers::uPDriver::GetInstance();

    if ( pdriver == nullptr )
    {
        // Shouldn't happen but log Unknown anyway
    }
    else
    {
        lastReset = pdriver->LastReset;
    }
    static_assert( String::Length( "event Init NonMaskableInterrupt\n" ) <= _MaximumEventLogTextLength );
    LogEvent( false, "Init %s", HJTypes::ToString( lastReset ) );
}

void Logger::HandleBindingKeyUpdated( HJTypes::Key32 newBindingKey )
{
    /// When the Binding Key changes, we need to reset our MessageRecords so that we can track the new Nodes/Functions.
    for ( uint_fast8_t i = 0; i < _ControlSyncSenderCount; i++ )
    {
        _controlSyncRecords[i].Reset();
    }
    for ( uint_fast8_t i = 0; i < _RemotePropulsionDemandSenderCount; i++ )
    {
        _remoteDemandCommonRecords[i].Reset();
    }
    for ( uint_fast8_t i = 0; i < _BackupPropulsionDemandSenderCount; i++ )
    {
        _backupPropulsionDemandRecords[i].Reset();
    }
    for ( uint_fast8_t i = 0; i < _PropulsionLineStatusSenderCount; i++ )
    {
        _propulsionLineStatusRecords[i].Reset();
    }
    for ( uint_fast8_t i = 0; i < _PropulsionControlFeedbackSenderCount; i++ )
    {
        _controlFeedbackRecords[i].Reset();
    }

    static_assert( String::Length( "event Binding FFFFFFFF\n" ) <= _MaximumEventLogTextLength );
    LogEvent( false, "Binding %X", (unsigned)newBindingKey );
}

void Logger::HandleNodeFaultsChanged( const SystemModels::AVX3::Node& node, ISO11783Protocol::Address sourceAddress,
                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork )
{
    // Nodes are ALWAYS connected to a Unit, and
    // Faults are sent whether a Node is Operational or not, so Log changes even if we're not Operational

    const auto& faults = node.Faults();

    // unsigned long long format #7488
    static_assert( String::Length( "trigger Faults 268435455.15:255 FFFFFFFFFFFFFFFF\n" ) <= _MaximumEventLogTextLength );
    LogEvent( true, "Faults %u.%u:%u %llX",
              node.BaseUnit().UnitGUID().BaseValue(),
              node.NodeNumber().BaseValue(),
              node.BaseUnit().DesignReference().BaseValue(),
              ByteRepresentation(
              {
                  faults.BaseValue<0>(),
                  faults.BaseValue<1>(),
              } ).Cast<uint64_t>() );

    static_assert( String::Length( "trigger EFaults 268435455.15:255 FFFFFFFFFFFFFFFF\n" ) <= _MaximumEventLogTextLength );
    LogEvent( true, "EFaults %u.%u:%u %llX",
              node.BaseUnit().UnitGUID().BaseValue(),
              node.NodeNumber().BaseValue(),
              node.BaseUnit().DesignReference().BaseValue(),
              ByteRepresentation(
              {
                  faults.BaseValue<2>(),
                  faults.BaseValue<3>()
              } ).Cast<uint64_t>() );
}

void Logger::HandleNodeAddressChanged( const SystemModels::AVX3::Node& node, ISO11783Protocol::Address newAddress,
                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork )
{
    // Nodes are ALWAYS connected to a Unit, and
    // Heartbeats are sent whether a Node is Operational or not, so Log changes even if we're not Operational

    static_assert( String::Length( "trigger Address 268435455.15:255 2.255\n" ) <= _MaximumEventLogTextLength );
    LogEvent( true, "Address %u.%u:%u %d.%d",
              node.BaseUnit().UnitGUID().BaseValue(),
              node.NodeNumber().BaseValue(),
              node.BaseUnit().DesignReference().BaseValue(),
              sourceNetwork,
              newAddress );
}

void Logger::HandleNotificationAdded( const ScheduledNotification& notification )
{
    LogNotificationChange( "NotifN", notification );
}

void Logger::HandleNotificationHealed( const ScheduledNotification& notification )
{
    LogNotificationChange( "NotifH", notification );
}

void Logger::HandleNotificationAcknowledged( const ScheduledNotification& notification )
{
    LogNotificationChange( "NotifA", notification );
}

void Logger::HandleNotificationSuperseded( const ScheduledNotification& notification )
{
    LogNotificationChange( "NotifS", notification );
}

void Logger::HandleNotificationRetriggered( const ScheduledNotification& notification )
{
    LogNotificationChange( "NotifR", notification );
}

void Logger::HandleControlSyncMessage( const AVX3Protocol::ControlSync& message,
                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                       ISO11783Protocol::Address sourceAddress )
{
    // Don't log Control Sync changes if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );

    if ( pnode != nullptr )
    {
        HandleControlSync( *pnode, message );
    }
}

void Logger::HandleRemotePropulsionDemandMessage( const AVX3Protocol::RemotePropulsionDemand& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  ISO11783Protocol::Address sourceAddress )
{

    // Don't log changes if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );

    if ( pnode != nullptr )
    {
        HandleRemotePropulsionDemandCommon( *pnode, message.Location, message.Gearbox, message.RemoteBackupControllerIsActive );
    }

}

void Logger::HandleRemotePropulsionVectorDemandMessage( const AVX3Protocol::RemotePropulsionVectorDemand& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        ISO11783Protocol::Address sourceAddress )
{
    // Don't log changes if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );

    if ( pnode != nullptr )
    {
        HandleRemotePropulsionDemandCommon( *pnode, message.Location, message.Gearbox, message.RemoteBackupControllerIsActive );
    }
}

void Logger::HandleBackupPropulsionDemandMessage( const AVX3Protocol::BackupPropulsionDemand& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  ISO11783Protocol::Address sourceAddress )
{
    // Don't log Gearbox Demand changes if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );

    if ( pnode != nullptr )
    {
        HandleBackupPropulsionDemand( *pnode, message );
    }
}

void Logger::HandlePropulsionLineStatusMessage( const AVX3Protocol::PropulsionLineStatus& message,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                ISO11783Protocol::Address sourceAddress )
{
    // Don't log Propulsion-Line Status changes if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );

    if ( pnode != nullptr )
    {
        HandlePropulsionLineStatus( *pnode, message );
    }
}

void Logger::HandlePropulsionControlFeedbackMessage( const AVX3Protocol::PropulsionControlFeedback& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     ISO11783Protocol::Address sourceAddress )
{
    // Don't log Gearbox Feedback changes if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );

    if ( pnode != nullptr )
    {
        HandleGearboxControlFeedback( *pnode, message.PhysicalGearbox, message.GearShiftInhibited );
    }
}

void Logger::HandlePropulsionVectorControlFeedbackMessage( const AVX3Protocol::PropulsionVectorControlFeedback & message,
                                                           HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                           ISO11783Protocol::Address sourceAddress )
{
    // Don't log Gearbox Feedback changes if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );

    if ( pnode != nullptr )
    {
        HandleGearboxControlFeedback( *pnode, message.PhysicalGearbox, message.GearShiftInhibited );
    }
}

void Logger::HandleRemotePropulsionDemandCommon( const SystemModels::AVX3::Node& sender,
                                                 HJTypes::PropulsionLineLocation location,
                                                 HJTypes::GearboxState gearboxDemand,
                                                 bool remoteBackupControllerIsActive )
{
    auto unitGUID = sender.BaseUnit().UnitGUID();
    auto nodeGUID = HJTypes::Convert::ToNodeGUID( unitGUID, sender.NodeNumber() );

    _DEBUG_ASSERT_( IsInRange( nodeGUID ) );
    if ( IsInRange( nodeGUID ) )
    {
        int32_t propulsionLineIndex = System::PropulsionLineMap::Index( location );
        if ( propulsionLineIndex < 0 )
        {
            // Bad message
        }
        else
        {
            if ( uint32_t foundIndex = FindMessageRecordIndex( nodeGUID, _remoteDemandCommonRecords, _RemotePropulsionDemandSenderCount );
                 foundIndex == _RemotePropulsionDemandSenderCount )
            {
                // Just add the record. It can't be a change because this is the first time we've seen it.
                if ( uint32_t firstUnusedIndex = FindFirstUnusedRecordIndex( _remoteDemandCommonRecords, _RemotePropulsionDemandSenderCount );
                     _RemotePropulsionDemandSenderCount == firstUnusedIndex )
                {
                    // We've seen more trusted senders than we expected.
                    // This could happen if we don't properly clear our records on binding change.
                    _DEBUG_ASSERT_( false );
                }
                else
                {
                    _remoteDemandCommonRecords[firstUnusedIndex].NodeGUID = nodeGUID;
                    _remoteDemandCommonRecords[firstUnusedIndex].LastMessage.GearboxDemand[propulsionLineIndex] = gearboxDemand;
                    _remoteDemandCommonRecords[firstUnusedIndex].LastMessage.RemoteBackupControllerIsActive[propulsionLineIndex] = remoteBackupControllerIsActive;
                    _remoteDemandCommonRecords[firstUnusedIndex].LastMessage.Seen[propulsionLineIndex] = true;
                }
            }
            else
            {
                bool gearboxDemandChanged = false;
                bool remoteBackupChanged = false;
                // Don't compare values if we haven't seen for this Propulsion-Line yet.
                auto& lastMessage = _remoteDemandCommonRecords[foundIndex].LastMessage;
                if ( lastMessage.Seen[propulsionLineIndex] )
                {
                    gearboxDemandChanged = ( gearboxDemand != lastMessage.GearboxDemand[propulsionLineIndex] );
                    remoteBackupChanged = ( remoteBackupControllerIsActive != lastMessage.RemoteBackupControllerIsActive[propulsionLineIndex] );
                }
                else
                {
                    // We've seen it now
                    lastMessage.Seen[propulsionLineIndex] = true;
                }

                // Log gearbox demand changes
                {
                    lastMessage.GearboxDemand[propulsionLineIndex] = gearboxDemand;
                    if ( gearboxDemandChanged )
                    {
                        static_assert( String::Length( "trigger RemGBDemand 268435455.15:255 Port Out B\n" ) <= _MaximumEventLogTextLength );
                        LogEvent( true, "RemGBDemand %u.%u:%u %s %s",
                                  unitGUID.BaseValue(), sender.NodeNumber().BaseValue(), sender.BaseUnit().DesignReference().BaseValue(),
                                  HJTypes::ToString( location, true ),
                                  HJTypes::ToString( gearboxDemand, true ) );
                    }
                }

                // Log remote backup control changes
                {
                    lastMessage.RemoteBackupControllerIsActive[propulsionLineIndex] = remoteBackupControllerIsActive;
                    if ( remoteBackupChanged )
                    {
                        uint32_t foundIndex = FindMessageRecordIndex( nodeGUID, _controlSyncRecords, _ControlSyncSenderCount );
                        auto msg = _controlSyncRecords[foundIndex].LastMessage;

                        static_assert( String::Length( "trigger RBackup 268435455.15:255 7 1 7 1 3 3 3\n" ) <= _MaximumEventLogTextLength );
                        LogEvent( true, "RBackup %u.%u:%u %d %d %u %u %u %d %u",
                                  unitGUID.BaseValue(), sender.NodeNumber().BaseValue(), sender.BaseUnit().DesignReference().BaseValue(),
                                  location, remoteBackupControllerIsActive,
                                  msg.InControlArea.BaseValue(), msg.InControlStation.BaseValue(),
                                  msg.InControlOperatingPosition.BaseValue(), msg.InControlSetType, msg.InControlSet.BaseValue() );
                    }
                }
            }
        }
    }
}

void Logger::HandleGearboxControlFeedback( const HamJet::Models::SystemModels::AVX3::Node& sender,
                                           HJTypes::GearboxState gearbox,
                                           bool gearShiftInhibited )
{
    auto unitGUID = sender.BaseUnit().UnitGUID();
    auto nodeGUID = HJTypes::Convert::ToNodeGUID( unitGUID, sender.NodeNumber() );

    _DEBUG_ASSERT_( IsInRange( nodeGUID ) );
    if ( IsInRange( nodeGUID ) )
    {
        uint32_t foundIndex = FindMessageRecordIndex( nodeGUID, _controlFeedbackRecords, _PropulsionControlFeedbackSenderCount );
        if ( _PropulsionControlFeedbackSenderCount == foundIndex )
        {
            // Just add the record. It can't be a change because this is the first time we've seen it.
            uint32_t firstUnusedIndex = FindFirstUnusedRecordIndex( _controlFeedbackRecords, _PropulsionControlFeedbackSenderCount );
            if ( _PropulsionControlFeedbackSenderCount == firstUnusedIndex )
            {
                // We've seen more trusted senders than we expected.
                // This could happen if we don't properly clear our records on binding change.
                _DEBUG_ASSERT_( false );
            }
            else
            {
                _controlFeedbackRecords[firstUnusedIndex].NodeGUID = nodeGUID;
                _controlFeedbackRecords[firstUnusedIndex].LastMessage.GearboxFeedback = gearbox;
                _controlFeedbackRecords[firstUnusedIndex].LastMessage.GearShiftInhibited = gearShiftInhibited;
            }
        }
        else
        {
            bool gearboxChanged = ( gearbox != _controlFeedbackRecords[foundIndex].LastMessage.GearboxFeedback );
            bool shiftInhibitChanged = ( gearShiftInhibited != _controlFeedbackRecords[foundIndex].LastMessage.GearShiftInhibited );

            _controlFeedbackRecords[foundIndex].LastMessage.GearboxFeedback = gearbox;
            _controlFeedbackRecords[foundIndex].LastMessage.GearShiftInhibited = gearShiftInhibited;

            auto nodeNumber = sender.NodeNumber();
            auto reportedLocation = sender.BaseUnit().ReportedLocation();
            auto designReference = sender.BaseUnit().DesignReference();

            if ( gearboxChanged )
            {
                static_assert( String::Length( "trigger GBFeedback 268435455.15:255 Port Out B\n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "GBFeedback %u.%u:%u %s %s",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(), designReference.BaseValue(),
                          HJTypes::ToString( reportedLocation, true ),
                          HJTypes::ToString( gearbox, true ) );
            }

            if ( shiftInhibitChanged )
            {
                static_assert( String::Length( "trigger GBInhibt 268435455.15:255 Port Out 1\n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "GBInhibt %u.%u:%u %s %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(), designReference.BaseValue(),
                          HJTypes::ToString( reportedLocation, true ),
                          gearShiftInhibited );
            }
        }
    }
}

void Logger::HandleControlSync( const SystemModels::AVX3::Node& sender,
                                const AVX3Protocol::ControlSync& message )
{
    auto unitGUID = sender.BaseUnit().UnitGUID();
    auto nodeGUID = HJTypes::Convert::ToNodeGUID( unitGUID, sender.NodeNumber() );

    _DEBUG_ASSERT_( IsInRange( nodeGUID ) );
    if ( IsInRange( nodeGUID ) )
    {
        uint32_t foundIndex = FindMessageRecordIndex( nodeGUID, _controlSyncRecords, _ControlSyncSenderCount );
        if ( foundIndex == _ControlSyncSenderCount )
        {
            // Just add the record. It can't be a change because this is the first time we've seen it.
            uint32_t firstUnusedIndex = FindFirstUnusedRecordIndex( _controlSyncRecords, _ControlSyncSenderCount );
            if ( _ControlSyncSenderCount == firstUnusedIndex )
            {
                // We've seen more trusted senders than we expected.
                // This could happen if we don't properly clear our records on binding change.
                _DEBUG_ASSERT_( false );
            }
            else
            {
                _controlSyncRecords[firstUnusedIndex].NodeGUID = nodeGUID;
                _controlSyncRecords[firstUnusedIndex].LastMessage = message;
            }
        }
        else
        {
            bool transferChanged = false;
            transferChanged |= ( message.InControlArea != _controlSyncRecords[foundIndex].LastMessage.InControlArea );
            transferChanged |= ( message.InControlStation != _controlSyncRecords[foundIndex].LastMessage.InControlStation );
            transferChanged |= ( message.InControlOperatingPosition != _controlSyncRecords[foundIndex].LastMessage.InControlOperatingPosition );
            transferChanged |= ( message.InControlSetType != _controlSyncRecords[foundIndex].LastMessage.InControlSetType );
            transferChanged |= ( message.InControlSet != _controlSyncRecords[foundIndex].LastMessage.InControlSet );
            transferChanged |= ( message.AutopilotInControl != _controlSyncRecords[foundIndex].LastMessage.AutopilotInControl );
            transferChanged |= ( message.Locked != _controlSyncRecords[foundIndex].LastMessage.Locked );

            bool controlMethodChanged = false;
            controlMethodChanged |= ( message.ControlMethod != _controlSyncRecords[foundIndex].LastMessage.ControlMethod );

            bool controlStrategyChanged = false;
            controlStrategyChanged |= ( message.ControlMode != _controlSyncRecords[foundIndex].LastMessage.ControlMode );
            controlStrategyChanged |= ( message.ControlAction != _controlSyncRecords[foundIndex].LastMessage.ControlAction );

            bool powerModeChanged = ( message.PowerMode != _controlSyncRecords[foundIndex].LastMessage.PowerMode );

            // PENDING: Do we want another trigger (off the same Message Records) for Alarm/Warning/Caution present?
            // We do get the same info from HandleNotificationAdded...

            _controlSyncRecords[foundIndex].LastMessage = message;

            auto nodeNumber = sender.NodeNumber();
            auto designReference = sender.BaseUnit().DesignReference();

            if ( transferChanged )
            {
                // Maximum Length = 50
                // "trigger Transfer 268435455.15:255 7 1 3 3 3 1 1 7\n"
                static_assert( String::Length( "trigger Transfer 268435455.15:255 7 1 3 3 3 1 1 7\n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "Transfer %u.%u:%u %u %u %u %d %u %d %d %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(), designReference.BaseValue(),
                          message.InControlArea.BaseValue(), message.InControlStation.BaseValue(),
                          message.InControlOperatingPosition.BaseValue(), message.DEPRECATEDInControlSetType, message.InControlSet.BaseValue(),
                          message.AutopilotInControl, message.Locked, message.InControlSetType );
            }

            if ( controlMethodChanged )
            {
                static_assert( String::Length( "trigger CtrlMethod 268435455.15:255 0 \n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "CtrlMethod %u.%u:%u %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(),
                          designReference.BaseValue(), message.ControlMethod );
            }

            if ( controlStrategyChanged )
            {
                static_assert( String::Length( "trigger CtrlStrategy 268435455.15:255 3 1 \n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "CtrlStrategy %u.%u:%u %d %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(),
                          designReference.BaseValue(), message.ControlMode, message.ControlAction );
            }

            if ( powerModeChanged )
            {
                // Maximum Length = 44
                // "trigger VesselPowerMode 268435455.15:255 15\n"
                LogEvent( true, "VesselPowerMode %u.%u:%u %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(),
                          designReference.BaseValue(), message.PowerMode );
            }
        }
    }
}

void Logger::HandlePropulsionLineStatus( const SystemModels::AVX3::Node& sender,
                                         const AVX3Protocol::PropulsionLineStatus& message )
{
    auto unitGUID = sender.BaseUnit().UnitGUID();
    auto nodeGUID = HJTypes::Convert::ToNodeGUID( unitGUID, sender.NodeNumber() );

    _DEBUG_ASSERT_( IsInRange( nodeGUID ) );
    if ( IsInRange( nodeGUID ) )
    {
        uint32_t foundIndex = FindMessageRecordIndex( nodeGUID, _propulsionLineStatusRecords, _PropulsionLineStatusSenderCount );
        if ( foundIndex == _PropulsionLineStatusSenderCount )
        {
            // Just add the record. It can't be a change because this is the first time we've seen it.
            uint32_t firstUnusedIndex = FindFirstUnusedRecordIndex( _propulsionLineStatusRecords, _PropulsionLineStatusSenderCount );
            if ( _PropulsionLineStatusSenderCount == firstUnusedIndex )
            {
                // We've seen more trusted senders than we expected.
                // This could happen if we don't properly clear our records on binding change.
                _DEBUG_ASSERT_( false );
            }
            else
            {
                _propulsionLineStatusRecords[firstUnusedIndex].NodeGUID = nodeGUID;
                _propulsionLineStatusRecords[firstUnusedIndex].LastMessage = message;
            }
        }
        else
        {
            bool modeChanged = ( message.Mode !=
                _propulsionLineStatusRecords[foundIndex].LastMessage.Mode );
            bool emergencyChanged = ( message.EmergencyDisengageActive !=
                _propulsionLineStatusRecords[foundIndex].LastMessage.EmergencyDisengageActive );
            bool powerModeChanged = ( message.PowerMode !=
                _propulsionLineStatusRecords[foundIndex].LastMessage.PowerMode );
            bool powerModeLockedChanged = ( message.PowerModeIsLocked !=
                _propulsionLineStatusRecords[foundIndex].LastMessage.PowerModeIsLocked );

            _propulsionLineStatusRecords[foundIndex].LastMessage = message;

            auto nodeNumber = sender.NodeNumber();
            auto reportedLocation = sender.BaseUnit().ReportedLocation();
            auto designReference = sender.BaseUnit().DesignReference();

            if ( modeChanged )
            {
                static_assert( String::Length( "trigger PLineMode 268435455.15:255 Port Out RM\n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "PLineMode %u.%u:%u %s %s",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(),
                          designReference.BaseValue(),
                          HJTypes::ToString( reportedLocation, true ),
                          AVX3Types::ToString( message.Mode, true ) );
            }
            if ( emergencyChanged )
            {
                static_assert( String::Length( "trigger EDisengage 268435455.15:255 Port Out 1\n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "EDisengage %u.%u:%u %s %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(), designReference.BaseValue(),
                          HJTypes::ToString( reportedLocation, true ),
                          message.EmergencyDisengageActive );
            }
            if ( powerModeChanged )
            {
                // Maximum Length = 50
                // "trigger PLinePwrMode 268435455.15:255 Port Out 15\n"
                LogEvent( true, "PLinePwrMode %u.%u:%u %s %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(), designReference.BaseValue(),
                          HJTypes::ToString( reportedLocation, true ),
                          message.PowerMode );
            }
            if ( powerModeLockedChanged )
            {
                // Maximum Length = 50
                // "trigger PLinePwrModeL 268435455.15:255 Port Out 1\n"
                LogEvent( true, "PLinePwrModeL %u.%u:%u %s %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(), designReference.BaseValue(),
                          HJTypes::ToString( reportedLocation, true ),
                          message.PowerModeIsLocked );
            }
        }
    }
}

void Logger::LogNotificationChange( const char* pchangeString, const ScheduledNotification& notification )
{
    // Don't log Notification changes if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    AVX3Types::NotificationID notificationID = AVX3Types::NotificationID::None;
    NotificationData::NotificationLevel notificationLevel = NotificationData::NotificationLevel::None;

    const NotificationData* pnotificationData = notification.Data();
    if ( pnotificationData != nullptr )
    {
        notificationID = pnotificationData->ID();
        notificationLevel = pnotificationData->Level();
    }
    else
    {
        // Leave as None
    }
    SystemModels::AVX3::NotificationSubCode subcode = notification.SubCode();

    static_assert( String::Length( "trigger NotifX 4095 7 7 7 7 7 7 7 1 \n" ) <= _MaximumEventLogTextLength );
    LogEvent( true, "%s %d %u %u %d %u %d %d %d %d",
              pchangeString,
              notificationID,
              subcode.AreaIndex.BaseValue(),
              subcode.ControlStationIndex.BaseValue(),
              subcode.ControlSetType,
              subcode.ControlSetIndex.BaseValue(),
              subcode.InputTarget,
              subcode.Location,
              notificationLevel,
              notification.ToDisplay() );
}

void Logger::HandleBackupPropulsionDemand( const SystemModels::AVX3::Node& sender,
                                           const AVX3Protocol::BackupPropulsionDemand& message )
{
    auto unitGUID = sender.BaseUnit().UnitGUID();
    auto nodeGUID = HJTypes::Convert::ToNodeGUID( unitGUID, sender.NodeNumber() );

    _DEBUG_ASSERT_( IsInRange( nodeGUID ) );
    if ( IsInRange( nodeGUID ) )
    {
        uint32_t foundIndex = FindMessageRecordIndex( nodeGUID, _backupPropulsionDemandRecords, _BackupPropulsionDemandSenderCount );
        if ( foundIndex == _BackupPropulsionDemandSenderCount )
        {
            // Just add the record. It can't be a change because this is the first time we've seen it.
            uint32_t firstUnusedIndex = FindFirstUnusedRecordIndex( _backupPropulsionDemandRecords, _BackupPropulsionDemandSenderCount );
            if ( _BackupPropulsionDemandSenderCount == firstUnusedIndex )
            {
                // We've seen more trusted senders than we expected.
                // This could happen if we don't properly clear our records on binding change.
                _DEBUG_ASSERT_( false );
            }
            else
            {
                _backupPropulsionDemandRecords[firstUnusedIndex].NodeGUID = nodeGUID;
                _backupPropulsionDemandRecords[firstUnusedIndex].LastMessage = message;
            }
        }
        else
        {
            bool gearboxChanged = ( message.Gearbox != _backupPropulsionDemandRecords[foundIndex].LastMessage.Gearbox );
            bool backupRequestChanged = ( message.RequestingBackup != _backupPropulsionDemandRecords[foundIndex].LastMessage.RequestingBackup );

            _backupPropulsionDemandRecords[foundIndex].LastMessage = message;

            auto nodeNumber = sender.NodeNumber();
            auto reportedLocation = sender.BaseUnit().ReportedLocation();
            auto designReference = sender.BaseUnit().DesignReference();

            if ( gearboxChanged )
            {
                static_assert( String::Length( "trigger BakGBDemand 268435455.15:255 Port Out B\n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "BakGBDemand %u.%u:%u %s %s",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(),
                          designReference.BaseValue(),
                          HJTypes::ToString( reportedLocation, true ),
                          HJTypes::ToString( message.Gearbox, true ) );
            }

            if ( backupRequestChanged )
            {
                static_assert( String::Length( "trigger RequestBackup 268435455.15:255 Port Out 1\n" ) <= _MaximumEventLogTextLength );
                LogEvent( true, "RequestBackup %u.%u:%u %s %d",
                          unitGUID.BaseValue(), nodeNumber.BaseValue(),
                          designReference.BaseValue(),
                          HJTypes::ToString( reportedLocation, true ),
                          message.RequestingBackup );
            }
        }
    }
}

void Logger::LogEvent( bool trigger, const char* pformat, ... )
{
    if ( _peventLogger != nullptr )
    {
        va_list args;
        va_start( args, pformat );

        char formattedString[_MaximumEventLogTextLength];
        int prefixLength = 0;

        if ( trigger )
        {
            // This will trigger a CANTrace of all the messages for a certain period before and after this event,
            // as well as adding this string to the Event Log
            prefixLength = HamJet::RTE::Utilities::StringHelper::Format( formattedString, _MaximumEventLogTextLength, "%s", "trigger " );
            // Just assume Format succeeded, this part will be deterministic
            _DEBUG_ASSERT_( prefixLength == 8 );
        }
        else
        {
            // This will just add this string to the Event Log
            prefixLength = HamJet::RTE::Utilities::StringHelper::Format( formattedString, _MaximumEventLogTextLength, "%s", "event " );
            // Just assume Format succeeded, this part will be deterministic
            _DEBUG_ASSERT_( prefixLength == 6 );
        }

        int messageLength = HamJet::RTE::Utilities::StringHelper::VFormat( &( formattedString[prefixLength] ),
                                                                            ( _MaximumEventLogTextLength - prefixLength ),
                                                                            pformat, args );
        if ( messageLength >= 0 )
        {
            uint32_t totalLength = prefixLength + messageLength;
            if ( totalLength >= _MaximumEventLogTextLength )
            {
                // VFormat had to truncate the string.
                // Just set the total length to the actual length so we can continue.
                totalLength = _MaximumEventLogTextLength - 1;
            }
            // Normally we'd null terminate the string, but it's going down a pipe so a newline is used.
            formattedString[totalLength] = '\n';

            _peventLogger->Write( (uint8_t*)formattedString, totalLength + 1 );
        }

        va_end( args );
    }
}

}
// namespace AVX3
