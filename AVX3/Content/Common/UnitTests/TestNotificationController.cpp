
#include "gtest/gtest.h"
#include <vector>

#include "NotificationController.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::SystemModels::AVX3;

class TestNotificationController : public testing::Test
{
};

class NotificationControllerImpl : public NotificationController
{
public:
    NotificationControllerImpl( NotificationMapItem* map, uint32_t mapCount ) :
        NotificationGenerators(),
        MapNotifications( 0, map, mapCount ),
        GeneratorNotifications( 0, nullptr ),
        _notificationMap( map ),
        _notificationMapCount( mapCount )
    { }

    NotificationControllerImpl( INotificationGenerator* generator ) :
        NotificationGenerators(),
        MapNotifications( 0, nullptr, 0 ),
        GeneratorNotifications( 0, &NotificationGenerators ),
        _notificationMap( nullptr ),
        _notificationMapCount( 0 )
    {
        NotificationGenerators.Add( *generator );
    }

    bool Update() override
    {
        if ( _notificationMap != nullptr )
        {
            return UpdateList( MapNotifications, _notificationMap, _notificationMapCount );
        }
        else if ( NotificationGenerators.Count() > 0 )
        {
            return UpdateList( GeneratorNotifications, NotificationGenerators );
        }
        return false;
    }

    bool Announce( bool changed ) override
    {
        // Not implemented, we inspect the contained lists directly instead of announcing.
        return false;
    }

    void TestCleanUpList( NotificationList& list )
    {
        CleanUpList( list );
    }

    NotificationGeneratorsVec NotificationGenerators;

    MapBasedNotificationList MapNotifications;
    GeneratorBasedNotificationList GeneratorNotifications;

private:
    const NotificationMapItem* _notificationMap;
    const uint32_t _notificationMapCount;
};

class TestNotificationGenerator : public INotificationGenerator
{
public:
    TestNotificationGenerator( const std::vector<Notification>& notifications ) :
        _notifications( notifications )
    { }

    Iterator NotificationsBegin() const override { return { *this, 0 }; }
    Iterator NotificationsEnd() const override { return { *this, _notifications.size() }; }

    // For an ErrorList, the iterator's index is simply incremented by 1 each time we move.
    uint32_t MoveToNext( const Iterator& iter ) const override { return iter.Index() + 1; }

    std::optional<Notification> Generate( const Iterator& iter ) const override
    {
        return { _notifications[iter.Index()] };
    }

private:
    const std::vector<Notification>& _notifications;
};

TEST_F( TestNotificationController, TestActiveInMap )
{
    IsPresentFunction* AlarmBackupIsPresent { []( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        isActive = true;
        return false;
    } };

    NotificationMapItem map = {
        NotificationID::AlarmBackupActivated,
        *AlarmBackupIsPresent,
        NotificationLevel::Alarm
    };

    NotificationControllerImpl controller( &map, 1 );
    ASSERT_TRUE( controller.Update() );
    ASSERT_EQ( controller.MapNotifications.Count(), 1 );

    // We shouldn't get a duplicate if we update again
    ASSERT_FALSE( controller.Update() );
    ASSERT_EQ( controller.MapNotifications.Count(), 1 );

    auto* pnotification = controller.MapNotifications.Find( NotificationID::AlarmBackupActivated );
    ASSERT_NE( pnotification, nullptr );
    ASSERT_EQ( pnotification->ID, NotificationID::AlarmBackupActivated );
    ASSERT_EQ( pnotification->State, NotificationState::Active );

    // Still Active, will not clean up
    controller.TestCleanUpList( controller.MapNotifications );
    ASSERT_EQ( controller.MapNotifications.Count(), 1 );
}

TEST_F( TestNotificationController, TestDifferentSubCodesActiveInMap )
{
    IsPresentFunction* AlarmBackupIsPresent { []( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        static int alarmCount = 0;

        isActive = true;
        bool moreToDo = false;

        if ( alarmCount == 0 )
        {
            subCodeKey = NotificationSubCode::CreateKey( HJTypes::PropulsionLineLocation::PortOuter );
            moreToDo = true;
        }
        else if ( alarmCount == 1 )
        {
            subCodeKey = NotificationSubCode::CreateKey( HJTypes::PropulsionLineLocation::StarboardOuter );
        }
        alarmCount++;

        return moreToDo;
    } };

    NotificationMapItem map = {
        NotificationID::AlarmBackupActivated,
        *AlarmBackupIsPresent,
        NotificationLevel::Alarm
    };

    NotificationControllerImpl controller( &map, 1 );
    ASSERT_TRUE( controller.Update() ) ;
    ASSERT_EQ( controller.MapNotifications.Count(), 2 );

    auto* pnotification = controller.MapNotifications.Find( NotificationID::AlarmBackupActivated );
    ASSERT_NE( pnotification, nullptr );
    ASSERT_EQ( pnotification->ID, NotificationID::AlarmBackupActivated );
    ASSERT_EQ( pnotification->State, NotificationState::Active );

    // Still Active, will not clean up
    controller.TestCleanUpList( controller.MapNotifications );
    ASSERT_EQ( controller.MapNotifications.Count(), 2 );
}

TEST_F( TestNotificationController, TestHealedInMap )
{
    IsPresentFunction* AlarmBackupIsPresent { []( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        static int alarmCount = 0;
        if ( alarmCount == 0 )
        {
            isActive = true;
        }
        alarmCount++;
        return false;
    } };

    NotificationMapItem map = {
        NotificationID::AlarmBackupActivated,
        *AlarmBackupIsPresent,
        NotificationLevel::Alarm
    };

    NotificationControllerImpl controller( &map, 1 );
    ASSERT_TRUE( controller.Update() );
    ASSERT_EQ( controller.MapNotifications.Count(), 1 );

    // We shouldn't get a duplicate if we update again
    ASSERT_TRUE( controller.Update() );
    ASSERT_EQ( controller.MapNotifications.Count(), 1 );

    auto* pnotification = controller.MapNotifications.Find( NotificationID::AlarmBackupActivated );
    ASSERT_NE( pnotification, nullptr );
    ASSERT_EQ( pnotification->ID, NotificationID::AlarmBackupActivated );
    ASSERT_EQ( pnotification->State, NotificationState::Healed );

    // Healed Notification should be cleaned up
    controller.TestCleanUpList( controller.MapNotifications );
    ASSERT_EQ( controller.MapNotifications.Count(), 0 );
}

TEST_F( TestNotificationController, TestSupersededFromMap )
{
    IsPresentFunction* AlarmBackupIsPresent { []( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                  bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        static int alarmCount = 0;

        // We have an alarm that need Ack, but the second time we see it, we set it to IsSuperseded and inactive, which
        // effectively overrides IsAckRequired so that it can heal.
        isAckRequired = true;
        isActive = true;

        if ( alarmCount == 0 )
        {
            // First time, make it active
        }
        else if ( alarmCount == 1 )
        {
            // Second time, still active, supersede it
            isSuperseded = true;
        }
        else
        {
            // Third time, set it inactive.
            isActive = false;
        }

        alarmCount++;
        return false;
    } };

    NotificationMapItem map = {
        NotificationID::AlarmBackupActivated,
        *AlarmBackupIsPresent,
        NotificationLevel::Alarm
    };

    NotificationControllerImpl controller( &map, 1 );
    ASSERT_TRUE( controller.Update() );
    ASSERT_EQ( controller.MapNotifications.Count(), 1 );

    ASSERT_TRUE( controller.Update() );
    ASSERT_EQ( controller.MapNotifications.Count(), 1 );

    ASSERT_TRUE( controller.Update() );
    ASSERT_EQ( controller.MapNotifications.Count(), 1 );

    auto* pnotification = controller.MapNotifications.Find( NotificationID::AlarmBackupActivated );
    ASSERT_NE( pnotification, nullptr );
    ASSERT_EQ( pnotification->ID, NotificationID::AlarmBackupActivated );
    ASSERT_EQ( pnotification->State, NotificationState::Healed );

    // Healed Notification should be cleaned up, even though Ack was required
    controller.TestCleanUpList( controller.MapNotifications );
    ASSERT_EQ( controller.MapNotifications.Count(), 0 );
}

TEST_F( TestNotificationController, TestActiveInGenerator )
{
    Notification backupActivated;
    backupActivated.ID = NotificationID::AlarmBackupActivated;

    std::vector<Notification> active { backupActivated };
    TestNotificationGenerator generator( active );

    NotificationControllerImpl controller( &generator );
    ASSERT_TRUE( controller.Update() ) ;
    ASSERT_EQ( controller.GeneratorNotifications.Count(), 1 );

    // We shouldn't get a duplicate if we update again
    ASSERT_FALSE( controller.Update() ) ;
    ASSERT_EQ( controller.GeneratorNotifications.Count(), 1 );

    auto* pnotification = controller.GeneratorNotifications.Find( NotificationID::AlarmBackupActivated );
    ASSERT_NE( pnotification, nullptr );
    ASSERT_EQ( pnotification->ID, NotificationID::AlarmBackupActivated );
    ASSERT_EQ( pnotification->State, NotificationState::Active );

    controller.TestCleanUpList( controller.GeneratorNotifications );
    ASSERT_EQ( controller.GeneratorNotifications.Count(), 1 );
}

TEST_F( TestNotificationController, TestHealedInGenerator )
{
    Notification backupActivated;
    backupActivated.ID = NotificationID::AlarmBackupActivated;
    backupActivated.AcknowledgeRequired = false;

    std::vector<Notification> active { backupActivated };
    TestNotificationGenerator generator( active );

    NotificationControllerImpl controller( &generator );
    ASSERT_TRUE( controller.Update() ) ;
    ASSERT_EQ( controller.GeneratorNotifications.Count(), 1 );

    active.clear();
    // The controller should heal the Notification in the list
    ASSERT_TRUE( controller.Update() ) ;
    ASSERT_EQ( controller.GeneratorNotifications.Count(), 1 );

    auto* pnotification = controller.GeneratorNotifications.Find( NotificationID::AlarmBackupActivated );
    ASSERT_NE( pnotification, nullptr );
    ASSERT_EQ( pnotification->ID, NotificationID::AlarmBackupActivated );
    ASSERT_EQ( pnotification->State, NotificationState::Healed );

    // Healed Notification should be cleaned up
    controller.TestCleanUpList( controller.GeneratorNotifications );
    ASSERT_EQ( controller.GeneratorNotifications.Count(), 0 );
}
