/// Class to manage the Active Alarm List Menu Screen in the MainScreen area
///
/// @file   ActiveAlarmListScreen.cpp
/// @date   23/01/17
///

// Includes
#include "ActiveAlarmListScreen.h"
#include "OperatingConditionManager.h"
#include "DisplayNotificationManager.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;

// Types

// External Functions & Data

// Global data

// Local data
RemoteNotificationController *ActiveAlarmListScreen::_pactiveRemoteNotificationController = nullptr;

// Constant data

// Local Functions

// Class Implementation
ActiveAlarmListScreen::ActiveAlarmListScreen() :
    _alarmListViewModel( "active_alarms", BaseListViewModel::Mode::TitleFixed, 0, false )
{
}

void ActiveAlarmListScreen::Refresh()
{
    // Populate every Refresh, this means: It will add an Alarm as soon as it is Active
    // It will remove an Alarm as soon as it isn't, even if you're still on the screen!
    Populate();
    // Refresh the ViewModels in this Screen
    _alarmListViewModel.Refresh();
}

void ActiveAlarmListScreen::EnterFromTop()
{
    _alarmListViewModel.SetCursor( 0 );
    // Let the Refresh do the Population
}

void ActiveAlarmListScreen::HandleRemoteNotificationListUpdated( RemoteNotificationController& remoteNotificationController,
        const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries) - we'll check for Functionality when we populate
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    // Only update notifications when Operational
    if ( OperatingConditionManager::IsOperational() )
    {
        _pactiveRemoteNotificationController = &remoteNotificationController;
    }
    else
    {
        // Set to nullptr when not Operational
        _pactiveRemoteNotificationController = nullptr;
    }
}

void ActiveAlarmListScreen::Populate()
{
    if ( OperatingConditionManager::IsOperational() == false )
    {
        // Don't populate with anything if we're not Operational
        _alarmListViewModel.SetItemCount( 0 );
    }
    else if ( _pactiveRemoteNotificationController == nullptr )
    {
        // No notification list
        _alarmListViewModel.SetItemCount( 0 );
    }
    else
    {
        // Fill out the view model with the elements in this list
        uint8_t activeAlarmCount = 0;
        for ( uint8_t i = 0; i < _pactiveRemoteNotificationController->NotificationList().Value().Count(); i++ )
        {
            NotificationListItem* pitem = _pactiveRemoteNotificationController->NotificationList().Value().Item( i );
            if ( pitem != nullptr )
            {
                if ( pitem->ID == HamJet::Types::AVX3Types::NotificationID::None )
                {
                    // No Notifications active
                }
                else if ( pitem->AcknowledgeRequired == false && pitem->Healed == true )
                {
                    // This Notification is on its way out
                }
                else if ( pitem->Superseded == true )
                {
                    // This Notification has been superseded by another
                }
                else if ( DisplayNotificationManager::GetNotificationLevel( pitem->ID ) != NotificationData::NotificationLevel::Alarm )
                {
                    // This Notification is not an Alarm
                }
                else
                {
                    // This is an active Alarm
                    const char* pnotificationText = DisplayNotificationManager::GetNotificationSummary( pitem->ID, pitem->SubCode );
                    if ( pnotificationText == nullptr )
                    {
                        _DEBUG_ASSERT_( false );
                        // Don't increment the alarmCount
                    }
                    else
                    {
                        _alarmListViewModel.SetText( activeAlarmCount, pnotificationText );
                        activeAlarmCount++;
                        if ( activeAlarmCount >= _alarmListViewModel.MaximumItemCount() )
                        {
                            // Don't process any more, we can't show them
                            break;
                        }
                    }
                }
            }
        }
        _alarmListViewModel.SetItemCount( activeAlarmCount );
    }
}

void ActiveAlarmListScreen::HandleNavUp()
{
    _alarmListViewModel.CursorUp();
}

void ActiveAlarmListScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the AlarmDetailsScreen for the item at index i
    if ( _alarmListViewModel.IsEmpty() )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        // PENDING: Implement Alarm Details screen
    }
}

void ActiveAlarmListScreen::HandleNavDown()
{
    _alarmListViewModel.CursorDown();
}
