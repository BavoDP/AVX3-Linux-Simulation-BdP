/// Test the Identity Revision structure
///
/// @file   TestRevision.cpp
/// @date   04/09/2015
///

// Includes
#include "gtest/gtest.h"
#include <HJIdentity/Revision.h>

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// External Functions

// Local Functions

using HamJet::Characteristics::Identity::Revision;

class TestRevision : public testing::Test
{
};

TEST_F( TestRevision, TestSimple )
{
    Revision rev = { 1, 1 };

    ASSERT_EQ(rev.Code, 1);
    ASSERT_EQ(rev.ReworkLevel, 1);
    ASSERT_EQ(rev.Combined(), 0x004101);   // "A1"
    char buff[Revision::MaxStringLength];
    ASSERT_EQ(strlen(rev.ToString(buff)), 2);
    ASSERT_STREQ(buff, "A1");
}

TEST_F( TestRevision, TestTwoLetter )
{
    Revision rev = { 31, 7 };

    ASSERT_EQ(rev.Code, 31);
    ASSERT_EQ(rev.ReworkLevel, 7);
    ASSERT_EQ(rev.Combined(), 0x414507);   // "AE7"
    char buff[Revision::MaxStringLength];
    ASSERT_EQ(strlen(rev.ToString(buff)), 3);
    ASSERT_STREQ(buff, "AE7");
}

TEST_F( TestRevision, TestUpperBounds )
{
    Revision rev = { 0xFF, 0xFF };

    ASSERT_EQ(rev.Code, 0xFF);
    ASSERT_EQ(rev.ReworkLevel, 0xFF);
    ASSERT_EQ(rev.Combined(), 0x4955FF); // "IU255"
    char buff[Revision::MaxStringLength];
    ASSERT_EQ(strlen(rev.ToString(buff)), 5);
    ASSERT_STREQ(buff, "IU255");
}

TEST_F( TestRevision, TestUnreleased )
{
    Revision rev = { Revision::NoCode, Revision::NoRework };

    ASSERT_EQ(rev.Code, Revision::NoCode);
    ASSERT_EQ(rev.ReworkLevel, Revision::NoRework);
    ASSERT_EQ(rev.Combined(), 0x000000); // "0"
    char buff[Revision::MaxStringLength];
    ASSERT_EQ(strlen(rev.ToString(buff)), 1);
    ASSERT_STREQ(buff, "0");
}

TEST_F( TestRevision, TestFromToString )
{
    Revision rev;
    char buff[Revision::MaxStringLength];

    ASSERT_TRUE(Revision::TryParse("0", rev));
    ASSERT_EQ(rev.Code, Revision::NoCode);
    ASSERT_EQ(rev.ReworkLevel, Revision::NoRework);
    ASSERT_EQ(strlen(rev.ToString(buff)), 1);
    ASSERT_STREQ(buff, "0");

    ASSERT_TRUE(Revision::TryParse("A", rev));
    ASSERT_EQ(rev.Code, 1);
    ASSERT_EQ(rev.ReworkLevel, Revision::NoRework);
    ASSERT_EQ(strlen(rev.ToString(buff)), 1);
    ASSERT_STREQ(buff, "A");

    ASSERT_TRUE(Revision::TryParse("Z", rev));
    ASSERT_EQ(rev.Code, 26);
    ASSERT_EQ(rev.ReworkLevel, Revision::NoRework);
    ASSERT_EQ(strlen(rev.ToString(buff)), 1);
    ASSERT_STREQ(buff, "Z");

    ASSERT_TRUE(Revision::TryParse("A1", rev));
    ASSERT_EQ(rev.Code, 1);
    ASSERT_EQ(rev.ReworkLevel, 1);
    ASSERT_EQ(strlen(rev.ToString(buff)), 2);
    ASSERT_STREQ(buff, "A1");

    ASSERT_TRUE(Revision::TryParse("AA", rev));
    ASSERT_EQ(rev.Code, 27);
    ASSERT_EQ(rev.ReworkLevel, Revision::NoRework);
    ASSERT_EQ(strlen(rev.ToString(buff)), 2);
    ASSERT_STREQ(buff, "AA");

    ASSERT_TRUE(Revision::TryParse("AZ", rev));
    ASSERT_EQ(rev.Code, 52);
    ASSERT_EQ(rev.ReworkLevel, Revision::NoRework);
    ASSERT_EQ(strlen(rev.ToString(buff)), 2);
    ASSERT_STREQ(buff, "AZ");

    ASSERT_TRUE(Revision::TryParse("BA", rev));
    ASSERT_EQ(rev.Code, 53);
    ASSERT_EQ(rev.ReworkLevel, Revision::NoRework);
    ASSERT_EQ(strlen(rev.ToString(buff)), 2);
    ASSERT_STREQ(buff, "BA");

    ASSERT_TRUE(Revision::TryParse("AA1", rev));
    ASSERT_EQ(rev.Code, 27);
    ASSERT_EQ(rev.ReworkLevel, 1);
    ASSERT_EQ(strlen(rev.ToString(buff)), 3);
    ASSERT_STREQ(buff, "AA1");

    ASSERT_TRUE(Revision::TryParse("AA13", rev));
    ASSERT_EQ(rev.Code, 27);
    ASSERT_EQ(rev.ReworkLevel, 13);
    ASSERT_EQ(strlen(rev.ToString(buff)), 4);
    ASSERT_STREQ(buff, "AA13");

    ASSERT_TRUE(Revision::TryParse("BZ137", rev));
    ASSERT_EQ(rev.Code, 78);
    ASSERT_EQ(rev.ReworkLevel, 137);
    ASSERT_EQ(strlen(rev.ToString(buff)), 5);
    ASSERT_STREQ(buff, "BZ137");

    ASSERT_TRUE(Revision::TryParse("IU255", rev));
    ASSERT_EQ(rev.Code, 0xFF);
    ASSERT_EQ(rev.ReworkLevel, 0xFF);
    ASSERT_EQ(strlen(rev.ToString(buff)), 5);
    ASSERT_STREQ(buff, "IU255");

    ASSERT_EQ(strlen(Revision::FieldsToString(buff, 26, 0)), 1);
    ASSERT_STREQ(buff, "Z");

    ASSERT_EQ(strlen(Revision::FieldsToString(buff, 27, 123)), 5);
    ASSERT_STREQ(buff, "AA123");
}

TEST_F( TestRevision, TestInvalidString )
{
    Revision rev;

    ASSERT_FALSE(Revision::TryParse(NULL, rev));
    ASSERT_FALSE(Revision::TryParse("", rev));
    ASSERT_FALSE(Revision::TryParse(" ", rev));
    ASSERT_FALSE(Revision::TryParse("01", rev));
    ASSERT_FALSE(Revision::TryParse("a", rev));
    ASSERT_FALSE(Revision::TryParse("1", rev));
    ASSERT_FALSE(Revision::TryParse("A ", rev));
    ASSERT_FALSE(Revision::TryParse("IZ", rev));
    ASSERT_FALSE(Revision::TryParse("AAA", rev));
    ASSERT_FALSE(Revision::TryParse("A-1", rev));
    ASSERT_FALSE(Revision::TryParse("A256", rev));
    ASSERT_FALSE(Revision::TryParse("A1234", rev));
    ASSERT_FALSE(Revision::TryParse("Za", rev));
    ASSERT_FALSE(Revision::TryParse("Z 1", rev));
}