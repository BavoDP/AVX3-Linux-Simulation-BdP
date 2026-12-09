#pragma once

#include "Notification.h"
#include "HamRTime/Collections/List.h"

#include <optional>

namespace AVX3
{
    // Provides a source of Notifications for a NotificationController. The NotificationControllers will internally
    // have a collection of INotificationGenerators, which they can use to generate the currently active set of
    // Notifications.
    class INotificationGenerator
    {
    public:

        class Iterator
        {
        public:
            constexpr Iterator( const INotificationGenerator& parent, uint32_t index ) :
                _parent( parent ),
                _index( index ) { }

            std::optional<Notification> operator*() { return _parent.Generate( *this ); }
            void operator++() { _index = _parent.MoveToNext( *this ); }
            bool operator!=( const Iterator& other ) { return _index != other._index; }

            uint32_t Index() const { return _index; }

        private:
            const INotificationGenerator& _parent;
            uint32_t _index;
        };

        // Returns an iterator to the start of the generator's collection.
        virtual Iterator NotificationsBegin() const = 0;

        // Returns an iterator to (one past) the end of the generator's collection.
        virtual Iterator NotificationsEnd() const = 0;

        // Try to generate the Notification that's currently referenced by the generator's underlying collection.
        // If the current iteration fails to decode, then return std::nullopt.
        virtual std::optional<Notification> Generate( const Iterator& iter ) const = 0;

        // Move the iterator state forward.
        // PENDING: If we implement an INotificationGenerator for the NotificationMap(s), we might need to make this function
        // non-const, as we'd only increment the index when the cycler has finished cycling.
        virtual uint32_t MoveToNext( const Iterator& iter ) const = 0;

        Iterator begin() const { return NotificationsBegin(); }
        Iterator end() const { return NotificationsEnd(); };
    };

    // Base class for an INotificationGenerator that is backed by an ErrorList. Actual Notification generation is left
    // to the inheriting class.
    template<typename ErrorListItemT>
    class ErrorListNotificationGenerator : public INotificationGenerator
    {
    public:
        ErrorListNotificationGenerator( HamJet::RTE::Collections::List<ErrorListItemT>* perrorList ) :
            _perrorList( perrorList )
        { }

        const HamJet::RTE::Collections::List<ErrorListItemT>* ErrorList() const { return _perrorList; }

        Iterator NotificationsBegin() const override { return { *this, 0 }; }
        Iterator NotificationsEnd() const override { return { *this, _perrorList->Count() }; }

        // For an ErrorList, the iterator's index is simply incremented by 1 each time we move.
        uint32_t MoveToNext( const Iterator& iter ) const override { return iter.Index() + 1; }

    protected:
        void SetErrorList( const HamJet::RTE::Collections::List<ErrorListItemT>& errorList )
        {
            _perrorList = &errorList;
        }

    private:
        const HamJet::RTE::Collections::List<ErrorListItemT>* _perrorList;
    };
}
