/// A base class for a Database of Notification Data.
/// Provides a common interface to Notifications, while allowing different implementations for different nodes.
///

#pragma once

#include <stdint.h>
#include "NotificationData.h"

#include "HJDataUtilities/Enum.h"
#include "HamRTime/Collections/StaticMap.h"
#include "AVX3Types/Types.h"

namespace AVX3
{

using NotificationToBoolMap = HamJet::RTE::Collections::StaticMap<HamJet::Types::AVX3Types::NotificationID, bool>;
using NotificationToLevelMap = HamJet::RTE::Collections::StaticMap<HamJet::Types::AVX3Types::NotificationID, HamJet::Types::AVX3Types::NotificationLevel>;

class NotificationDatabase
{

protected:
    // We don't allocate a Data entry for NotificationID::None or DEPRECATED Release1NotificationIDCount
    static const uint32_t DummyNotificationCount = 2;
    static const uint32_t NotificationCount =
        ( HamJet::Data::Utilities::Enum::Value( HamJet::Types::AVX3Types::NotificationID::NotificationIDCount )
          - DummyNotificationCount );

public:
    /// Get a Notification with a certain ID. May need to be processed later with SubCode information before displaying.
    ///
    virtual NotificationData* GetNotification( HamJet::Types::AVX3Types::NotificationID id ) = 0;

    /// Map indicating whether the subCode for a given Notification should be
    /// used to determine relevancy. If true, only Notifications where the subCode control set
    /// matches the SDU's control set will be shown.
    static const NotificationToBoolMap FilterOnSubCodeMap[NotificationCount];

    /// Map indicating whether a given Notification is associated with a fault condition that supports a reset action.
    /// PENDING - This isn't currently used for anything, consider removing
    static const NotificationToBoolMap ResetIsSupported[NotificationCount];

    /// Map indicating the NotificationLevel for each Notification.
    /// PENDING: Each of these maps are contributing ~0.5kB to the memory footprint on nodes that reference them.
    /// Each of these could be halved by the use of an EnumMap. See http://hamctl/trac/ticket/9581
    static const NotificationToLevelMap NotificationLevelMap[NotificationCount];

protected:
    /// A templated helper function to find a NotificationData object in the given Database.
    /// If not found, return the given pdefault.
    ///
    template<typename NotificationDataT>
    NotificationData* GetNotificationFromDatabase( NotificationDataT pdatabase[NotificationCount], NotificationData* pdefault,
        HamJet::Types::AVX3Types::NotificationID id )
    {
        NotificationData* pnotification = nullptr;
        if ( id == HamJet::Types::AVX3Types::NotificationID::None ||
             id == HamJet::Types::AVX3Types::NotificationID::DEPRECATEDRelease1NotificationIDCount )
        {
            // This Notification is a dummy Notification
            // return nullptr;
        }
        else
        {
            // Take the index as the value of the NotificationID given, then
            // apply an offset for each dummy Notification the ID is greater than.
            // This index should then map directly to our database array.
            auto index = static_cast<uint32_t>( id );
            if ( id > HamJet::Types::AVX3Types::NotificationID::None )
            {
                index--;
            }
            if ( id > HamJet::Types::AVX3Types::NotificationID::DEPRECATEDRelease1NotificationIDCount )
            {
                index--;
            }

            if ( ( index < 0 ) || ( index >= NotificationCount ) )
            {
                // Invalid NotificationID... Possible protocol mismatch.
                pnotification = pdefault;
            }
            else
            {
                pnotification = &( pdatabase[index] );
                if ( pnotification->ID() != id )
                {
                    // The Notification that should be here isn't the one we wanted!
                    // If we weren't in a header file we'd _DEBUG_ASSERT_ here
                    // instead, let's make it obvious we're broken so someone comes and fixes us!
                    pnotification = pdefault;
                }
            }
        }

        return pnotification;
    }
};

}
