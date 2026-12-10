/// A static class to test lamps. Lamps should add their testable Indicators on Initialisation.
/// This allows the operator to notice any malfunctioning lamps.
///

#include "LampTester.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::RTE;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

// Local data
Collections::ReferenceVector<Indicator, LampTester::_MaximumIndicatorCount> LampTester::_indicators;
Timing::ExpiryTimer LampTester::_testTimer;
AreaIndex LampTester::_area = AreaIndex::None;
ControlStationIndex LampTester::_station = ControlStationIndex::None;


// Class Implementation

void LampTester::Duration::Increment()
{
    if ( _seconds < ( Maximum - _Step ) )
    {
        _seconds += _Step;
    }
    else
    {
        _seconds = Maximum;
    }
}

void LampTester::Duration::Decrement()
{
    if ( _seconds > ( Minimum + _Step ) )
    {
        _seconds -= _Step;
    }
    else
    {
        _seconds = Minimum;
    }
}



void LampTester::AddIndicator( Indicator& indicator )
{
    // Add the indicator to our list. If there are too many it will TRACE_ASSERT.
    _indicators.Add( indicator );
}

void LampTester::EnableForStationWide( AreaIndex area, ControlStationIndex station )
{
    _area = area;
    _station = station;
}

void LampTester::DisableForStationWide()
{
    EnableForStationWide( AreaIndex::None, ControlStationIndex::None );
}


void LampTester::StartTest( uint_fast8_t seconds )
{
    // If a test is already running, this will re-start it with the new time
    _testTimer.Start( seconds * 1000uL );
}

void LampTester::CancelTest()
{
    // This will prematurely stop the test
    // If it's not running do nothing so we don't interfere with the Indicators
    if ( TestInProgress() )
    {
        _testTimer.Start( 0 );
    }
}


void LampTester::Tick()
{
    if ( _testTimer.IsRunning() )
    {
        // Record this NOW in case it changes mid-way through this code block. Admittedly it's a long-shot - but it could happen...
        const bool testCompleted = _testTimer.IsExpired();
        for ( auto& iterator : _indicators )
        {
            // Turn ON if the Test is running - and lock out everything else
            // At the end of the Test this will also turn everything OFF and unlock...
            iterator.Item().Set( !testCompleted, !testCompleted );
        }
        if ( testCompleted )
        {
            _testTimer.Stop();
        }
    }
}

void LampTester::HandleLampTestIndicationMessage( const LampTestIndication& message )
{
    if ( !IsValid( _area ) )
    {
        // Station-wide and commanded can interfere with each other - so it's one or t' other...
        return;
    }

    static_assert( LampTestIndication::AreaCapacity == LampTestIndication::ControlStationCapacity,
                    "Below loop assumes AreaCapacity == ControlStationCapacity" );
    bool testRequested = false;
    // We only care about OUR Station
    // If no Station is specified - we use ANY Station for OUR Area
    for ( uint_fast8_t i = 0; i < LampTestIndication::AreaCapacity; ++i )
    {
        if ( ( message.Area[i] == _area ) &&
             ( ( message.ControlStation[i] == _station ) || !IsValid( _station ) ) )
        {
            testRequested = true;
            break;
        }
    }

    if ( testRequested )
    {
        // SOMETHING (most probably a Vessel Controller) is conducting a LampTest... So we'll (re)start a test with the minimum duration.
        // In this usage we never expect the timer to expire, instead we're expecting the CancelTest() below to get called.
        StartTest( Duration::Minimum );
    }
    else
    {
        // This has no effect if a test is not running
        CancelTest();
    }
}


bool LampTester::HandleLampTestCommand( const LampTestParameterPairs& fields,
                                        NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( IsValid( _area ) )
    {
        // Station-wide and commanded can interfere with each other - so it's one or t' other...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
    }
    else if ( !fields.Duration.IsRelevant() )
    {
        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !IsInRange( fields.Duration.GetValue() ) ||
              ( fields.Duration.GetValue() > HJTypes::TimeIntervalShorter::FromConstant( Duration::Maximum ) ) )
    {
        // Not a valid duration...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
    }
    else
    {
        // All good! Do that thang...
        if ( fields.Duration.GetValue() == 0 )
        {
            // Anything less than a second is counted as '0' (stop test)
            CancelTest();
        }
        else
        {
            StartTest( Convert::ToInteger<uint_fast8_t>( fields.Duration.GetValue() ) );
        }
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}
