/// Generic Notification Controller
///
/// Requires:
///    * DefaultID
///    * DefaultSubCode
///    * TooManyNotificationsID
///    * Send()
///   to be defined elsewhere to make this a specific Notification Controller.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/ErrorNo.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Diagnostics/IntervalDiagnostic.h"
#include "AVX3Types/Types.h"

#include "Notification.h"
#include "NotificationGenerator.h"


// Defines & Macros

// Types

namespace AVX3
{
    // All bool reference "out" parameters are always initialised to false when the IsPresentFunction is called.
    // IsPresentFunctions can use this to optimise for line count and code size. SubCode is initialised to None.
        using IsPresentFunction =  bool( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                    bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered );

    struct NotificationMapItem
    {
        HamJet::Types::AVX3Types::NotificationID ID;
        IsPresentFunction& IsPresent;
        HamJet::Types::AVX3Types::NotificationLevel Level;
        bool IsActionDriven;
    };

    // Sized for the current requirements - which is one NotificationGenerator per electrical system interface.
    static constexpr uint32_t _MaxNotificationGenerators = 4;
    using NotificationGeneratorsVec = HamJet::RTE::Collections::ReferenceVector<const INotificationGenerator, _MaxNotificationGenerators>;

    class NotificationList : public HamJet::RTE::Collections::FixedSizeList<Notification, MaximumNotificationCountPerList>
    {
    public:

        // Contains fixed data for a particular Notification ID.
        //
        // PENDING: Ideally these fields would come directly from the NotificationDatabase. However, currently the NotificationMap
        // redundantly defines these fields for each Notification ID.
        //
        struct NotificationStaticData
        {
            HamJet::Types::AVX3Types::NotificationLevel Level;
            bool IsActionDriven;
        };

        NotificationList( uint32_t startupDelayMs ) :
            _startupDelay( startupDelayMs ),
            _startupDelayTimer( startupDelayMs ),
            _pupdateDiagnostic( nullptr )
        { }

        bool StartupDelayExpired() const { return _startupDelayTimer.IsExpired(); }
        void ClearAndReset();

        Notification* Find( uint64_t notificationKey ) const;
        Notification* Find( HamJet::Types::AVX3Types::NotificationID id ) const;
        Notification* Find( HamJet::Types::AVX3Types::NotificationID id, Notification::SubCodeKeyType subCodeKey ) const;

        // Returns true if the special TooManyNotifications Notification is already present in the list
        bool HasTooManyNotifications() const;

        // Provides the interface for NotificationLists that are backed by a NotificationMap.
        const virtual NotificationMapItem* NotificationMap() const { return nullptr; }
        virtual uint32_t NotificationMapCount() const { return 0; }

        virtual std::optional<NotificationStaticData> FindNotificationStaticData( HamJet::Types::AVX3Types::NotificationID id ) const { return std::nullopt; }

        // Provides the interface for NotificationLists that are backed by a NotificationGenerator.
        virtual NotificationGeneratorsVec* NotificationGenerators() const { return nullptr; }

        void SetUpdateDiagnostic( HamJet::RTE::Diagnostics::IntervalDiagnostic* diagnostic ) { _pupdateDiagnostic = diagnostic; }
        HamJet::RTE::Diagnostics::IntervalDiagnostic* UpdateDiagnostic() { return _pupdateDiagnostic; }

        static bool NotificationMatch( const Notification& notification, const uint64_t& keyToMatch );
        static bool NotificationMatch( const Notification& notification, const HamJet::Types::AVX3Types::NotificationID& id, const Notification::SubCodeKeyType& subCodeKey );
        static bool NotificationMatch( const Notification& notification, const HamJet::Types::AVX3Types::NotificationID& idToMatch );

    private:
        uint32_t _startupDelay;
        HamJet::RTE::Timing::ExpiryTimer _startupDelayTimer;
        HamJet::RTE::Diagnostics::IntervalDiagnostic* _pupdateDiagnostic;
    };

    class MapBasedNotificationList : public NotificationList
    {
    public:
        MapBasedNotificationList( uint32_t startupDelayMs,
                                  const NotificationMapItem* pnotificationMap,
                                  uint32_t notificationMapCount ) :
            NotificationList( startupDelayMs ),
            _pnotificationMap( pnotificationMap ),
            _notificationMapCount( notificationMapCount )
        { }

        const NotificationMapItem* NotificationMap() const override { return _pnotificationMap; }
        uint32_t NotificationMapCount() const override { return _notificationMapCount; }
        std::optional<NotificationStaticData> FindNotificationStaticData( HamJet::Types::AVX3Types::NotificationID id ) const override;

    private:
        const NotificationMapItem* FindMapItem( HamJet::Types::AVX3Types::NotificationID id ) const;

        const NotificationMapItem* _pnotificationMap;
        const uint32_t _notificationMapCount;
    };

    class GeneratorBasedNotificationList : public NotificationList
    {
    public:
        GeneratorBasedNotificationList( uint32_t startupDelayMs,
                                        NotificationGeneratorsVec* pgenerators ) :
            NotificationList( startupDelayMs ),
            _pgenerators( pgenerators )
        { }

        NotificationGeneratorsVec* NotificationGenerators() const override { return _pgenerators; }
        std::optional<NotificationStaticData> FindNotificationStaticData( HamJet::Types::AVX3Types::NotificationID id ) const override;

    private:
        NotificationGeneratorsVec* _pgenerators;
    };

    class NotificationController
    {
    public:

        NotificationController();

        ErrorNo Status;

        // All Redundancy-related faults will only trigger an alarm if they have been active for 10 seconds or more.
        // This includes: Source Redundancy; Leader Redundancy; and Propulsion-Line Power, Throttle-Actuator, and Solenoid-Control Redundancy.
        // Must be the same for all Notification Controllers so that SDU, BIU, and LCU all raise an Alarm at about the same time.
        static const uint32_t SystemRedundancyAlarmTimeout = 10000;

    protected:
        void PollOne();
        virtual bool Update() = 0;
        virtual bool Announce(bool changed) = 0;

        static bool HasActiveNotification( const NotificationList& list );
        static uint32_t ActiveNotificationCount( const NotificationList& list );
        static bool HasActiveAlarm( const NotificationList& list );
        static bool HasActiveWarning( const NotificationList& list );

        bool UpdateList( NotificationList& list, const NotificationMapItem* pmap, const uint32_t count, const uint32_t skip = 0);
        bool UpdateList( NotificationList& list, const NotificationGeneratorsVec& generators );

        static void CleanUpList( NotificationList& list );
        bool AddToList( NotificationList& list, const Notification& notification, bool treatTooManyAsChange );

        int_fast8_t _cycle;
        static const bool _Trace = false;
    };

}
