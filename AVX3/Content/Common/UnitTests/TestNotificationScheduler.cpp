/// Test the AVX3 Common Notification Scheduler.
/// Used in the SDUDisplay, SDUConsole, and LCUControl.
///
/// @file   TestNotificationScheduler.cpp
/// @date   27/03/2019
///

// Includes
#include "gtest/gtest.h"

#include "NotificationScheduler.h"
#include "NotificationContract.h"
#include "Dummies/MockNotificationDatabase.mock.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using HamJet::Types::AVX3Types::NotificationID;
using HamJet::Types::AVX3Types::NotificationState;
using HamJet::Types::AVX3Types::NotificationLevel;
using HamJet::RTE::Timing::MockSystemTick;
using HamJet::Models::SystemModels::AVX3::NotificationSubCode;

class TestNotificationScheduler : public testing::Test
{
public:

    TestNotificationScheduler() :
        _scheduler( _database, false, 1 ),
        _portSubcodeKey( NotificationSubCode::CreateKey( PropulsionLineLocation::PortOuter ) ),
        _stbdSubcodeKey( NotificationSubCode::CreateKey( PropulsionLineLocation::StarboardOuter ) )
    {

        // All tests assume the source has been "found"
        _scheduler.HandleNotificationSourceFound();

        // Set up mock Notifications here...
        Initialise( _mockLocalAlarm,
                    NotificationID::AlarmLocalActivated,
                    NotificationLevel::Alarm );

        Initialise( _mockLOSRAlarm,
                    NotificationID::AlarmSystemRedundancyLost,
                    NotificationLevel::Alarm );

        Initialise( _mockPropulsionPowerAlarm,
                    NotificationID::DEPRECATEDAlarmPropulsionSystemPowerFault,
                    NotificationLevel::Alarm );

        Initialise( _mockPortBackupAlarm,
                    NotificationID::AlarmBackupActivated,
                    NotificationLevel::Alarm,
                    _portSubcodeKey );

        Initialise( _mockStbdBackupAlarm,
                    NotificationID::AlarmBackupActivated,
                    NotificationLevel::Alarm,
                    _stbdSubcodeKey );

        Initialise( _mockPortThrottleShutdownWarning,
                    NotificationID::WarnThrottleShutdown,
                    NotificationLevel::Warning,
                    _portSubcodeKey );

        Initialise( _mockStbdThrottleShutdownWarning,
                    NotificationID::WarnThrottleShutdown,
                    NotificationLevel::Warning,
                    _stbdSubcodeKey );
    }

protected:
    void CheckNone()
    {
        const NotificationData* pnotification = _scheduler.IndicatedNotification();
        EXPECT_EQ( nullptr, pnotification );
    }

    void TickAndCheckNone( bool justChanged )
    {
        MockSystemTick::Tick();
        bool notificationChanged = _scheduler.Tick();
        EXPECT_EQ( justChanged, notificationChanged );

        CheckNone();
    }

    void TickAndCheckNoneFor( uint32_t ticks, bool justChanged )
    {
        for ( uint32_t i = 0; i < ticks; i++ )
        {
            MockSystemTick::Tick();
            bool notificationChanged = _scheduler.Tick();
            ASSERT_EQ( justChanged, notificationChanged ) << "on tick " << i;
            justChanged = false;

            const NotificationData* pnotification = _scheduler.IndicatedNotification();
            // Assert rather than Expect as this is called in a loop, which causes VS to crash on
            // so many failed Expects...
            ASSERT_EQ( nullptr, pnotification ) << "on tick " << i;
        }
    }

    void TickAndCheck( Notification& mockNotification, bool justChanged )
    {
        MockSystemTick::Tick();

        bool notificationChanged = _scheduler.Tick();
        EXPECT_EQ( justChanged, notificationChanged );

        const NotificationData* pnotification = _scheduler.IndicatedNotification();
        ASSERT_NE( nullptr, pnotification );
        EXPECT_EQ( mockNotification.ID, pnotification->ID() );
        NotificationSubCode indicatedSubCode = _scheduler.IndicatedNotificationSubCode();
        NotificationSubCode expectedSubCode;
        expectedSubCode.UnpackKey( mockNotification.SubCodeKey );
        ASSERT_EQ( expectedSubCode, indicatedSubCode );
    }

    void TickAndCheckFor( Notification& mockNotification, uint32_t ticks, bool justChanged )
    {
        for ( uint32_t i = 0; i < ticks; i++ )
        {
            MockSystemTick::Tick();
            bool notificationChanged = _scheduler.Tick();
            ASSERT_EQ( justChanged, notificationChanged ) << "on tick " << i;
            justChanged = false;

            const NotificationData* pnotification = _scheduler.IndicatedNotification();
            ASSERT_NE( nullptr, pnotification ) << "on tick " << i;
            // Assert rather than Expect as this is called in a loop, which causes VS to crash on
            // so many failed Expects...
            ASSERT_EQ( mockNotification.ID, pnotification->ID() ) << "on tick " << i;
            NotificationSubCode indicatedSubCode = _scheduler.IndicatedNotificationSubCode();
            NotificationSubCode expectedSubCode;
            expectedSubCode.UnpackKey( mockNotification.SubCodeKey );
            ASSERT_EQ( expectedSubCode, indicatedSubCode ) << "on tick " << i;
        }
    }

    MockNotificationDatabase _database;
    NotificationScheduler _scheduler;

    Notification::SubCodeKeyType _portSubcodeKey;
    Notification::SubCodeKeyType _stbdSubcodeKey;

    Notification _mockLocalAlarm;
    Notification _mockLOSRAlarm;
    Notification _mockPropulsionPowerAlarm;

    Notification _mockPortBackupAlarm;
    Notification _mockStbdBackupAlarm;
    Notification _mockPortThrottleShutdownWarning;
    Notification _mockStbdThrottleShutdownWarning;

private:
    void Initialise( Notification& notification,
                     NotificationID id,
                     NotificationLevel level,
                     Notification::SubCodeKeyType subCodeKey = Notification::SubCodeKeyType( 0 ) )
    {
        notification.ID = id;
        notification.AcknowledgeRequired = ( level == NotificationLevel::Alarm );
        notification.State = NotificationState::Active;
        notification.Superseded = false;
        notification.SubCodeKey = subCodeKey;
        notification.Trigger = 0;
        notification.Level = level;
    }

};

TEST_F( TestNotificationScheduler, TestEmpty )
{
    // Do nothing and see that we get nothing...
    CheckNone();
    TickAndCheckNone( false );
}

TEST_F( TestNotificationScheduler, TestOneAlarm )
{
    _scheduler.UpdateNotification( _mockPortBackupAlarm );

    CheckNone();
    TickAndCheck( _mockPortBackupAlarm, true );
}

TEST_F( TestNotificationScheduler, TestOneAlarmSilence )
{
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheck( _mockPortBackupAlarm, true );

    _scheduler.SilenceIndicatedNotification();
    TickAndCheckNone( true );
}

TEST_F( TestNotificationScheduler, TestTwoAlarms )
{
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheck( _mockPortBackupAlarm, true );

    _scheduler.UpdateNotification( _mockLocalAlarm );

    // Goes straight to the new one.
    TickAndCheckFor( _mockLocalAlarm, NotificationContract::MinimumDisplayTime, true );

    // Back to BackupActivated as it has the higher priority
    TickAndCheck( _mockPortBackupAlarm, true );

    // Silence it, should show the next one
    _scheduler.SilenceIndicatedNotification();
    TickAndCheck( _mockLocalAlarm, true );

    // Silence that, no more left
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckNone( true );
}

TEST_F( TestNotificationScheduler, TestBackgroundEarlyExpiry )
{
    // If a Notification that can Expire (Confirmation, Guidance, Warning)
    // is not currently being shown, and it is going to Expire in the next 2s,
    // it will expire early to not be shown for less than 2s.
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    // Warnings expire after 5s, so block it with new Alarms
    _scheduler.UpdateNotification( _mockPortBackupAlarm );

    // Goes straight to the new one.
    TickAndCheckFor( _mockPortBackupAlarm, NotificationContract::MinimumDisplayTime, true );

    // Don't let it switch
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    // If it has less than 2s to go, it will Expire early.
    // Therefore after 3.001s it should have expired.
    const uint32_t BackgroundEarlyExpiryTime = 1500;
    const uint32_t TimeToCheck = ( NotificationContract::WarningExpiryTime -
                                   NotificationContract::MinimumDisplayTime -
                                   BackgroundEarlyExpiryTime + 1 );
    TickAndCheckFor( _mockStbdBackupAlarm, TimeToCheck, true );

    // Silence it, should show the Port Backup Alarm as the Throttle Shutdown should have expired
    _scheduler.SilenceIndicatedNotification();
    TickAndCheck( _mockPortBackupAlarm, true );

    // Silence that, no more left
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckNone( true );
}

TEST_F( TestNotificationScheduler, TestWarningExpiry )
{
    // If a Notification that can Expire (Confirmation, Guidance, Warning)
    // is being shown, and there's nothing else to show, it will show it for 5 seconds,
    // and then not be shown again, even if it's still present on the bus.
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );

    // Goes straight to the new one.
    TickAndCheckFor( _mockPortThrottleShutdownWarning, NotificationContract::WarningExpiryTime, true );
    TickAndCheckNone( true );

    // Still there but not re-triggered
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheckNoneFor( 1000, false );

    // Retrigger:
    _mockPortThrottleShutdownWarning.Trigger = 1;
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );

    // Retriggered:
    TickAndCheckFor( _mockPortThrottleShutdownWarning, NotificationContract::WarningExpiryTime, true );
    TickAndCheckNone( true );
}

TEST_F( TestNotificationScheduler, TestRemoveIndicatedGoesToNextImmediately )
{
    // This exposes a removal-while-iterating bug that has been fixed.
    // To replicate on a rig where it hasn't been fixed, press Backup On/Off
    // three times in a row.
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheck( _mockPortBackupAlarm, true );

    _scheduler.UpdateNotification( _mockLocalAlarm );

    TickAndCheckFor( _mockLocalAlarm, NotificationContract::MinimumDisplayTime, true );

    // Back to BackupActivated as it has the higher priority
    TickAndCheck( _mockPortBackupAlarm, true );

    // Heal and Ack to force the DisplayLevel to ToRemove
    _mockPortBackupAlarm.AcknowledgeRequired = false;
    _mockPortBackupAlarm.State = NotificationState::Healed;
    _scheduler.UpdateNotification( _mockPortBackupAlarm );

    // Should show the next one
    TickAndCheck( _mockLocalAlarm, true );
}

TEST_F( TestNotificationScheduler, TestTicket6388TripleBeep )
{
    // This is an attempt to replicate the complaint in http://hamctl/trac/ticket/6388
    // I couldn't get it to do 4, but this does 3 beeps.
    // After switching to the new scheduler and changing it to prefer the newer Notification
    // in the case where two have the same priority, it now does 2 beeps.
    _scheduler.UpdateNotification( _mockPropulsionPowerAlarm );
    TickAndCheck( _mockPropulsionPowerAlarm, true );
    _scheduler.UpdateNotification( _mockLOSRAlarm );

    TickAndCheckFor( _mockLOSRAlarm, NotificationContract::MinimumDisplayTime, true );

    // Back to PropulsionPower as it has the higher priority
    TickAndCheck( _mockPropulsionPowerAlarm, true );

    // Ack to force non-display, but still in the list
    _mockPropulsionPowerAlarm.AcknowledgeRequired = false;
    _scheduler.UpdateNotification( _mockPropulsionPowerAlarm );

    _mockLOSRAlarm.AcknowledgeRequired = false;
    _scheduler.UpdateNotification( _mockLOSRAlarm );

    // All clear but still in list
    TickAndCheckNone( true );

    // Enter Backup: All times taken from the log on the ticket
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    TickAndCheckFor( _mockStbdBackupAlarm, 48, true );
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheckFor( _mockPortBackupAlarm, 952, true );

    // Next round of updates:
    // MockStbdBackupAlarm displayed for 48ms / 3000 minimum, then reset to 0
    // MockPortBackupAlarm displayed for 952ms / 3000 minimum
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    TickAndCheckFor( _mockPortBackupAlarm, 48, false );
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheckFor( _mockPortBackupAlarm, 150, false );

    // Now the Throttle Shutdowns begin, first on Starboard:
    // MockStbdBackupAlarm displayed for 0ms / 3000 minimum
    // MockPortBackupAlarm displayed for 1150ms / 3000 minimum, then reset to 0
    // Note the Throttle Shutdown warning appearing before the
    // Backup Alarm is Healed and Acked automatically
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, 50, true );
    _mockStbdBackupAlarm.AcknowledgeRequired = false;
    _mockStbdBackupAlarm.State = NotificationState::Healed;
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    // Should still be showing Throttle Shutdown
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, 100, false );

    // Next round of updates:
    // MockPortBackupAlarm displayed for 0ms / 3000 minimum
    // MockStbdThrottleShutdownWarning displayed for 150ms / 3000 minimum
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, 100, false );
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, 50, false );
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, 50, false );

    // Now Port re-asserts Backup just before entering Throttle Shutdown:
    // MockPortBackupAlarm displayed for 0ms / 3000 minimum
    // MockStbdThrottleShutdownWarning displayed for 350ms / 3000 minimum, then reset
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, 50, false );
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 549, true );

    // Next round of updates:
    // MockPortBackupAlarm displayed for 0ms / 3000 minimum
    // MockStbdThrottleShutdownWarning displayed for 0ms / 3000 minimum
    // MockPortThrottleShutdownWarning displayed for 549ms / 3000 minimum
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 149, false );
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 100, false );
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 102, false );

    // And now both Backup Activated Alarms are healed and Ack'd:
    // Note Stbd was already done, but this is a first for Port.
    // MockPortBackupAlarm displayed for 0ms / 3000 minimum
    // MockStbdThrottleShutdownWarning displayed for 0ms / 3000 minimum
    // MockPortThrottleShutdownWarning displayed for 900ms / 3000 minimum
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 49, false );
    _mockPortBackupAlarm.AcknowledgeRequired = false;
    _mockPortBackupAlarm.State = NotificationState::Healed;
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 50, false );
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 751, false );

    // Next round of updates:
    // MockStbdThrottleShutdownWarning displayed for 0ms / 3000 minimum
    // MockPortThrottleShutdownWarning displayed for 1750ms / 3000 minimum
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 48, false );
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 953, false );

    // Next round of updates:
    // MockStbdThrottleShutdownWarning displayed for 0ms / 3000 minimum
    // MockPortThrottleShutdownWarning displayed for 2751ms / 3000 minimum
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 48, false );
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    // There are 852ms before the next Update, however the MinimumDisplayTime will be hit
    // after only 201
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 201, false );
    // But it is the same priority and is newer, so stays up
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 651, false );

    // Next round of updates, this time they're healed!
    // MockStbdThrottleShutdownWarning displayed for 0ms / 3000 minimum
    // MockPortThrottleShutdownWarning displayed for 3651ms / 3000 minimum
    _mockStbdThrottleShutdownWarning.State = NotificationState::Healed;
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );
    // Port should still be shown until it expires
    TickAndCheckFor( _mockPortThrottleShutdownWarning, 48, false );
    _mockPortThrottleShutdownWarning.State = NotificationState::Healed;
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );

    // Both are now gone (early expiry of Stbd), and stay gone for good!
    TickAndCheckNoneFor( 1000, true );
}

TEST_F( TestNotificationScheduler, TestManyAlarms )
{
    // This unit test shows the deficiency with the scheduler as it was.
    // Set up a storm of Notifications, with some Warnings thrown in for good measure.
    // All are shown as soon as they are raised.
    // Priority 67
    _scheduler.UpdateNotification( _mockPropulsionPowerAlarm );
    TickAndCheck( _mockPropulsionPowerAlarm, true );
    // Priority 90
    _scheduler.UpdateNotification( _mockLOSRAlarm );
    TickAndCheck( _mockLOSRAlarm, true );
    // Priority 142
    _scheduler.UpdateNotification( _mockLocalAlarm );
    TickAndCheck( _mockLocalAlarm, true );
    // Priority 41 (#1)
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheck( _mockPortBackupAlarm, true );
    // Priority 5 (#1)
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheck( _mockPortThrottleShutdownWarning, true );
    // Priority 41 (#2)
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    TickAndCheck( _mockStbdBackupAlarm, true );

    // Heal and Ack the Stbd Backup
    _mockStbdBackupAlarm.AcknowledgeRequired = false;
    _mockStbdBackupAlarm.State = NotificationState::Healed;
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    // Shows highest priority
    TickAndCheck( _mockPortThrottleShutdownWarning, true );

    // Then Re-trigger it
    _mockStbdBackupAlarm.AcknowledgeRequired = true;
    _mockStbdBackupAlarm.State = NotificationState::Active;
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    // Retriggered
    TickAndCheck( _mockStbdBackupAlarm, true );
    // And now a late Warning from the Throttle Shutdown
    // Priority 5 (#2)
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );

    // Most recent for MinimumDisplayTime
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, NotificationContract::MinimumDisplayTime, true );

    // Highest priority is a Warning, and the newest one is the one that's currently being shown,
    // so it will be shown until Expired.
    // ( 5 seconds total before expiry, it's been 3000 so far, so 2000 until expiry,
    //  therefore it will take the whole 3s)
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, 2000, false );

    const uint32_t DisplayBeforeSilenceTime = NotificationContract::MinimumDisplayTime + 1000;
    // Highest priority until silenced, note it picks the newest
    TickAndCheckFor( _mockStbdBackupAlarm, DisplayBeforeSilenceTime, true );

    // Silence, show next highest, in this case same priority but older
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckFor( _mockPortBackupAlarm, DisplayBeforeSilenceTime, true );

    // And again
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckFor( _mockPropulsionPowerAlarm, DisplayBeforeSilenceTime, true );

    // And again
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckFor( _mockLOSRAlarm, DisplayBeforeSilenceTime, true );

    // And again
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckFor( _mockLocalAlarm, DisplayBeforeSilenceTime, true );

    // All are now gone, and stay gone for good!
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckNoneFor( 1000, true );
}

TEST_F( TestNotificationScheduler, TestInhibit )
{
    // normal operation
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    CheckNone();
    TickAndCheck( _mockPortBackupAlarm, true );

    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheck( _mockPortThrottleShutdownWarning, true );

    // enable inhibit
    _scheduler.Inhibit( true );
    // All are now gone, and stay gone for good!
    TickAndCheckNoneFor( 500, true );

    // Should ignore any updates
    _scheduler.UpdateNotification( _mockLOSRAlarm );
    TickAndCheckNone( false );

    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheckNone( false );

    // Stop inhibit and start functioning normal
    _scheduler.Inhibit( false );

    // should be empty
    TickAndCheckNone( false );

    // normal operation. This is the same as the TestManyAlarms
    //
    // This unit test shows the deficiency with the scheduler as it was.
    // Set up a storm of Notifications, with some Warnings thrown in for good measure.
    // All are shown as soon as they are raised.
    // Priority 67
    _scheduler.UpdateNotification( _mockPropulsionPowerAlarm );
    TickAndCheck( _mockPropulsionPowerAlarm, true );
    // Priority 90
    _scheduler.UpdateNotification( _mockLOSRAlarm );
    TickAndCheck( _mockLOSRAlarm, true );
    // Priority 142
    _scheduler.UpdateNotification( _mockLocalAlarm );
    TickAndCheck( _mockLocalAlarm, true );
    // Priority 41 (#1)
    _scheduler.UpdateNotification( _mockPortBackupAlarm );
    TickAndCheck( _mockPortBackupAlarm, true );
    // Priority 5 (#1)
    _scheduler.UpdateNotification( _mockPortThrottleShutdownWarning );
    TickAndCheck( _mockPortThrottleShutdownWarning, true );
    // Priority 41 (#2)
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    TickAndCheck( _mockStbdBackupAlarm, true );

    // Heal and Ack the Stbd Backup
    _mockStbdBackupAlarm.AcknowledgeRequired = false;
    _mockStbdBackupAlarm.State = NotificationState::Healed;
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    // Shows highest priority
    TickAndCheck( _mockPortThrottleShutdownWarning, true );

    // Then Re-trigger it
    _mockStbdBackupAlarm.AcknowledgeRequired = true;
    _mockStbdBackupAlarm.State = NotificationState::Active;
    _scheduler.UpdateNotification( _mockStbdBackupAlarm );
    // Retriggered
    TickAndCheck( _mockStbdBackupAlarm, true );
    // And now a late Warning from the Throttle Shutdown
    // Priority 5 (#2)
    _scheduler.UpdateNotification( _mockStbdThrottleShutdownWarning );

    // Most recent for MinimumDisplayTime
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, NotificationContract::MinimumDisplayTime, true );

    // Highest priority is a Warning, and the newest one is the one that's currently being shown,
    // so it will be shown until Expired.
    // ( 5 seconds total before expiry, it's been 3000 so far, so 2000 until expiry,
    //  therefore it will take the whole 3s)
    TickAndCheckFor( _mockStbdThrottleShutdownWarning, 2000, false );

    const uint32_t DisplayBeforeSilenceTime = NotificationContract::MinimumDisplayTime + 1000;
    // Highest priority until silenced, note it picks the newest
    TickAndCheckFor( _mockStbdBackupAlarm, DisplayBeforeSilenceTime, true );

    // Silence, show next highest, in this case same priority but older
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckFor( _mockPortBackupAlarm, DisplayBeforeSilenceTime, true );

    // And again
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckFor( _mockPropulsionPowerAlarm, DisplayBeforeSilenceTime, true );

    // And again
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckFor( _mockLOSRAlarm, DisplayBeforeSilenceTime, true );

    // And again
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckFor( _mockLocalAlarm, DisplayBeforeSilenceTime, true );

    // All are now gone, and stay gone for good!
    _scheduler.SilenceIndicatedNotification();
    TickAndCheckNoneFor( 1000, true );

}