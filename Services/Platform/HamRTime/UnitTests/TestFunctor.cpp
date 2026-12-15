/// Tests the Functor implementation.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Patterns/Functor.h"
#include <stdio.h>

using namespace HamJet::RTE::Patterns;


namespace
{
    int funcHits = 0;

    void FuncTarget()
    {
        funcHits++;
    }
}


class TestFunctor : public testing::Test
{
public:
    void SetUp() override
    {
        _hits = 0;
    }

    void Target()
    {
        _hits++;
    }

protected:
    int _hits;
};

TEST_F( TestFunctor, TestCall )
{
    Functor<TestFunctor, void> fun( this, &TestFunctor::Target );

    fun();
    ASSERT_EQ( _hits, 1 );

    fun();
    ASSERT_EQ( _hits, 2 );

    fun();
    ASSERT_EQ( _hits, 3 );
}

TEST_F( TestFunctor, TestValidity )
{
    funcHits = 0;
    Function<void> func( nullptr );
    ASSERT_FALSE( func.IsValid() );
    func = Function<void>( &FuncTarget );
    ASSERT_TRUE( func.IsValid() );
    func();
    ASSERT_EQ( funcHits, 1 );
}
