/// The Logger
///
/// Handles triggers and adds messages to the relevant log
///

#pragma once

//Includes
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Physical/Units/VesselControlUnit.h"
#include "AVX3SystemModel/Physical/Units/PropulsionControlUnit.h"
#include "AVX3SystemModel/Physical/Units/CombinedControlUnit.h"

#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"

#include "HJHAL/PipeDriver.h"

#include "ScheduledNotification.h"

namespace AVX3
{
class Logger
{
public:
    /// Initialise the Logger with the required PipeDriver.
    /// This will only be written to, not read, so the PipeDriver does not need
    /// to be configured with receive capability.
    ///
    static void Init( HamJet::Drivers::PipeDriver* peventLoggerPipe );

    /// When the SystemKey changes, we need to reset our MessageRecords so that we can track the new Nodes/Functions.
    ///
    /// @attribute Handler(BindingKeyUpdated, Function)
    ///
    static void HandleBindingKeyUpdated( HamJet::Types::HJTypes::Key32 newBindingKey );

    /// Handle a change in a Node's Faults
    ///
    /// @attribute Handler(NodeFaultsChanged, Function)
    ///
    static void HandleNodeFaultsChanged( const HamJet::Models::SystemModels::AVX3::Node& node,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    /// Handle a change in a Node's Address
    ///
    /// @attribute Handler(NodeAddressChanged, Function)
    ///
    static void HandleNodeAddressChanged( const HamJet::Models::SystemModels::AVX3::Node& node,
                                          HamJet::Protocols::ISO11783Protocol::Address newAddress,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    /// Handle a Notification being added
    /// @attribute Handler(NotificationAdded, Function)
    ///
    static void HandleNotificationAdded( const ScheduledNotification& notification );

    /// Handle a Notification being Healed
    /// @attribute Handler(NotificationHealed, Function)
    ///
    static void HandleNotificationHealed( const ScheduledNotification& notification );

    /// Handle a Notification being Acknowledged
    /// @attribute Handler(NotificationAcknowledged, Function)
    ///
    static void HandleNotificationAcknowledged( const ScheduledNotification& notification );

    /// Handle a Notification being Superseded
    /// @attribute Handler(NotificationSuperseded, Function)
    ///
    static void HandleNotificationSuperseded( const ScheduledNotification& notification );

    /// Handle a Notification being Re-triggered
    /// @attribute Handler(NotificationRetriggered, Function)
    ///
    static void HandleNotificationRetriggered( const ScheduledNotification& notification );

    /// Handle ControlSync parameter group messages.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
    ///
    static void HandleControlSyncMessage( const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// Handle RemotePropulsionDemand parameter group messages.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemotePropulsionDemand)
    ///
    static void HandleRemotePropulsionDemandMessage( const HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// Handle RemotePropulsionVectorDemand parameter group messages.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemotePropulsionVectorDemand)
    ///
    static void HandleRemotePropulsionVectorDemandMessage( const HamJet::Protocols::AVX3Protocol::RemotePropulsionVectorDemand& message,
                                                           HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// Handle BackupPropulsionDemand parameter group messages.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupPropulsionDemand)
    ///
    static void HandleBackupPropulsionDemandMessage( const HamJet::Protocols::AVX3Protocol::BackupPropulsionDemand& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// Handle Propulsion-Line Status parameter group messages.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus)
    ///
    static void HandlePropulsionLineStatusMessage( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// Handle PropulsionControlFeedback parameter group messages.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback)
    ///
    static void HandlePropulsionControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// Handle PropulsionVectorControlFeedback parameter group messages.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback)
    ///
    static void HandlePropulsionVectorControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback& message,
                                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

private:
    /// Remote Demand Common is handled by the RemotePropulsionDemand or the RemotePropulsionVectorDemand messages,
    /// depending on the Control Mode.
    ///
    static void HandleRemotePropulsionDemandCommon( const HamJet::Models::SystemModels::AVX3::Node& sender,
                                                    HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                    HamJet::Types::HJTypes::GearboxState gearboxDemand,
                                                    bool remoteBackupControllerIsActive );

    /// Gearbox Control Feedback is handled by the PropulsionControlFeedback or the PropulsionVectorControlFeedback messages,
    /// depending on the Control Mode.
    ///
    static void HandleGearboxControlFeedback( const HamJet::Models::SystemModels::AVX3::Node& sender,
                                              HamJet::Types::HJTypes::GearboxState gearbox,
                                              bool gearShiftInhibited );

    /// Handle ControlSync parameter groups.
    ///
    static void HandleControlSync( const HamJet::Models::SystemModels::AVX3::Node& sender,
                                   const HamJet::Protocols::AVX3Protocol::ControlSync& message );

    /// Handle Propulsion-Line Status parameter groups.
    ///
    static void HandlePropulsionLineStatus( const HamJet::Models::SystemModels::AVX3::Node& sender,
                                            const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message );

    /// Handle BackupPropulsionDemand parameter groups.
    ///
    static void HandleBackupPropulsionDemand( const HamJet::Models::SystemModels::AVX3::Node& sender,
                                              const HamJet::Protocols::AVX3Protocol::BackupPropulsionDemand& message );


    /// A helper function for triggering off all Notification triggers
    ///
    static void LogNotificationChange( const char* pchangeString, const ScheduledNotification& notification );

    /// Log an Event into the Event Log
    /// If trigger is true, this will also trigger a CAN Trace.
    ///
    static void LogEvent( bool trigger, const char* pformat, ... );

    /// According to the Wiki:
    /// http://hamctl/trac/wiki/SDU_LoggingTracing#Controllingtheeventlogger
    /// "event and trigger messages may have a short (up to 50 or so bytes) note attached."
    static const uint32_t _MaximumEventLogTextLength = 50;

    /// A record of a Message or set of Messages, received on any Network from a given Node.
    /// Message Records can be used to detect changes from Nodes, without using the SystemModel Sources.
    /// No assumptions are made about the type T, except that it must have a default constructor that resets
    /// everything nicely.
    template <typename T>
    struct MessageRecord
    {
    public:
        MessageRecord() : NodeGUID( HamJet::Types::HJTypes::GUID32::None ) {}

        void Reset() { NodeGUID = HamJet::Types::HJTypes::GUID32::None; LastMessage = T(); }

        HamJet::Types::HJTypes::GUID32 NodeGUID;
        T LastMessage;
    };

    /// Find the Index of the Message Record in an array of MessageRecords that matches the Node GUID given.
    /// Returns recordCount if not found.
    ///
    template <typename T>
    static uint32_t FindMessageRecordIndex( HamJet::Types::HJTypes::GUID32 nodeGUID, const MessageRecord<T>* precords, uint32_t recordCount )
    {
        // Use an impossible value for "not found"
        uint_fast8_t foundIndex = recordCount;
        if ( HamJet::Types::IsValid( nodeGUID ) )
        {
            for ( uint_fast8_t i = 0; i < recordCount; i++ )
            {
                if ( nodeGUID == precords[i].NodeGUID )
                {
                    foundIndex = i;
                    break;
                }
                else
                {
                    // Not the one we're looking for, continue
                }
            }
        }
        return foundIndex;
    }

    /// Find the Index of the first unused Message Record in an array of MessageRecords.
    /// Returns recordCount if not found.
    ///
    template <typename T>
    static uint32_t FindFirstUnusedRecordIndex( const MessageRecord<T>* precords, uint32_t recordCount )
    {
        // Use an impossible value for "not found"
        uint_fast8_t foundIndex = recordCount;
        for ( uint_fast8_t i = 0; i < recordCount; i++ )
        {
            if ( HamJet::Types::HJTypes::GUID32::None == precords[i].NodeGUID )
            {
                foundIndex = i;
                break;
            }
            else
            {
                // Not the one we're looking for, continue
            }
        }
        return foundIndex;
    }

    /// Message Records to keep track of:
    /// ControlSync: Sent by one node from each RemoteDemandController.
    static const uint32_t _ControlSyncSenderCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers;
    static MessageRecord<HamJet::Protocols::AVX3Protocol::ControlSync> _controlSyncRecords[_ControlSyncSenderCount];

    /// RemotePropulsionDemand: Sent by one node from each RemoteDemandController.
    /// There is one for each Propulsion-Line. These will be mapped by PropulsionLineIndex.
    static const uint32_t _RemotePropulsionDemandCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines;
    struct RemoteDemandsCommon
    {
        RemoteDemandsCommon()
        {
            for ( uint_fast8_t i = 0; i < _RemotePropulsionDemandCount; i++ )
            {
                GearboxDemand[i] = HamJet::Types::HJTypes::GearboxState::Unknown;
                RemoteBackupControllerIsActive[i] = false;
                Seen[i] = false;
            }
        }

        HamJet::Types::HJTypes::GearboxState GearboxDemand[_RemotePropulsionDemandCount];
        bool RemoteBackupControllerIsActive[_RemotePropulsionDemandCount];
        bool Seen[_RemotePropulsionDemandCount];
    };

    static const uint32_t _RemotePropulsionDemandSenderCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers;
    static MessageRecord<RemoteDemandsCommon> _remoteDemandCommonRecords[_RemotePropulsionDemandSenderCount];

    /// Backup Propulsion Demand: Sent by the Backup Control Node from each Propulsion-Line
    static const uint32_t _BackupPropulsionDemandSenderCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines;
    static MessageRecord<HamJet::Protocols::AVX3Protocol::BackupPropulsionDemand> _backupPropulsionDemandRecords[_BackupPropulsionDemandSenderCount];

    /// Propulsion-Line Status: Sent by both nodes from each Propulsion-Line
    static const uint32_t _PropulsionLineStatusSenderCount = ( 2 * HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines );
    static MessageRecord<HamJet::Protocols::AVX3Protocol::PropulsionLineStatus> _propulsionLineStatusRecords[_PropulsionLineStatusSenderCount];

    /// Propulsion Gearbox Control Feedback: Sent by both nodes from each Propulsion-Line
    struct PropulsionGearboxFeedback
    {
        HamJet::Types::HJTypes::GearboxState GearboxFeedback = HamJet::Types::HJTypes::GearboxState::Unknown;
        bool GearShiftInhibited = false;
    };

    static const uint32_t _PropulsionControlFeedbackSenderCount = ( 2 * HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines );
    static MessageRecord<PropulsionGearboxFeedback> _controlFeedbackRecords[_PropulsionControlFeedbackSenderCount];

    /// The pipe to send Event Log information
    static HamJet::Drivers::PipeDriver* _peventLogger;

};

}
// namespace AVX3
