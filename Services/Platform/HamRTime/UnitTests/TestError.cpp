/// Test the Error class.
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Diagnostics/Error.h"

using namespace HamJet::RTE::Diagnostics;

class TestError : public testing::Test
{
public:
    static constexpr ErrorNo AllErrorsExcludingOK[]
    {
        ErrorNo::ErrorUnknown,
        ErrorNo::ErrorNoMem,
        ErrorNo::ErrorIllegal,
        ErrorNo::ErrorInvalid,
        ErrorNo::ErrorNoSpace,
        ErrorNo::ErrorNoEntry,
        ErrorNo::ErrorTruncated,
        ErrorNo::ErrorVersion,
        ErrorNo::ErrorTimeout,
        ErrorNo::ErrorInternal,
        ErrorNo::ErrorAgain,
        ErrorNo::ErrorAccess,
        ErrorNo::ErrorExists,
        ErrorNo::ErrorDefaulted,
        ErrorNo::ErrorNotSupported,
        ErrorNo::ErrorNotInitialised,
        ErrorNo::ErrorNoDevice,
        ErrorNo::ErrorInvalidDevice,
        ErrorNo::ErrorBatteryLow,
        ErrorNo::ErrorReadOnly,
        ErrorNo::ErrorStarted,
        ErrorNo::ErrorDevice,
        ErrorNo::ErrorUser
    };
};

TEST_F( TestError, TestDefault )
{
    const Error e;
    ASSERT_EQ( ErrorNo::ErrorOK, e.Value() );
    ASSERT_STREQ( "OK", e.What() );
    ASSERT_TRUE( e.IsOK() );
    ASSERT_FALSE( e.IsError() );
}

TEST_F( TestError, TestAllErrorsWithDefaultWhat )
{
    // OK:
    {
        const Error e{ ErrorNo::ErrorOK };
        ASSERT_EQ( ErrorNo::ErrorOK, e.Value() );
        ASSERT_STREQ( "OK", e.What() );
        ASSERT_TRUE( e.IsOK() );
        ASSERT_FALSE( e.IsError() );
    }

    // Error:
    for ( const ErrorNo errorNo : AllErrorsExcludingOK )
    {
        const Error e{ errorNo };
        ASSERT_EQ( errorNo, e.Value() );
        ASSERT_STREQ( ToFriendlyString( errorNo ), e.What() );
        ASSERT_FALSE( e.IsOK() );
        ASSERT_TRUE( e.IsError() );
    }

    // Unknown Error:
    {
        const ErrorNo unspecified = static_cast<ErrorNo>( 1000 );
        const Error e{ unspecified };
        ASSERT_EQ( unspecified, e.Value() );
        ASSERT_STREQ( "Undefined Error", e.What());
        ASSERT_FALSE( e.IsOK() );
        ASSERT_TRUE( e.IsError() );
    }
}

TEST_F( TestError, TestCustomWhat )
{
    constexpr auto& custom = "Too many Foos";
    Error e{ ErrorNo::ErrorInvalid, custom };
    ASSERT_EQ( ErrorNo::ErrorInvalid, e.Value() );
    ASSERT_STREQ( custom, e.What() );
    ASSERT_FALSE( e.IsOK() );
    ASSERT_TRUE( e.IsError() );
}

TEST_F( TestError, TestComparisonWithErrorNo )
{
    // OK:
    {
        const Error e{ ErrorNo::ErrorOK };

        ASSERT_TRUE( e == ErrorNo::ErrorOK );
        ASSERT_FALSE( e != ErrorNo::ErrorOK );

        ASSERT_TRUE( e != ErrorNo::ErrorUnknown );
        ASSERT_FALSE( e == ErrorNo::ErrorUnknown );
    }

    // Error:
    for ( const ErrorNo errorNo : AllErrorsExcludingOK )
    {
        const Error e{ errorNo };

        ASSERT_TRUE( e == errorNo );
        ASSERT_FALSE( e != errorNo );

        ASSERT_TRUE( e != ErrorNo::ErrorOK );
        ASSERT_FALSE( e == ErrorNo::ErrorOK );
    }
}
