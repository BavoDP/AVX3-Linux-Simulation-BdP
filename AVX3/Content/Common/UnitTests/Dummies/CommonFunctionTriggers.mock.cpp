///
/// Mocks of the Function Triggers for AVX3 Common classes.
/// Only contains what is required to build unit tests.
/// May be added to when required.
///
/// @file CommonFunctionTriggers.mock.cpp
/// @date 27/03/2019
///

// Includes
// Trigger includes
#include "../../../Common/Interface/DIO.h"
#include "../../../Common/Interface/NotificationScheduler.h"
#include "../../../Common/Interface/GearboxDemandSTM.h"
#include "../../../Common/Interface/TimeServer.h"

// Handler includes

#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros

// Types

// External Data & Functions

// Global data

// Constant Data

// Local Data

// Local Functions

// Class Implementation

void AVX3::DIO::DIOConfigurationUpdated()
{
}

void AVX3::NotificationScheduler::NotificationAdded( const ScheduledNotification &notification )
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationHealed( const ScheduledNotification &notification )
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationAcknowledged( const ScheduledNotification &notification )
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationSuperseded( const ScheduledNotification &notification )
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationRetriggered( const ScheduledNotification &notification )
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationSilenced( const ScheduledNotification &notification )
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationReactivated( const ScheduledNotification &notification )
{
    (void)notification;
}

void AVX3::TimeServer::SystemTimeUpdated()
{
}

void AVX3::GearboxDemandSTM::SignalEmitted( HamJet::Types::HJTypes::PropulsionLineLocation location, Signal signal )
{
    (void) location;
    (void) signal;
}