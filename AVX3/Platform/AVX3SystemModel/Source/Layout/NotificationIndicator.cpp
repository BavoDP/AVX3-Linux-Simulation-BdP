/// NotificationIndicator.
/// Owns Sources for Notification Indicator, and is bound to a SDU.
///

// Includes
#include "AVX3SystemModel/Layout/NotificationIndicator.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    NotificationIndicator::NotificationIndicator() :
        _indicationGroupData(),
        _indicatedNotification( AVX3Types::DiagnosticCode::IndicatedNotification, _indicationGroupData ),
        _indicatedNotificationSubCode( AVX3Types::DiagnosticCode::IndicatedNotificationSubCode, _indicationGroupData ),
        _notificationSequenceNumber( AVX3Types::DiagnosticCode::NotificationSequenceNumber, _indicationGroupData ),
        _pparentOperatingPosition( nullptr ),
        _pparentSystem( nullptr )
    { }

    Source<NotificationID>& NotificationIndicator::IndicatedNotification()
    {
        return _indicatedNotification;
    }

    Source<NotificationSubCodeKey>& NotificationIndicator::IndicatedNotificationSubCode()
    {
        return _indicatedNotificationSubCode;
    }

    Source<uint8_t>& NotificationIndicator::NotificationSequenceNumber()
    {
        return _notificationSequenceNumber;
    }

    void NotificationIndicator::Tick()
    {
        {
            SourceEvents eventFlags;
            _indicatedNotification.Tick( eventFlags );
            _indicatedNotificationSubCode.Tick( eventFlags );
            _notificationSequenceNumber.Tick( eventFlags );

            PullUpdatedTriggerIfRelevant<NotificationIndicator>( IndicatedNotificationUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _indicationGroupData.Tick();
    }

    bool NotificationIndicator::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit DisplayController Input sources
        bool keepHosting = ( visitor.Visit( _indicatedNotification ) &&
                             visitor.Visit( _indicatedNotificationSubCode) &&
                             visitor.Visit( _notificationSequenceNumber ) );

        return keepHosting;
    }

    void NotificationIndicator::SetParent( OperatingPosition& parentOperatingPosition )
    {
        _pparentOperatingPosition = &( parentOperatingPosition );
    }

    void NotificationIndicator::AddToModel( SystemModel& model )
    {
        model.NotificationIndicators().Add( *this );
    }

    void NotificationIndicator::SetParentSystem( SystemModel& parentSystem )
    {
        _pparentSystem = &( parentSystem );
        parentSystem.SetLocalNotificationIndicator( this );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void NotificationIndicator::Update( const AVX3Protocol::IndicatedNotification& message,
                                        AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().NotificationIndicator()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_indicatedNotification.Update( message.ID, sourceNetwork, eventFlags );
            psourceOwner->_indicatedNotificationSubCode.Update( message.SubCode, sourceNetwork, eventFlags );
            psourceOwner->_notificationSequenceNumber.Update( message.SequenceNumber, sourceNetwork, eventFlags );

            // Notify users of changes to indicated notification
            PullUpdatedTriggerIfRelevant<NotificationIndicator>( IndicatedNotificationUpdated, *psourceOwner, eventFlags );
        }
    }

}
