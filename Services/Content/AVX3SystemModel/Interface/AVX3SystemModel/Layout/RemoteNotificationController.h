/// Remote Notification Controller
/// Owns a List Source for Remote Notification Control; and is bound to a VCU via
/// a link to a RemoteController.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3Protocol/Protocol.h"

#include "HamRTime/Patterns/Functor.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;

    /// Remote Notification Controller
    /// Owns a List Source for Remote Notification Control; and is bound to a VCU via
    /// a link to a RemoteController.
    ///
    class RemoteNotificationController : public ChildSystemFunction<RemoteController>
    {
    public:
        RemoteNotificationController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        // PENDING:(WLF:) We would like this to return const&, but that requires many other
        // things to become 'const'. Make it so at the first available opportunity...
        // See Review:(1572) http://hamctl-reviewboard/reviews/r/1572/
        using NotificationListSource = ListSource<NotificationListItem>;
        NotificationListSource& NotificationList() { return _notificationList; }
        static const uint32_t NotificationListCapacity = 120;

        // Model
        void SetParent( RemoteController& parent ) { _pparent = &(parent); }
        RemoteController* Parent() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        using NotificationIsRelevantFunction = HamJet::RTE::Patterns::Function<bool, HamJet::Types::AVX3Types::NotificationID,
            HamJet::Models::SystemModels::AVX3::NotificationSubCode>;

        /// Update Remote Notification List Sources by processing Notification messages
        /// (expected from VCUControl Nodes)
        static void UpdateRemoteNotificationList( const HamJet::Protocols::AVX3Protocol::Notification& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger, NotificationIsRelevantFunction& isRelevant );

    private:
        // Triggers

        /// Indicates, to any handlers, that the RemoteNotificationController Notification List source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(RemoteNotificationListUpdated, Function)
        ///
        static void RemoteNotificationListUpdated( RemoteNotificationController& remoteNotificationController, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        AutoListSource<NotificationListItem, NotificationListCapacity> _notificationList;
    };

}
