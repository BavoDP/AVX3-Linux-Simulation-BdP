/// NotificationIndicator.
/// Owns Sources for Notification Indicator; and is bound to a SDU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class SystemModel;
    class OperatingPosition;

    /// DisplayController.
    /// Owns Sources for Display Control, and is bound to an SDU.
    ///
    class NotificationIndicator : public SystemFunction
    {
    public:
        NotificationIndicator();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties

        // Sources
        // These Sources are MANDATORY - no need to Add them
        // Indicated Notification Sources
        Source<HamJet::Types::AVX3Types::NotificationID>& IndicatedNotification();
        Source<HamJet::Types::AVX3Types::NotificationSubCodeKey>& IndicatedNotificationSubCode();
        Source<uint8_t>& NotificationSequenceNumber();

        // Model
        // A Notification Indicator may be owned by an Operating Position *or* the top-level SystemModel
        void SetParent( OperatingPosition& parentOperatingPosition );
        void SetParentSystem( SystemModel& parentSystemModel );
        // NOTE - This may legitimately be null for Local NotificationIndicators that live at the top-level of the system model
        OperatingPosition* ParentOperatingPosition() const { return _pparentOperatingPosition; }
        void AddToModel( SystemModel& model );


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update IndicatedNotification Sources
        /// (expected from TRUSTED SDUDisplay Nodes)
        static void Update( const HamJet::Protocols::AVX3Protocol::IndicatedNotification& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// @attribute Trigger(IndicatedNotificationUpdated, Function)
        ///
        static void IndicatedNotificationUpdated( NotificationIndicator& notificationIndicator, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _indicationGroupData;
        GroupedAutoSource<HamJet::Types::AVX3Types::NotificationID>  _indicatedNotification;
        GroupedAutoSource<HamJet::Types::AVX3Types::NotificationSubCodeKey>  _indicatedNotificationSubCode;
        GroupedAutoSource<uint8_t>  _notificationSequenceNumber;

        // Model
        OperatingPosition* _pparentOperatingPosition;
        SystemModel* _pparentSystem;

    };

}
