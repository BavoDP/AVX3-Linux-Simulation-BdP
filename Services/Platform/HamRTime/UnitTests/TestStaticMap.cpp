/// Test the Static Map class.
///
/// @file   TestStaticMap.cpp
/// @date   14/08/2012
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Collections/StaticMap.h"
#include "HamRTime/Macros.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Collections;

class TestStaticMap : public testing::Test
{
protected:
    typedef StaticMap<int, bool> Simple;
    static const Simple SimpleMap[];

    typedef StaticMap<StringKeyType, uint32_t > StringKey;
    static const StringKey StringKeyMap[];

    static const StringKey StringKeyMapWithNULL[];
};

const TestStaticMap::Simple TestStaticMap::SimpleMap[] =
{
    { 1, false },
    { 2, true },
    { 4, false }
};

const TestStaticMap::StringKey TestStaticMap::StringKeyMap[] =
{
    { "Bill", 42 },
    { "Bob", 84 },
    { "Inigo Montoya", 1691 },
};

const TestStaticMap::StringKey TestStaticMap::StringKeyMapWithNULL[] =
{
    { "Bill", 42 },
    { NULL, 777 },
    { "Bob", 84 },
    { "Inigo Montoya", 1691 },
};

TEST_F( TestStaticMap, TestSimple )
{
    bool def = false;
    ASSERT_TRUE( Simple::ContainsKey( SimpleMap, NUM_ELEMS( SimpleMap ), 1 ) );
    ASSERT_FALSE( Simple::ContainsKey( SimpleMap, NUM_ELEMS( SimpleMap ), 8 ) );
    ASSERT_EQ( Simple::Find( SimpleMap, NUM_ELEMS( SimpleMap ), 2, false ), true );
    ASSERT_EQ( *Simple::Find( SimpleMap, NUM_ELEMS( SimpleMap ), 2, &def ), true );
    ASSERT_EQ( Simple::Find( SimpleMap, NUM_ELEMS( SimpleMap ), 8, true ), true );
    ASSERT_EQ( Simple::FindKey( SimpleMap, NUM_ELEMS( SimpleMap ), false, 0 ), 1 );
    ASSERT_EQ( Simple::FindKey( SimpleMap, NUM_ELEMS( SimpleMap ), true, 0 ), 2 );
}

TEST_F( TestStaticMap, TestStringKey )
{
    const char* someone = "Bob";

    ASSERT_TRUE( StringKey::ContainsKey( StringKeyMap, NUM_ELEMS( StringKeyMap ), someone ) );
    ASSERT_FALSE( StringKey::ContainsKey( StringKeyMap, NUM_ELEMS( StringKeyMap ), "Mary" ) );
    ASSERT_EQ( StringKey::Find( StringKeyMap, NUM_ELEMS( StringKeyMap ), "Bill", 69 ), 42 );
    ASSERT_EQ( *StringKey::Find( StringKeyMap, NUM_ELEMS( StringKeyMap ), "Inigo Montoya" ), 1691 );
    ASSERT_EQ( StringKey::Find( StringKeyMap, NUM_ELEMS( StringKeyMap ), "Mary", 86 ), 86 );
    ASSERT_EQ( StringKey::Find( StringKeyMap, NUM_ELEMS( StringKeyMap ), "Mary", (uint32_t *)NULL ), (uint32_t *)NULL );
    ASSERT_EQ( StringKey::FindKey( StringKeyMap, NUM_ELEMS( StringKeyMap ), 84, "Not Found" ), "Bob" );
    ASSERT_EQ( StringKey::FindKey( StringKeyMap, NUM_ELEMS( StringKeyMap ), 100, "Not Found" ), "Not Found" );
}

TEST_F( TestStaticMap, TestStringKeyNull )
{
    const char* nothing = NULL;

    ASSERT_FALSE( StringKey::ContainsKey( StringKeyMap, NUM_ELEMS( StringKeyMap ), NULL ) );
    ASSERT_FALSE( StringKey::ContainsKey( StringKeyMapWithNULL, NUM_ELEMS( StringKeyMapWithNULL ), "Mary" ) );
    ASSERT_TRUE( StringKey::ContainsKey( StringKeyMapWithNULL, NUM_ELEMS( StringKeyMapWithNULL ), "Bob" ) );
    ASSERT_TRUE( StringKey::ContainsKey( StringKeyMapWithNULL, NUM_ELEMS( StringKeyMapWithNULL ), NULL ) );
    ASSERT_EQ( StringKey::Find( StringKeyMapWithNULL, NUM_ELEMS( StringKeyMapWithNULL ), "Mary", 86 ), 86 );
    ASSERT_EQ( StringKey::Find( StringKeyMapWithNULL, NUM_ELEMS( StringKeyMapWithNULL ), "Bob", 69 ), 84 );
    ASSERT_EQ( StringKey::Find( StringKeyMapWithNULL, NUM_ELEMS( StringKeyMapWithNULL ), nothing, (uint32_t)0 ), 777 );
    ASSERT_EQ( StringKey::FindKey( StringKeyMapWithNULL, NUM_ELEMS( StringKeyMapWithNULL ), 777, "Can't Find Nothing" ), nothing );
}
