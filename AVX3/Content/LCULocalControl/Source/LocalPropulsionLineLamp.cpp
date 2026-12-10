/// Manages the Propulsion-Line Lamps corresponding to the state of the Propulsion-Line.
/// NOTE that for the LCULocalControl the state is all read from local classes - no external comms update these Lamps directly.
///
/// Indicators include:
///    Fault indicator
///    RequestingLocal indicator
///

// Includes
#include "LampTester.h"
#include "IlluminationManager.h"
#include "LocalAvailabilityManager.h"
#include "LocalNotificationController.h"
#include "OperatingConditionManager.h"

#include "LocalPropulsionLineLamp.h"

using namespace AVX3;


// Local data
Indicator* LocalPropulsionLineLamp::_palarm = nullptr;
Indicator* LocalPropulsionLineLamp::_prequestingLocal = nullptr;

bool LocalPropulsionLineLamp::_alarmState = false;
bool LocalPropulsionLineLamp::_requestingLocalState = false;


// Class Implementation

void LocalPropulsionLineLamp::Init( AdjustableIndicator& alarmIndicator,
                                    AdjustableIndicator& requestingLocalIndicator )
{
    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( alarmIndicator );
    IlluminationManager::AddIndicator( alarmIndicator );

    LampTester::AddIndicator( requestingLocalIndicator );
    IlluminationManager::AddIndicator( requestingLocalIndicator );

    _palarm = &alarmIndicator;
    _prequestingLocal = &requestingLocalIndicator;
}

void LocalPropulsionLineLamp::Tick()
{
    // Don't update if not Operational
    if ( OperatingConditionManager::IsOperational() )
    {
        // Read the current states...
        _alarmState = LocalNotificationController::HasActiveAlarm();
        _requestingLocalState = LocalAvailabilityManager::RequestingLocal();
    }
    else
    {
        // Turn them off - won't get actioned until any running Lamp Test completes
        _alarmState = false;
        _requestingLocalState = false;
    }
    if ( !LampTester::TestInProgress() )
    {
        TickBinary();
    }
}


void LocalPropulsionLineLamp::TickBinary()
{
    if ( _palarm != nullptr )
    {
        _palarm->SetState( _alarmState );
    }
    if ( _prequestingLocal != nullptr )
    {
        _prequestingLocal->SetState( _requestingLocalState );
    }
}
