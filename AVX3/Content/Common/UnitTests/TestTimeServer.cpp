/// Test the TimeServer class
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "TimeServer.h"

#include "HJHAL/Dummies/MockHAL.mock.h"
#include "HJHAL/Dummies/MockRTCDriver.h"
#include "Dummies/MockNetworkService.mock.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::Comms::Network;


// Local Functions

class TestTimeServer : public testing::Test
{
public:
    void SetUp() override
    {
        _mockRTCDriver.Invalidate();
        _isOperational = false;

        MockHAL::SetMockRTCDriver( _mockRTCDriver );
        TimeServer::Init( _IsOperational );

        _mockTime = 1566259200;
    }

protected:
    static bool _isOperational;

    static MockRTCDriver _mockRTCDriver;
    static UnixTime _mockTime;

    static void FakeTick( uint32_t seconds =1, bool withTime =true )
    {
        for ( uint32_t i = 0; i < seconds; i++ )
        {
            TimeServer::Tick();
        }
        _mockTime = _mockTime + seconds;
        if ( withTime )
        {
            HAL::SetTime( _mockTime, 69 );
        }
    }

    static void FakeSend( TimeSourceOrder order, UnixTime time, CentiSeconds fraction )
    {
        SystemTime msg( order, time, fraction );

        TimeServer::HandleSystemTime( msg, ISO11783Protocol::Address::AddressLast, 1 );
    }


    static bool MockIsOperational()
    {
        return _isOperational;
    }
    static const HamJet::RTE::Patterns::Function<bool> _IsOperational;
};

MockRTCDriver TestTimeServer::_mockRTCDriver;
bool TestTimeServer::_isOperational = false;
UnixTime TestTimeServer::_mockTime = 0;
const HamJet::RTE::Patterns::Function<bool> TestTimeServer::_IsOperational( &MockIsOperational );


// Unit Tests

TEST_F( TestTimeServer, TestSDUInvalidStartup )
{
    FakeTick( 150, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );

    TimeServer::SetOrder( TimeSourceOrder::HighestLocal );
    FakeTick( 150, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );

    _isOperational = true;
    // Starts by backing off by 8 as it's Invalid
    FakeTick( 8, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    // Rinses and repeats...
    FakeTick( 8, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );

    // Time becomes Valid
    HAL::SetTime( _mockTime, 69 );
    // Sends 60 times in celebration
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    for ( uint_fast8_t i = 0; i < 59; i++ )
    {
        FakeTick( 1 );
        EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    }
    // Now relaxes to send every minute
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
}

TEST_F( TestTimeServer, TestSDUValidStartup )
{
    TimeServer::SetOrder( TimeSourceOrder::HighestLocal );
    _isOperational = true;
    // Time becomes Valid
    HAL::SetTime( _mockTime, 69 );

    FakeTick( 3 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    // Sends another 59 times in celebration
    for ( uint_fast8_t i = 0; i < 59; i++ )
    {
        FakeTick( 1 );
        EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    }
    // Now relaxes to send every minute
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
}


TEST_F( TestTimeServer, TestTimeClientStartup )
{
    FakeTick( 150, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );

    TimeServer::SetOrder( TimeSourceOrder::Lowest );
    FakeTick( 150, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );

    _isOperational = true;
    // Starts by backing off by 8 as it's Invalid
    FakeTick( 8, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    // Rinses and repeats...
    FakeTick( 8, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );

    // Time becomes Valid all on its own...
    HAL::SetTime( _mockTime, 69 );
    // Sends NOTHING ever
    FakeTick( 150 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
}

TEST_F( TestTimeServer, TestTimeClientSync )
{
    TimeServer::SetOrder( TimeSourceOrder::Lowest );
    _isOperational = true;

    FakeTick( 4, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );

    // Time Lord sparks up
    FakeSend( TimeSourceOrder::HighestLocal, _mockTime, 69 );
    UnixTime rtcTime;
    CentiSeconds rtcFraction;
    EXPECT_TRUE( HAL::Time( rtcTime, rtcFraction ) );
    EXPECT_EQ( rtcTime, _mockTime );
    EXPECT_EQ( rtcFraction, 69 );

    // Sends NOTHING ever - even after Time Lord Expiry...
    FakeTick( 300 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
}

TEST_F( TestTimeServer, TestTimeLordsDontFight )
{
    TimeServer::SetOrder( TimeSourceOrder::HighestLocal );
    _isOperational = true;
    // Time becomes Valid
    HAL::SetTime( _mockTime, 69 );

    FakeTick( 3 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    // A valid time from the same Order as us shouldn't trigger a new Send...
    FakeSend( TimeSourceOrder::HighestLocal, _mockTime + 7, 42 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    // ... and our Time should stay the same ...
    UnixTime myTime;
    CentiSeconds myFineTime;
    EXPECT_TRUE( HAL::Time( myTime, myFineTime ) );
    EXPECT_EQ( myTime, _mockTime );
    EXPECT_EQ( myFineTime, 69 );
    // ... and we should carry on being a Time Lord
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );

    // HOWEVER, an invalid time from the same Order SHOULD trigger a Send...
    FakeSend( TimeSourceOrder::HighestLocal, UnixTime::Error, CentiSeconds::Error );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    EXPECT_TRUE( HAL::Time( myTime, myFineTime ) );
    EXPECT_EQ( myTime, _mockTime );
    EXPECT_EQ( myFineTime, 69 );
    // And then we go back to ignoring it...
    FakeSend( TimeSourceOrder::HighestLocal, _mockTime - 1, 42 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    EXPECT_TRUE( HAL::Time( myTime, myFineTime ) );
    EXPECT_EQ( myTime, _mockTime );
    EXPECT_EQ( myFineTime, 69 );
    // ... and we should carry on being a Time Lord
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
}

TEST_F( TestTimeServer, TestTimeLordsDontFightTheSequel )
{
    TimeServer::SetOrder( TimeSourceOrder::HighestLocal );
    _isOperational = true;
    // Leave Time INVALID

    FakeTick( 8, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    FakeTick( 1, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    // A valid time from the same Order as us SHOULD trigger a new Send...
    FakeSend( TimeSourceOrder::HighestLocal, _mockTime + 7, 42 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNSystemTime );
    // ... AND our Time should now be sync'ed ...
    UnixTime myTime;
    CentiSeconds myFineTime;
    EXPECT_TRUE( HAL::Time( myTime, myFineTime ) );
    EXPECT_EQ( myTime, _mockTime + 7 );
    EXPECT_EQ( myFineTime, 42 );
    // ... and we should now carry on being a Time Lord
    _mockTime = myTime;
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    // Sends another 59 times in celebration
    for ( uint_fast8_t i = 0; i < 59; i++ )
    {
        FakeTick( 1 );
        EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    }
    // Now relaxes to send every minute
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );

    // HOWEVER, ANOTHER valid time from the same Order as us SHOULDN'T trigger a new Send...
    FakeSend( TimeSourceOrder::HighestLocal, _mockTime + 9, 13 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    // ... and our Time should stay the same ...
    EXPECT_TRUE( HAL::Time( myTime, myFineTime ) );
    EXPECT_EQ( myTime, _mockTime );
    EXPECT_EQ( myFineTime, 69 );
    // ... and we should carry on being a Time Lord
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
}

TEST_F( TestTimeServer, TestLowestPriorityClientsDontFight )
{
    // When there are only Clients (TimeSourceOrder::Lowest) present on the network,
    // Clients with an invalid time will sync to the first valid time they see, but from then on
    // they will all act like little individual Lords: In terms of the internal state they will ALL
    // think they are the Time Lord, but if one does happen to Send the others will just ignore it.
    TimeServer::SetOrder( TimeSourceOrder::Lowest );
    _isOperational = true;

    FakeTick( 4, false );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );

    // Another fellow client sparks up, and no legitimate Lord is present:
    FakeSend( TimeSourceOrder::Lowest, _mockTime, 69 );
    UnixTime rtcTime;
    CentiSeconds rtcFraction;
    EXPECT_TRUE( HAL::Time( rtcTime, rtcFraction ) );
    EXPECT_EQ( rtcTime, _mockTime );
    EXPECT_EQ( rtcFraction, 69 );
    // We previously had an invalid time, so we accepted the new time from our peer.
    // Now we will act like a Lord too.
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    // Sends another 59 times in celebration
    for ( uint_fast8_t i = 0; i < 59; i++ )
    {
        FakeTick( 1 );
        EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
    }

    // HOWEVER, ANOTHER valid time from the same Order as us SHOULDN'T trigger a new Send...
    FakeSend( TimeSourceOrder::Lowest, _mockTime + 9, 13 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    // ... and our Time should stay the same ...
    UnixTime myTime;
    CentiSeconds myFineTime;
    EXPECT_TRUE( HAL::Time( myTime, myFineTime ) );
    EXPECT_EQ( myTime, _mockTime );
    EXPECT_EQ( myFineTime, 69 );
    // ... and we should carry on being a Time Lord
    FakeTick( 59 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumberInvalid );
    FakeTick( 1 );
    EXPECT_EQ( MockNetworkService::LastSentPGN(), PGNumber::PGNSystemTime );
}
