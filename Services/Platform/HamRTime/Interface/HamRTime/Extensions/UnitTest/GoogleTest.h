/// Contains preprocessor defines to allow unit tests to more easily test
/// usage of HamRTime Diagnostics with Google Test Framework.
///

#pragma once

#include "gtest\gtest.h"

// If a test contains death tests, these are marked by a typedef ending in *DeathTest.
// This causes the Test Framework to warn if multiple threads are running during a death test, and will run these
// test cases first! This is strongly recommended according to Google.
// Example usage:
//
// class TestBitArray : public testing::Test
// {};
// HJ_CONTAINS_DEATH( TestBitArray );
// HJ_DEATH_TEST_F( TestBitArray, TestNextOneBit )
//
// creates:
// typedef TestBitArray TestBitArrayDeathTest;
// TEST_F(TestBitArrayDeathTest, TestNextOneBit)
// as recommended.
// https://github.com/google/googletest/blob/master/googletest/docs/AdvancedGuide.md#how-to-write-a-death-test
//
// This test fixture has been marked as containing a death test in at least one test
#define HJ_CONTAINS_DEATH(test_fixture) typedef test_fixture test_fixture##DeathTest
// This test contains a death test
#define HJ_DEATH_TEST_F(test_fixture, test_name) TEST_F( test_fixture##DeathTest, test_name )

// Use these asserts to test these kinds of statements:
// bool Foo(bool value, bool condition)
// {
//     _DEBUG_ASSERT_(condition);
//     return condition ? value : false;
// }
//
// void Bar(bool condition) { _DEBUG_ASSERT(condition); }
//
// With test asserts like this:
// ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( false, Foo( true, false ) );
// ASSERT_HJ_DEBUG_ASSERTS( Bar( false ) );
//
// And both the Debug and Release behaviour will be tested correctly in their respective builds.
//

//
#ifdef NDEBUG
// IMPORTANT: If you put the statement before the value the debug assert check will always fail and you'll be confused!
#define ASSERT_HJ_DEBUG_ASSERTS_OR_EQ(value, statement) ASSERT_EQ(value, statement)
#define EXPECT_HJ_DEBUG_ASSERTS_OR_EQ(value, statement) EXPECT_EQ(value, statement)
#define ASSERT_HJ_DEBUG_ASSERTS_OR_STREQ(value, statement) ASSERT_STREQ(value, statement)
#define EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ(value, statement) EXPECT_STREQ(value, statement)
#define ASSERT_HJ_DEBUG_ASSERTS(statement) statement
#define EXPECT_HJ_DEBUG_ASSERTS(statement) statement
// These `statement`s are `(void)`ed to avoid warnings from `[[nodiscard]]` functions.
#define ASSERT_HJ_DEBUG_ASSERTS_OR_EQ_NODISCARD(value, statement) (void)statement
#define EXPECT_HJ_DEBUG_ASSERTS_OR_EQ_NODISCARD(value, statement) (void)statement
#define ASSERT_HJ_DEBUG_ASSERTS_OR_STREQ_NODISCARD(value, statement) (void)statement
#define EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ_NODISCARD(value, statement) (void)statement
#define ASSERT_HJ_DEBUG_ASSERTS_NODISCARD(statement) (void)statement
#define EXPECT_HJ_DEBUG_ASSERTS_NODISCARD(statement) (void)statement
#else
// IMPORTANT: If you put the statement before the value the debug assert check will always fail and you'll be confused!
#define ASSERT_HJ_DEBUG_ASSERTS_OR_EQ(value, statement) ASSERT_DEATH(statement, "Assertion failed");
#define EXPECT_HJ_DEBUG_ASSERTS_OR_EQ(value, statement) EXPECT_DEATH(statement, "Assertion failed");
#define ASSERT_HJ_DEBUG_ASSERTS_OR_STREQ(value, statement) ASSERT_DEATH(statement, "Assertion failed");
#define EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ(value, statement) EXPECT_DEATH(statement, "Assertion failed");
#define ASSERT_HJ_DEBUG_ASSERTS(statement) ASSERT_DEATH(statement, "Assertion failed");
#define EXPECT_HJ_DEBUG_ASSERTS(statement) EXPECT_DEATH(statement, "Assertion failed");
// These `statement`s are `(void)`ed to avoid warnings from `[[nodiscard]]` functions.
#define ASSERT_HJ_DEBUG_ASSERTS_OR_EQ_NODISCARD(value, statement) ASSERT_DEATH((void)statement, "Assertion failed");
#define EXPECT_HJ_DEBUG_ASSERTS_OR_EQ_NODISCARD(value, statement) EXPECT_DEATH((void)statement, "Assertion failed");
#define ASSERT_HJ_DEBUG_ASSERTS_OR_STREQ_NODISCARD(value, statement) ASSERT_DEATH((void)statement, "Assertion failed");
#define EXPECT_HJ_DEBUG_ASSERTS_OR_STREQ_NODISCARD(value, statement) EXPECT_DEATH((void)statement, "Assertion failed");
#define ASSERT_HJ_DEBUG_ASSERTS_NODISCARD(statement) ASSERT_DEATH((void)statement, "Assertion failed");
#define EXPECT_HJ_DEBUG_ASSERTS_NODISCARD(statement) EXPECT_DEATH((void)statement, "Assertion failed");
#endif

// This one shouldn't be used very often, as if a test can TRACE_ASSERT then it's likely that the code is broken
// However there is at least one use case
// Really [  DEATH   ] but that's not supported by the regex
#define ASSERT_HJ_TRACE_ASSERTS(statement) ASSERT_DEATH(statement, ".*")

// An extra handy range based assert
#define HJ_ASSERT_DATA_EQ(array1, array2, length) for (uint32_t _reservedi=0; _reservedi<length; _reservedi++ ) { ASSERT_EQ(array1[_reservedi], array2[_reservedi]) << "With i=" << _reservedi; }
