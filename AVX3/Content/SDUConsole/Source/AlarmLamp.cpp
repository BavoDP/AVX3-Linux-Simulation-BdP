/// Manages the Alarm Indicators: The actual Alarm indicator
/// and the "Alarm Ack Or Silence" button availability
///
/// Consists of two adjustable indicators
///

// Includes
#include "AlarmLamp.h"
#include "LampTester.h"
#include "IlluminationManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;

// Defines

// Types

// External data

// Local data


Indicator* AlarmLamp::_palarmIndicator = nullptr;
Indicator* AlarmLamp::_palarmAckOrSilenceAvailabilityIndicator = nullptr;

bool AlarmLamp::_alarmIsActive = false;
bool AlarmLamp::_alarmAckOrSilenceIsAvailable = false;

void AlarmLamp::Init( AdjustableIndicator& alarmIndicator,
                      AdjustableIndicator& alarmAckOrSilenceAvailabilityIndicator )
{
    LampTester::AddIndicator( alarmIndicator );
    IlluminationManager::AddIndicator( alarmIndicator );


    LampTester::AddIndicator( alarmAckOrSilenceAvailabilityIndicator );
    IlluminationManager::AddIndicator( alarmAckOrSilenceAvailabilityIndicator );


    _palarmIndicator = &alarmIndicator;
    _palarmAckOrSilenceAvailabilityIndicator = &alarmAckOrSilenceAvailabilityIndicator;
}

void AlarmLamp::Tick()
{
    if ( !LampTester::TestInProgress() )
    {
        TickBinary();
    }
}

void AlarmLamp::TickBinary()
{
    if ( _palarmIndicator != nullptr )
    {
        _palarmIndicator->SetState( _alarmIsActive );
    }
    if ( _palarmAckOrSilenceAvailabilityIndicator != nullptr )
    {
        _palarmAckOrSilenceAvailabilityIndicator->SetState( _alarmAckOrSilenceIsAvailable );
    }
}
