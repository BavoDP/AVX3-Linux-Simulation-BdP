/// Test the bit array class.
///
/// @file   TestSmartType.cpp
/// @date   30/07/07
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Patterns/SmartType.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Patterns;

class TestSmartType : public testing::Test
{
protected:
    enum ExampleEnum
    {
        VALUE1 = 0x0,
        VALUE2 = 0x42,
        VALUE3 = 0x88,
        VALUELAST
    };

    enum class ExampleEnumClass : uint8_t
    {
        VALUE1 = 0x0,
        VALUE2 = 0x42,
        VALUE3 = 0x88,
        VALUELAST
    };
};

HJ_CONTAINS_DEATH( TestSmartType );

TEST_F( TestSmartType, TestEnum )
{
    typedef SmartType<ExampleEnum, ExampleEnum::VALUE2> enum_t;
    enum_t var1;
    ASSERT_TRUE( var1 == 0x42 );
    var1 = ExampleEnum( 0x0 );
    ASSERT_TRUE( var1 == 0x0 );
    var1 = ExampleEnum::VALUE3;
    ASSERT_TRUE( var1 == 0x88 );
}

HJ_DEATH_TEST_F( TestSmartType, TestEnumClass )
{
    typedef SmartType<ExampleEnumClass, ExampleEnumClass::VALUE2> enum_t;
    enum_t var1;
    ASSERT_TRUE( var1 == ExampleEnumClass::VALUE2 );
    var1 = ExampleEnumClass::VALUE3;
    ASSERT_TRUE( var1 == ExampleEnumClass::VALUE3 );
    var1.Lock();
    ASSERT_HJ_DEBUG_ASSERTS( var1 = ExampleEnumClass::VALUE2 );
    ASSERT_TRUE( var1 == ExampleEnumClass::VALUE3 );
    enum_t var2;
    var2 = var1;
    ASSERT_TRUE( var2 == ExampleEnumClass::VALUE3 );
    var2 = ExampleEnumClass::VALUE1;
    ASSERT_TRUE( var2 == ExampleEnumClass::VALUE1 );
    var2.Default();
    ASSERT_TRUE( var2 == ExampleEnumClass::VALUE2 );

    enum_t var3 = var1;
    ASSERT_TRUE( var3 == ExampleEnumClass::VALUE3 );
    var3 = ExampleEnumClass::VALUE1;
    ASSERT_TRUE( var3 == ExampleEnumClass::VALUE1 );
    var3.Default();
    ASSERT_TRUE( var3 == ExampleEnumClass::VALUE2 );
}

TEST_F( TestSmartType, TestDefaultValue )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    t_32_50 testVariable;
    ASSERT_TRUE( testVariable == (uint32_t)50 );
    ASSERT_EQ( uint32_t( testVariable ), 50 );
    ASSERT_EQ( testVariable.IsDefaulted(), true );
}

TEST_F( TestSmartType, TestDefaulting )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    t_32_50 testVariable;
    ASSERT_TRUE( testVariable.IsLocked() == false );
    ASSERT_EQ( testVariable.IsDefaulted(), true );
    ASSERT_EQ( uint32_t( testVariable ), 50 );
    testVariable = 100;
    ASSERT_EQ( uint32_t( testVariable ), 100 );
    ASSERT_EQ( testVariable.IsDefaulted(), false );
    testVariable.Default();
    ASSERT_EQ( uint32_t( testVariable ), 50 );
    ASSERT_EQ( testVariable.IsDefaulted(), true );

    testVariable = 42;
    ASSERT_EQ( uint32_t( testVariable ), 42 );
    ASSERT_EQ( testVariable.IsDefaulted(), false );
}

TEST_F( TestSmartType, TestAssignment )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    typedef SmartType<uint32_t, 20> t_32_20;
    t_32_50 var1;
    t_32_50 var2;
    ASSERT_EQ( uint32_t( var1 ), 50 );
    ASSERT_EQ( uint32_t( var2 ), 50 );
    var1 = 70;
    ASSERT_EQ( uint32_t( var1 ), 70 );

    // Test assignment via = operator
    var2 = var1;
    ASSERT_EQ( uint32_t( var2 ), 70 );
    var1 = 30;
    var1.Lock();
    ASSERT_EQ( uint32_t( var1 ), 30 );
    var2 = var1;
    ASSERT_EQ( uint32_t( var2 ), 30 );
    var2 = 100;
    ASSERT_EQ( uint32_t( var2 ), 100 );

    // Test assignment via copy constructor
    t_32_50 var3 = var1;
    ASSERT_EQ( uint32_t( var3 ), 30 );
    var3 = 100;
    ASSERT_EQ( uint32_t( var3 ), 100 );
    ASSERT_EQ( uint32_t( var1 ), 30 );

    // Test copy constructor on SmartType with different DefaultValue...
    // Doesn't work!
    // t_32_20 var4 = var1;
    // ASSERT_EQ( uint32_t( var4 ), 30 );
    // var4 = 100;
    // ASSERT_EQ( uint32_t( var4 ), 100 );
    // ASSERT_EQ( uint32_t( var1 ), 30 );

    // Test assignment via = operator on SmartType with different DefaultValue...
    // Should work!
    t_32_20 var5;
    var5 = var1;
    ASSERT_EQ( uint32_t( var5 ), 30 );
    var5 = 100;
    ASSERT_EQ( uint32_t( var5 ), 100 );
    ASSERT_EQ( uint32_t( var1 ), 30 );
}

HJ_DEATH_TEST_F( TestSmartType, TestLocking )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    t_32_50 testVariable;
    ASSERT_TRUE( testVariable.IsLocked() == false );
    ASSERT_EQ( uint32_t( testVariable ), 50 );
    testVariable = 100;
    ASSERT_EQ( uint32_t( testVariable ), 100 );
    testVariable.Lock();
    ASSERT_EQ( uint32_t( testVariable ), 100 );
    ASSERT_HJ_DEBUG_ASSERTS( testVariable = 42 );
    ASSERT_EQ( uint32_t( testVariable ), 100 );
    ASSERT_HJ_DEBUG_ASSERTS( testVariable.Default() );
    ASSERT_EQ( uint32_t( testVariable ), 100 );
}

TEST_F( TestSmartType, TestAddition )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    typedef SmartType<uint32_t, 20> t_32_20;
    t_32_50 var1;
    t_32_50 var2;
    t_32_50 var3;
    uint32_t var4 = 20;
    t_32_20 var5;

    var3 = var1 + var2;
    ASSERT_EQ( uint32_t( var3 ), 100 );

    var3 = var1 + (uint32_t)20;
    ASSERT_EQ( uint32_t( var3 ), 70 );

    var3 = var1 + var4;
    ASSERT_EQ( uint32_t( var3 ), 70 );

    var3 = var4 + var1;
    ASSERT_EQ( uint32_t( var3 ), 70 );

    var3 = 25 + var2;
    ASSERT_EQ( uint32_t( var3 ), 75 );

    var4 = var1 + var2;
    ASSERT_EQ( var4, 100 );

    var4 += var1;
    ASSERT_EQ( var4, 150 );

    var4 = var1 + var5;
    ASSERT_EQ( var4, 70 );
}

TEST_F( TestSmartType, TestSubtraction )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    t_32_50 var1;
    t_32_50 var2;
    t_32_50 var3;
    uint32_t var4 = 20;

    var3 = var1 - var2;
    ASSERT_EQ( uint32_t( var3 ), 0 );

    var3 = var1 - (uint32_t)20;
    ASSERT_EQ( uint32_t( var3 ), 30 );

    var3 = var1 - var4;
    ASSERT_EQ( uint32_t( var3 ), 30 );

    var3 = 125 - var2;
    ASSERT_EQ( uint32_t( var3 ), 75 );

    var4 = var1 - var2;
    ASSERT_EQ( var4, 0 );

    var4 = 100;
    var4 -= var1;
    ASSERT_EQ( var4, 50 );
}

TEST_F( TestSmartType, TestMultiplication )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    t_32_50 var1;
    t_32_50 var2;
    t_32_50 var3;
    uint32_t var4 = 20;

    var3 = var1 * var2;
    ASSERT_EQ( uint32_t( var3 ), 2500 );

    var3 = var1 * (uint32_t)20;
    ASSERT_EQ( uint32_t( var3 ), 1000 );

    var3 = var1 * var4;
    ASSERT_EQ( uint32_t( var3 ), 1000 );

    var3 = var4 * var1;
    ASSERT_EQ( uint32_t( var3 ), 1000 );

    var3 = 25 * var2;
    ASSERT_EQ( uint32_t( var3 ), 1250 );

    var4 = var1 * var2;
    ASSERT_EQ( var4, 2500 );

    var4 *= var1;
    ASSERT_EQ( var4, 125000 );
}

TEST_F( TestSmartType, TestDivision )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    t_32_50 var1 = 100;
    t_32_50 var2 = 10;
    t_32_50 var3;
    uint32_t var4 = 20;

    var3 = var1 / var2;
    ASSERT_EQ( uint32_t( var3 ), 10 );

    var3 = var1 / (uint32_t)20;
    ASSERT_EQ( uint32_t( var3 ), 5 );

    var3 = var1 / var4;
    ASSERT_EQ( uint32_t( var3 ), 5 );

    var3 = var4 / var1;
    ASSERT_EQ( uint32_t( var3 ), 0 );

    var3 = 30 / var2;
    ASSERT_EQ( uint32_t( var3 ), 3 );

    var4 = var1 / var2;
    ASSERT_EQ( var4, 10 );

    var4 = 100;
    var4 /= var2;
    ASSERT_EQ( var4, 10 );
}

TEST_F( TestSmartType, TestComparison )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    t_32_50 var1 = 100;
    t_32_50 var2 = 10;
    t_32_50 var3 = 10;
    uint32_t var4 = 20;
    bool comp;

    comp = var1 > var2;
    ASSERT_EQ( comp, true );

    comp = var1 >= var2;
    ASSERT_EQ( comp, true );

    comp = var1 < var2;
    ASSERT_EQ( comp, false );

    comp = var2 > var3;
    ASSERT_EQ( comp, false );

    comp = var2 >= var3;
    ASSERT_EQ( comp, true );

    comp = var4 > var2;
    ASSERT_EQ( comp, true );

    comp = var4 >= var2;
    ASSERT_EQ( comp, true );

    comp = var1 > (uint32_t)10;
    ASSERT_EQ( comp, true );

    comp = 5 < var1;
    ASSERT_EQ( comp, true );
}

TEST_F( TestSmartType, TestBitShift )
{
    typedef SmartType<uint32_t, 50> t_32_50;
    t_32_50 var1 = 0x00010000;
    uint32_t var4;

    var4 = var1 << 8;
    ASSERT_EQ( var4, 0x01000000 );

    var4 = var1 >> 16;
    ASSERT_EQ( var4, 0x00000001 );
}
