/// Remote Notification Controller
/// Owns a List Source for Remote Notification Control; and is bound to a VCU via
/// a link to a RemoteController.
///

// Includes
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;

namespace
{
    // This used to be 1s, but was increased to 2s to allow for more Notifications
    constexpr uint32_t NotificationCycleTime = 2000;
    // Apply the usual 3x grace for the timeouts
    constexpr uint32_t NotificationListExpiryTime = NotificationCycleTime * 3;
}

// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    RemoteNotificationController::RemoteNotificationController() :
        _notificationList( DiagnosticCode::NotificationList, NotificationListExpiryTime, NotificationListExpiryTime )
    { }

    void RemoteNotificationController::Tick()
    {
        // Tick RemoteNotificationController sources
        SourceEvents eventFlags;
        _notificationList.Tick( eventFlags );
        PullUpdatedTriggerIfRelevant<RemoteNotificationController>( RemoteNotificationListUpdated, *this, eventFlags );
    }

    bool RemoteNotificationController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit RemoteNotificationController sources
        return visitor.Visit( _notificationList );
    }


    // Source Updaters - Update Sources by processing incoming messages

    void RemoteNotificationController::UpdateRemoteNotificationList( const Notification& message,
                                                                     AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger,
                                                                     NotificationIsRelevantFunction& isRelevant )
    {
        auto* pparentFunction = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().RemoteController()
                                                           : nullptr;
        if ( pparentFunction != nullptr )
        {
            auto* psourceOwner = pparentFunction->RemoteNotificationController();
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents eventFlags;

                NotificationListItem item;
                item.ID = message.ID;
                item.SubCode.UnpackKey( ( NotificationSubCode::Key )message.SubCodeKey.BaseValue() );
                item.AcknowledgeRequired = message.AcknowledgeRequired;
                item.Healed = message.Healed;
                item.Superseded = message.Superseded;
                item.TriggerID = message.TriggerID;

                if ( isRelevant( item.ID, item.SubCode ) )
                {
                    psourceOwner->_notificationList.Update( item, sourceNetwork, eventFlags );

                    // Notify users of changes, ONLY if this came from the Leader
                    PullUpdatedTriggerIfRelevant<RemoteNotificationController>( RemoteNotificationListUpdated,
                                                                                *psourceOwner, eventFlags, pullTrigger );
                }
                else
                {
                    psourceOwner->_notificationList.Seen( sourceNetwork, eventFlags );
                }
            }
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
