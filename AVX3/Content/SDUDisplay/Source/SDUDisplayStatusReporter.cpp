/// SDUDisplay Status Reporter
///

// Includes
#include "HJNetworkComms/NetworkService.h"
#include "HJIdentity/NodeIdentity.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "DisplayButtonManager.h"
#include "SDUDisplayStatusReporter.h"
#include "SDUDisplayInControlTracker.h"
#include "WifiAccessPoint.h"
#include "SDUDisplay.h"

#include "DisplayNotificationManager.h"

using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Types;

RateLimitedSender SDUDisplayStatusReporter::_statusSender;
RateLimitedSender SDUDisplayStatusReporter::_indicatedNotificationSender;
uint_fast8_t SDUDisplayStatusReporter::_notificationSequenceNumber = 0;

void SDUDisplayStatusReporter::Tick()
{
    SendStatus( false );
    SendIndicatedNotification( false );
}

void SDUDisplayStatusReporter::HandleButtonAvailabilityChanged()
{
    SendStatus( true );
}

void SDUDisplayStatusReporter::HandleMainAreaScreenChanged()
{
    SendStatus( true );
}

void SDUDisplayStatusReporter::HandleIndicatedNotificationChanged()
{
    SendIndicatedNotification( true );
}

void SDUDisplayStatusReporter::SendStatus( bool changed )
{
    HJTypes::Discrete navUpAvailable = DisplayButtonManager::GetButtonAvailability( DisplayButtonManager::Button::NavUpButton );
    HJTypes::Discrete navSelectAvailable = DisplayButtonManager::GetButtonAvailability( DisplayButtonManager::Button::NavSelectButton );
    HJTypes::Discrete navDownAvailable = DisplayButtonManager::GetButtonAvailability( DisplayButtonManager::Button::NavDownButton );

    HJTypes::Discrete softAvailability[DisplayButtonManager::SoftButtonCount];

    for ( uint32_t i = 0; i < DisplayButtonManager::SoftButtonCount; i++ )
    {
        softAvailability[i] = DisplayButtonManager::GetButtonAvailability( static_cast<DisplayButtonManager::Button>( i ) );
    }

    // NOTE: Notifications *MAY* be present if we're not Operational. We can legally go into Setup with an Alarm present and indicated.
    // There's no real harm in that...

    HamJet::Protocols::AVX3Protocol::SDUDisplayStatus statusMessage( WifiAccessPoint::State(),
                                                                     navUpAvailable,
                                                                     navSelectAvailable,
                                                                     navDownAvailable,
                                                                     softAvailability, DisplayButtonManager::SoftButtonCount );

    if ( _statusSender.Send( &statusMessage, changed ) )
    {
        // PENDING: Count success
    }
    else
    {
        // PENDING: Count failure
    }
}

void SDUDisplayStatusReporter::SendIndicatedNotification( bool changed )
{
    if ( changed )
    {
        // Bump the sequence number
        _notificationSequenceNumber++;
        if ( _notificationSequenceNumber > _MaxNotificationSequenceNumber )
        {
            _notificationSequenceNumber = 0;
        }
    }

    const NotificationData* pindicatedNotification = DisplayNotificationManager::IndicatedNotification();
    auto notificationId = ( pindicatedNotification == nullptr ) ? AVX3Types::NotificationID::None
                                                                : pindicatedNotification->ID();
    auto indicatedNotificationSubCode = ( pindicatedNotification == nullptr ) ? AVX3Types::NotificationSubCodeKey::None
                                                                              : static_cast<AVX3Types::NotificationSubCodeKey>( DisplayNotificationManager::IndicatedNotificationSubCode().CreateKey() );

    // NOTE: Notifications *MAY* be present if we're not Operational. We can legally go into Setup with an Alarm present and indicated.
    // There's no real harm in that...

    HamJet::Protocols::AVX3Protocol::IndicatedNotification message( notificationId,
                                                                    _notificationSequenceNumber,
                                                                    indicatedNotificationSubCode );

    (void)_indicatedNotificationSender.Send( &message, changed );
}

