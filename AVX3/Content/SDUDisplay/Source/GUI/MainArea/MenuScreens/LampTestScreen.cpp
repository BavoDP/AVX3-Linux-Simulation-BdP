/// Class to manage the Lamp Test Screen in the MainScreen area
///

// Includes
#include "LampTestScreen.h"
#include "SDUDisplay.h"
#include "AVX3Protocol/PGN.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "RemoteElectionMonitor.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Data::Utilities;


// Class Implementation

LampTestScreen::LampTestScreen() :
    _lampTestDuration(),
    _lampTestIsAvailable( true )
{ }

void LampTestScreen::Refresh()
{
    if ( _lampTestTimer.IsRunning() )
    {
        // Lamp Test is currently running

        if ( _Trace && _commander.State() == GroupFunction::StateType::Error )
        {
            Trace::WriteLine( "Lamp test failed with error %d", _commander.LastError() );
        }
        if ( _Trace && _commander.State() == GroupFunction::StateType::TimedOut )
        {
            Trace::WriteLine( "Lamp test failed with timeout" );
        }

        if ( _commander.State() == GroupFunction::StateType::Error ||
             _commander.State() == GroupFunction::StateType::TimedOut ||
             _lampTestTimer.IsExpired() )
        {
            // Our 'start' Command to the Vessel Controller failed, or we've run the duration ...
            _lampTestTimer.Stop();

            // Restore the setting value
            _lampTestViewModel.SetLampTestTime( _lampTestDuration.Seconds() );
        }
        else
        {
            _lampTestViewModel.SetLampTestTime( _lampTestTimer.Remaining() / 1000 );
        }
    }
    _lampTestViewModel.SetLampTestInProgress( _lampTestTimer.IsRunning() );

    // Refresh the ViewModels in this Screen
    _lampTestViewModel.Refresh();
}

void LampTestScreen::EnterFromTop()
{
    _lampTestViewModel.SetLampTestIsAvailable( _lampTestIsAvailable );

    _lampTestViewModel.SetLampTestTime( _lampTestDuration.Seconds() );
    Refresh();
}

void  LampTestScreen::SetLampTestIsAvailable( bool value )
{
    _lampTestIsAvailable = value;
}

bool LampTestScreen::CancelRunningTest()
{
    bool canceled = false;

    if ( _lampTestTimer.IsRunning() )
    {
        // Lamp Test is currently running, cancel it
        _lampTestTimer.Stop();

        // Restore the setting value
        _lampTestViewModel.SetLampTestTime( _lampTestDuration.Seconds() );

        // Send a Command to the Leading VCU/CCU to cancel the currently running test.
        // We don't care about (or handle) the failure of this cancellation as the Leader will expire the lamp test anyway.
        StartTest( 0 );

        canceled = true;
    }

    return canceled;
}

bool LampTestScreen::StartTest( uint_fast8_t seconds )
{
    if ( !SDUDisplay::NodeRecordExists() ||
         !SDUDisplay::Context().LocalOperatingPositionIsFitted )
    {
        // Not bound to an Operating Position (and therefore, not to a Control Station either)
        // PENDING: Implement local Lamp Test for Engineering Station SDUs?
        return false;
    }

    bool success = false;

    _lampTestFields.Clear();
    _lampTestFields.Duration.SetValue( Convert::IntegerTo<HamJet::Types::HJTypes::TimeIntervalShorter>( seconds ) );
    _lampTestFields.Area.SetValue( SDUDisplay::Context().Local.AreaIndex );
    _lampTestFields.ControlStation.SetValue( SDUDisplay::Context().LocalOperatingPosition.ControlStationIndex );

    // It's not necessarily a requirement to be able to perform a lamp test using an unbound SDU,
    // but using the Remote Election Monitor here will simplify the Membership Manager interface,
    // better handle the change to having either a VCU or a CCU, and won't really hurt anything.
    const auto* pnode = RemoteElectionMonitor::RightfulLeaderNode();
    if ( pnode != nullptr )
    {
        const NodeNetworkInfo* pnetworkInfo = pnode->FirstPresentNetworkInfo();
        if ( pnetworkInfo != nullptr )
        {
            // Kill any previously running start/cancel lamp test Commands
            _commander.Cancel();

            NetworkPort* pport = NetworkService::Port( pnetworkInfo->NetworkID );

            Trace::WriteLineIf( _Trace, "Starting LampTest for area/station %u/%u to Leader at %u.%d",
                                        _lampTestFields.Area.GetValue().BaseValue(),
                                        _lampTestFields.ControlStation.GetValue().BaseValue(),
                                        pnetworkInfo->NetworkID, pnetworkInfo->Address );
            _commander.Start( HamJet::Protocols::AVX3Protocol::PGNLampTest, *pport,
                              pnetworkInfo->NetworkID, pnetworkInfo->Address, &_lampTestFields );

            success = true;
        }
        //else, Remote Leader is not reachable! - we just ignore the 'start' action for now ...
    }
    //we have no leader! - we just ignore the 'start' action for now ...

    return success;
}

void LampTestScreen::HandleNavUp()
{
    if ( CancelRunningTest() || !_lampTestIsAvailable )
    {
        return;
    }
    _lampTestDuration.Increment();
    _lampTestViewModel.SetLampTestTime( _lampTestDuration.Seconds() );
}

void LampTestScreen::HandleNavSelect()
{
    // If any test is running, cancel it and abort
    if ( CancelRunningTest() || !_lampTestIsAvailable  )
    {
        return;
    }

    // Start a lamp test (with a Command to the Vessel Controller)
    if ( StartTest( _lampTestDuration.Seconds() ) )
    {
        // Start our own local Timer to count down the test (since we don't get any feedback from the Vessel Controller)
        _lampTestTimer.Start( _lampTestDuration.Seconds() * 1000uL );
    }
    //else, we couldn't start a lamp test, so we'll just fail silently ...
}

void LampTestScreen::HandleNavDown()
{
    if ( CancelRunningTest() || !_lampTestIsAvailable )
    {
        return;
    }
    _lampTestDuration.Decrement();
    _lampTestViewModel.SetLampTestTime( _lampTestDuration.Seconds() );
}
