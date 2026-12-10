/// Management of System Alarms between the AVX3 System and J1939/ISO11783 Network in an AVX XCP-based System.
///

// Includes
#include "XCPAlarmManager.h"
#include "XCPAddressManager.h"
#include "XCPOutputManager.h"
#include "XCPInputManager.h"
#include "Generated/NetworkMap.h"

#include "SystemModelManager.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "HamRTime/Utilities/StringHelper.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Utilities;
using HamJet::RTE::Collections::Blob;

using namespace HamJet::RTE::Diagnostics;


// External Functions & Data

// Global data

// Local data
SummaryNotificationDatabase XCPAlarmManager::_notificationDatabase;
XCPAlarmManager::TrackedAlarmList XCPAlarmManager::_trackedAlarmList;

Address XCPAlarmManager::_textingSource = Address::AddressNull;
Address XCPAlarmManager::_textDestination = Address::AddressNull;
uint8_t XCPAlarmManager::_nextAlarmToText;

RateLimitedSender XCPAlarmManager::_acknowledgeSender;


// Constant data

// Local Functions

// Class Implementation

void XCPAlarmManager::HandleSystemModelUpdated()
{
    // Clear the list
    _trackedAlarmList.Clear();
}


void XCPAlarmManager::TickAlarms()
{
    if ( (NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) == NoNetwork ) ||
         !OperatingConditionManager::IsOperational() )
    {
        // Not Ready - do NUFFINK!
        return;
    }

    // Send the next Alarm in the List...
    // We cycle through them ALL over a 3 second period
    static uint_fast8_t nextAlarmToSend = 0;

    if ( auto* palarm = _trackedAlarmList.Item( nextAlarmToSend ); palarm != nullptr )
    {
        Send( *palarm );
    }
    nextAlarmToSend = ( nextAlarmToSend + 1 ) % _MaxAlarms;
}

void XCPAlarmManager::TickAlarmText()
{
    // If someone has requested Alarm Text, send the next message...
    if ( _textingSource != Address::AddressNull )
    {
        auto* palarmToText = _trackedAlarmList.Item( _nextAlarmToText );
        while ( ( palarmToText != nullptr ) &&
                ( XCPAddressManager::ToAddress( palarmToText->OwnerFunction, palarmToText->OwnerInstance ) != _textingSource ) )
        {
            palarmToText = _trackedAlarmList.Item( ++_nextAlarmToText );
        }
        if ( palarmToText != nullptr )
        {
            if ( SendText( *palarmToText, _textingSource, _textDestination ) )
            {
                _nextAlarmToText++;
            }
        }
        else
        {
            _nextAlarmToText = 0;
            _textingSource = Address::AddressNull;
        }
    }
}

void XCPAlarmManager::TickAlarmAcknowledge()
{
    if ( OperatingConditionManager::IsOperational() && XCPInputManager::ExternalControlStationIsFitted() )
    {
        // Just send "Ack None" every second to prevent suffering the LOSR Alarm...
        static const NotificationSubCode dummySubCode;
        static AVX3Protocol::AlarmAcknowledge dummyMessage( AVX3Types::NotificationID::None, (AVX3Types::NotificationSubCodeKey) dummySubCode.CreateKey() );

        _acknowledgeSender.Send( &dummyMessage, false, MembershipManager::MembershipTxNetwork() );
    }
}


bool XCPAlarmManager::HandleAlarmTextRequest( NetworkPortReference sourceNetwork, Address sourceAddress,
                                              Address destinationAddress, AcknowledgementMessage& ack )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( (externalNetwork == NoNetwork) || (sourceNetwork != externalNetwork) )
    {
        // WTF? Do NOTHING! And send NO acknowledgement!
        return false;
    }

    // Default to NOT sending a ACK/NACK (if we don't recognise the Address this will be the default)
    bool responding = true;
    // Set up the Acknowledgement to be a NACK if the Request fails..
    ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

    // NOTE that a single request is directed at an XCP-Node instance, and therefore for the Text of ALL Alarms managed by that instance
    auto* pport = NetworkService::Port( externalNetwork );
    if ( ( pport->LocalAddress() == destinationAddress ) ||
         ( ( Address::AddressGlobal != destinationAddress ) && pport->AddressMatches( destinationAddress ) ) )
    {
        if ( Address::AddressNull == _textingSource )
        {
            uint_fast8_t listIndex = 0;
            auto* pfirstAlarm = _trackedAlarmList.Item( listIndex );
            while ( ( pfirstAlarm != nullptr ) &&
                    ( XCPAddressManager::ToAddress( pfirstAlarm->OwnerFunction, pfirstAlarm->OwnerInstance ) != destinationAddress ) )
            {
                pfirstAlarm = _trackedAlarmList.Item( ++listIndex );
            }
            if ( pfirstAlarm != nullptr )
            {
                // There is at least ONE Alarm for this Address
                _textingSource = destinationAddress;
                _textDestination = sourceAddress;
                _nextAlarmToText = listIndex;
            }
            else
            {
                // No Alarms for the Address!!! Please try again later...
                responding = false;
            }
        }
        else
        {
            // Please try again later...
            responding = false;
        }
    }
    else
    {
        // Unrecognised (or Global) Address - WTF??? Ignore...
    }
    // Request Handlers return "Send ACK" - i.e. 'true' to send an ACK/NACK, 'false' to send nothing beyond what the Handler sends
    return !responding;
}

void XCPAlarmManager::HandleAlarmAcknowledgeMessage( const XCProtocol::AlarmAcknowledge& message,
                                                     NetworkPortReference sourceNetwork, Address sourceAddress )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( (externalNetwork == NoNetwork) || (sourceNetwork != externalNetwork) )
    {
        // WTF? Do NOTHING!
        return;
    }

    // Try to find the Alarm in existing List
    if ( auto* palarm = _trackedAlarmList.Find( MatchAlarm, message );
         palarm != nullptr )
    {
        // Found It!!!
        if ( XCPOutputManager::XCIUIsInControl() )
        {
            // We're in-control, so now Acknowledge it - but use the Sender so the periodic sending re-sync's to this...
            AVX3Protocol::AlarmAcknowledge avxMessage( palarm->ID, (AVX3Types::NotificationSubCodeKey)palarm->SubCode.CreateKey());
            _acknowledgeSender.SendImmediately( &avxMessage, MembershipManager::MembershipTxNetwork() );
        }
        else
        {
            // We're NOT in-control :-(  Just "silence" it...
            palarm->Silenced = true;
        }
    }
}


void XCPAlarmManager::HandleRemoteNotificationListUpdated( RemoteNotificationController& owner, const SourceEvents& eventFlags )
{
    // NOTE: We  ONLY track Alarms && Warnings!!! Anything else should have been filtered out before we got to here!
    // See 'XCIUControlInterfaceSourceManager::NotificationIsRelevant()'

    if ( MembershipManager::IsLastSeenLeader( *owner.BoundUnit() ) )
    {
        // Only update notifications when the Source is Functional and we're Operational
        if ( OperatingConditionManager::IsOperational() )
        {
            for ( uint_fast8_t i = 0; ( i < owner.NotificationList().Value().Count() ); i++ )
            {
                // Is this a real notification?
                if ( auto* pnotification = owner.NotificationList().Value().Item( i );
                    ( pnotification != nullptr ) && ( pnotification->ID != AVX3Types::NotificationID::None ) )
                {
                    auto* pdata = static_cast<SummaryNotificationData*>( _notificationDatabase.GetNotification( pnotification->ID ) );
                    // Only Alarms and Warnings will get to here
                    // We filter everything else out in 'XCIUControlInterfaceSourceManager::NotificationIsRelevant()'
                    if ( pdata != nullptr )
                    {
                        // Try to find the Alarm in existing List
                        auto* palarm = _trackedAlarmList.Find( MatchAlarm, *pnotification );

                        bool cleared = ( pnotification->Healed || pnotification->Superseded );
                        bool acked = !pnotification->AcknowledgeRequired;
                        if ( palarm == nullptr )
                        {
                            // Not on the list - Must be new
                            // Only track un-cleared OR un-acknowledged Notifications!
                            if ( !cleared || !acked )
                            {
                                Trace::WriteLine( "%s: NEW Alarm! %s", __FUNCTION__, ToString( pnotification->ID ) );

                                TrackedAlarm newAlarm ( pnotification->ID, pnotification->SubCode, pdata->Level(),
                                                        pnotification->TriggerID );

                                _trackedAlarmList.Add( newAlarm );

                                // Notify
                                palarm = _trackedAlarmList.Item( _trackedAlarmList.Count() - 1 );
                                Send( *palarm );
                            }
                        }
                        else
                        {
                            bool retriggered = false;
                            palarm->TriggerID.DetectChange( retriggered, pnotification->TriggerID );
                            // Already tracked. Anything changed?
                            if ( ( palarm->Acknowledged != acked ) || ( palarm->Cleared != cleared ) || retriggered )
                            {
                                Trace::WriteLineIf( _Trace, "%s: Alarm %s CHANGED", __FUNCTION__, ToString( pnotification->ID ) );
                                palarm->Acknowledged = acked;
                                palarm->Cleared = cleared;
                                palarm->Silenced = retriggered ? false : palarm->Silenced;
                                // NOTE that we only ever SET this - we never clear it
                                palarm->Retriggered = retriggered ? true : palarm->Retriggered;

                                // Cleared and has been acknowledged - Notify and Stop tracking...
                                if ( cleared && acked )
                                {
                                    Send( *palarm );
                                    _trackedAlarmList.Remove( *palarm );
                                }
                                // else... Notify on next Tick...
                            }
                        }
                    }
                }
            }
        }
    }
}


void XCPAlarmManager::Send( const TrackedAlarm& alarm )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( externalNetwork != NoNetwork )
    {
        XCProtocol::Alarm toSend( alarm.AlarmCode(), alarm.AlarmSubcode(), alarm.Origin,
                                  // MUST be an Alarm OR a Warning - anything else is not tracked in an AVX-based System...
                                  alarm.Level == NotificationData::NotificationLevel::Alarm ? XCTypes::AlarmSeverity::Alarm
                                                                                            : XCTypes::AlarmSeverity::Warning,
                                  alarm.Acknowledged, alarm.Cleared, alarm.Silenced, alarm.Retriggered );

        Trace::WriteLineIf( _Trace, "%s: Alarm %s from %u:%u", __FUNCTION__, ToString( alarm.ID ), alarm.OwnerFunction, alarm.OwnerInstance );
        // Broadcast on External Network from the appropriate Address (which will be an XCI Address)
        if ( alarm.OwnerFunction == XCTypes::Function::ExternalControlInterface )
        {
            (void)NetworkService::Send( &toSend, externalNetwork );
        }
        else
        {
            Address source = XCPAddressManager::ToAddress( alarm.OwnerFunction, alarm.OwnerInstance );
            (void)NetworkService::SendFrom( &toSend, source, externalNetwork );
        }
    }
}

bool XCPAlarmManager::SendText( const TrackedAlarm& alarm, Address source, Address destination )
{
    auto* pdata = static_cast<SummaryNotificationData*>( _notificationDatabase.GetNotification( alarm.ID ) );
    if ( pdata != nullptr )
    {
        pdata->ProcessSubcode( alarm.SubCode );
        Blob textBlob;
        textBlob.Set( (uint8_t*)pdata->Summary(), StringHelper::Length( pdata->Summary() ) );

        XCProtocol::AlarmText toSend( alarm.AlarmCode(), alarm.AlarmSubcode(), alarm.Origin,
                                      &textBlob );
        // Send on External Network from the specified Address (which will be an XCI Address) to the thing wot asked for it
        if ( alarm.OwnerFunction == XCTypes::Function::ExternalControlInterface )
        {
            return NetworkService::Send( &toSend, NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ), destination );
        }
        else
        {
            return NetworkService::SendFrom( &toSend, source, NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ), destination );
        }
    }
    // Couldn't match to anything in the Notification Database - count as 'Sent' so we don't get stuck in a loop...
    return true;
}


bool XCPAlarmManager::MatchAlarm( const TrackedAlarm& item, const NotificationListItem& alarm )
{
    return ( item.ID == alarm.ID ) && ( item.SubCode == alarm.SubCode );
}

bool XCPAlarmManager::MatchAlarm( const TrackedAlarm& item, const XCProtocol::AlarmAcknowledge& acknowledge )
{
    return ( item.AlarmCode() == acknowledge.Code ) &&
           ( item.AlarmSubcode() == acknowledge.Subcode ) &&
           ( item.Origin == acknowledge.Origin ) &&
           ( XCPAddressManager::ToAddress( item.OwnerFunction, item.OwnerInstance ) == static_cast<Address>( acknowledge.Target.BaseValue()) );
}

bool XCPAlarmManager::MatchAlarm( const TrackedAlarm& item, const XCProtocol::SubSystemReset& reset )
{
    return ( item.AlarmCode() == reset.Code ) &&
           ( item.AlarmSubcode() == reset.Subcode ) &&
           ( item.Origin == reset.Origin ) &&
           ( XCPAddressManager::ToAddress( item.OwnerFunction, item.OwnerInstance ) == static_cast<Address>( reset.Target.BaseValue()) );
}


bool XCPAlarmManager::NotificationIsPresent( AVX3Types::NotificationID id )
{
    for ( uint_fast8_t i = 0; i < _trackedAlarmList.Count(); i++ )
    {
        if ( _trackedAlarmList.Item( i )->ID == id )
        {
            return true;
        }
    }
    return false;
}

const TrackedAlarm* XCPAlarmManager::FindAlarm( const XCProtocol::SubSystemReset& resetMessage )
{
    return _trackedAlarmList.Find( MatchAlarm, resetMessage );

}
