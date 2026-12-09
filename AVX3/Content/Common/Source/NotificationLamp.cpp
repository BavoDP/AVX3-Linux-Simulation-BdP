/// Manages Alarm and/or Warning notification indicators
///

// Includes
#include "NotificationLamp.h"

#include "LampTester.h"
#include "IlluminationManager.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"

using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Collections;

// Defines

// Types

// External data

// Local data
Indicator* NotificationLamp::_palarm = nullptr;
Indicator* NotificationLamp::_pwarning = nullptr;

bool NotificationLamp::_alarmState = false;
bool NotificationLamp::_warningState = false;

void NotificationLamp::Init( AdjustableIndicator& alarmIndicator,
                             AdjustableIndicator& warningIndicator )
{
    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( alarmIndicator );
    IlluminationManager::AddIndicator( alarmIndicator );

    LampTester::AddIndicator( warningIndicator );
    IlluminationManager::AddIndicator( warningIndicator );

    _palarm = &alarmIndicator;
    _pwarning = &warningIndicator;
}

void NotificationLamp::Init( AdjustableIndicator& alarmIndicator )
{
    // Store the pointer to the indicator and initialise
    LampTester::AddIndicator( alarmIndicator );
    IlluminationManager::AddIndicator( alarmIndicator );

    _palarm = &alarmIndicator;
    _pwarning = nullptr;
}

void NotificationLamp::Tick()
{
    if ( !LampTester::TestInProgress() )
    {
        TickBinary();
    }
}

void NotificationLamp::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    if ( !psignallingSTM->SubstateOfOperational( current ) )
    {
        // Not operational - turn all lamps off
        _alarmState = false;
        _warningState = false;
    }
}

// Class Implementation
void NotificationLamp::HandleRemoteNotificationListUpdated( SystemModels::AVX3::RemoteNotificationController& remoteNotificationController,
                                                  const SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( MembershipManager::IsLastSeenLeader( *remoteNotificationController.BoundUnit() ) )
    {
        // Only update notifications when the Source is Functional and we're Operational
        if ( OperatingConditionManager::IsOperational() )
        {
            auto highestActiveLevel = NotificationData::NotificationLevel::None;
            // Highest level this lamp can indicate
            const auto highestIndicationLevel = ( _pwarning == nullptr ) ? NotificationData::NotificationLevel::Warning : NotificationData::NotificationLevel::Alarm;

            // Look for the active notification level in the notification map,
            // if the highest active level reaches the highest we can indicate, look no further.
            // PENDING: This is inefficient, if the interface provided only the changed/removed item it could have the same functionality with less overhead
            for ( uint_fast8_t i = 0; ( i < remoteNotificationController.NotificationList().Value().Count() ) &&
                                      ( highestActiveLevel != highestIndicationLevel ); i++ )
            {
                if ( const auto* pnotification = remoteNotificationController.NotificationList().Value().Item( i );
                     pnotification != nullptr )
        {
                    // If not found, fallback to the lowest level = None.
                    const auto& activeLevel = StaticMap<NotificationID, NotificationData::NotificationLevel>::Find( NotificationMap, NotificationMapCount,
                                                                                                                    pnotification->ID, NotificationData::NotificationLevel::None );
                    // This comparison relies on the order of the NotificationLevel enum is from low to high severity.
                    if ( activeLevel > highestActiveLevel )
                    {
                        highestActiveLevel = activeLevel;
        }
    }
}

            SetFaultNotificationLamp( highestActiveLevel );
    }
}
}

void NotificationLamp::SetFaultNotificationLamp( NotificationData::NotificationLevel level )
{
    // These are independent of the inControl state
    if ( _pwarning == nullptr )
    {
        _alarmState = ( level == NotificationData::NotificationLevel::Alarm ) || ( level == NotificationData::NotificationLevel::Warning );
        _warningState = false;
    }
    else
    {
        _alarmState = ( level == NotificationData::NotificationLevel::Alarm );
        _warningState = ( level == NotificationData::NotificationLevel::Warning );
    }
}

void NotificationLamp::TickBinary()
{
    if ( _palarm != nullptr )
    {
        _palarm->SetState( _alarmState );
    }

    if ( _pwarning != nullptr )
    {
        _pwarning->SetState( _warningState );
    }
}
