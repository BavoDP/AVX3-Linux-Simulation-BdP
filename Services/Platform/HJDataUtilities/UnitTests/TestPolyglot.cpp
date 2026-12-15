#include "gtest/gtest.h"

#include "Dummies/MockTypes.h"
#include "HJDataUtilities/Polyglot.h"

using namespace HamJet::Data::Utilities;

namespace
{
    struct Box
    {
        virtual uint32_t Count() const = 0;
    };

    struct BoxOfCards : public Box
    {
        uint32_t Count() const override { return 52; }
    };

    struct BoxOfBees : public Box
    {
        explicit BoxOfBees( uint32_t bees ) : _bees( bees ) {}

        uint32_t Count() const override { return _bees; }

    private:
        uint32_t _bees;
    };

    struct EmptyBox : public Box
    {
        uint32_t Count() const override { return 0; }
    };

    class LuckyDip : public Polyglot<LuckyDip, Box, BoxOfCards, BoxOfBees, EmptyBox>
    {
    public:
        // Normally in LuckyDip would be a static class, but that would enforce ordering in Unit Tests.
        // So these tests will create their own instance, but do be aware that the actual state is still a shared global.
        // So these tests are *not* thread-safe, and tests cannot be run in parallel (without sandboxing).
        LuckyDip() { _builder.Destroy(); };
        ~LuckyDip() { _builder.Destroy(); };

        void PutCards()
        {
            _builder.Make<BoxOfCards>();
        }

        void PutQueenBee()
        {
            _builder.Emplace<BoxOfBees>( 1 );
        }

        void PutLargeHiveOfBees()
        {
            _builder.Emplace<BoxOfBees>( 80'000 );
        }

        void PutEmptyBox()
        {
            _builder.Make<EmptyBox>();
        }

        void DestroyBox()
        {
            _builder.Destroy();
        }
    };
}


class TestPolyglot : public testing::Test
{

};

TEST_F( TestPolyglot, TestInitialState )
{
    LuckyDip lucky;
    EXPECT_FALSE( lucky.Exists() );
}

TEST_F( TestPolyglot, TestCards )
{
    LuckyDip lucky;
    lucky.PutCards();
    EXPECT_TRUE( lucky.Exists() );
    EXPECT_EQ( 52, lucky.Instance().Count() );
}

TEST_F( TestPolyglot, TestQueenBee )
{
    LuckyDip lucky;
    lucky.PutQueenBee();
    EXPECT_TRUE( lucky.Exists() );
    EXPECT_EQ( 1, lucky.Instance().Count() );
}

TEST_F( TestPolyglot, TestWholeHive )
{
    LuckyDip lucky;
    lucky.PutLargeHiveOfBees();
    EXPECT_TRUE( lucky.Exists() );
    EXPECT_EQ( 80'000, lucky.Instance().Count() );
}

TEST_F( TestPolyglot, TestEmptyBox )
{
    LuckyDip lucky;
    lucky.PutEmptyBox();
    EXPECT_TRUE( lucky.Exists() );
    EXPECT_EQ( 0, lucky.Instance().Count() );
}

TEST_F( TestPolyglot, TestDestroy )
{
    LuckyDip lucky;
    lucky.PutLargeHiveOfBees();
    EXPECT_TRUE( lucky.Exists() );
    EXPECT_EQ( 80'000, lucky.Instance().Count() );

    // You monster...
    lucky.DestroyBox();
    EXPECT_FALSE( lucky.Exists() );
}

TEST_F( TestPolyglot, TestGlobalInterface )
{
    LuckyDip lucky;
    lucky.PutLargeHiveOfBees();

    // They've been left somewhere for someone else to find...
    // Just imagine that lucky still exists but is not in scope here...
    EXPECT_TRUE( LuckyDip::Exists() );
    EXPECT_EQ( 80'000, LuckyDip::Instance().Count() );
}