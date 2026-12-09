#include "gtest/gtest.h"

TEST(TestGoogleTestFramework, TestTautologies) 
{
  EXPECT_EQ(1, 1);
  EXPECT_TRUE(true);
}

// The below tests exist for testing the result parsing.
// They are expected to fail in interesting ways.
/*
TEST( TestGoogleTestFramework, TestFailed )
{
    EXPECT_EQ( 1, 0 );
    EXPECT_TRUE( false );
}

TEST( TestGoogleTestFramework, TestnullptrDereference )
{
    class Getter
    {
    public:
        Getter( bool value ) : _value( value ) {}
        bool Get() { return _value; }
    private:
        bool _value;
    };

    Getter* broken = nullptr;
    EXPECT_TRUE( broken->Get() );
}

TEST( TestGoogleTestFramework, TestAbort )
{
    abort();
}
*/