/// Tests the Level Diagnostic implementation.
///
/// @file   TestLevelDiagnostic.cpp
/// @date   06/03/2017
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
using namespace HamJet::RTE::Diagnostics;

namespace TestTypes
{
    enum class TestTypeEnum : uint16_t
    {
        Invalid = 0xFFFF
    };

    class TestTypeNumber
    {
    public:
        typedef uint16_t BaseT;

        static const BaseT Minimum = 1;
        static const BaseT Maximum = 65500;
    };

    bool IsValid( TestTypes::TestTypeEnum value )
    {
        return value != TestTypeEnum::Invalid;
    }

    bool IsValid( TestTypes::TestTypeNumber::BaseT value )
    {
        return TestTypeNumber::Minimum <= value && value <= TestTypeNumber::Maximum;
    }
}

class TestLevelDiagnostic : public testing::Test
{};

TEST_F( TestLevelDiagnostic, TestInitial )
{
    LevelDiagnostic level;

    ASSERT_EQ( level.CurrentValue(), 0 );
    ASSERT_EQ( level.Count(), 0 );
    ASSERT_EQ( level.Maximum(), 0 );
    ASSERT_EQ( level.Minimum(), UINT16_MAX );
    ASSERT_EQ( level.Average(), 0 );
}

TEST_F( TestLevelDiagnostic, TestOne )
{
    LevelDiagnostic level;
    TestTypes::TestTypeNumber::BaseT value = 42;

    level.Update( value );
    ASSERT_EQ( level.CurrentValue(), value );
    ASSERT_EQ( level.Count(), 1 );
    ASSERT_EQ( level.Maximum(), 42 );
    ASSERT_EQ( level.Minimum(), 42 );
    ASSERT_EQ( level.Average(), 42 );
}

TEST_F( TestLevelDiagnostic, TestOneWithValidity )
{
    LevelDiagnostic level;
    TestTypes::TestTypeNumber::BaseT value = 69;

    level.Update( value, TestTypes::IsValid );
    ASSERT_EQ( level.CurrentValue(), value );
    ASSERT_EQ( level.Count(), 1 );
    ASSERT_EQ( level.Maximum(), 69 );
    ASSERT_EQ( level.Minimum(), 69 );
    ASSERT_EQ( level.Average(), 69 );
}

TEST_F( TestLevelDiagnostic, TestMultipleWithValidity )
{
    LevelDiagnostic level;
    TestTypes::TestTypeNumber::BaseT value = 50;

    level.Update( value, TestTypes::IsValid );
    value = 100;
    level.Update( value, TestTypes::IsValid );
    value = 80;
    level.Update( value, TestTypes::IsValid );
    ASSERT_EQ( level.CurrentValue(), value );
    ASSERT_EQ( level.Count(), 3 );
    ASSERT_EQ( level.Maximum(), 100 );
    ASSERT_EQ( level.Minimum(), 50 );
    ASSERT_EQ( level.Average(), 76 );

    value = TestTypes::TestTypeNumber::Maximum + 1;
    level.Update( value, TestTypes::IsValid );
    ASSERT_EQ( level.CurrentValue(), value );
    ASSERT_EQ( level.Count(), 3 );
    ASSERT_EQ( level.Maximum(), 100 );
    ASSERT_EQ( level.Minimum(), 50 );
    ASSERT_EQ( level.Average(), 76 );
}
