/// Test the Identiuty Version structure
///
/// @file   TestVersion.cpp
/// @date   04/09/2015
///

// Includes
#include "gtest/gtest.h"
#include <HJIdentity/Version.h>

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Characteristics::Identity;

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// External Functions

// Local Functions

// Mock

class TestVersion : public testing::Test
{
};

TEST_F( TestVersion, TestBasic )
{
    Version ver;

    ver.Major = 1;
    ver.Minor = 234;
    ver.Build = 5678;
    ver.Patch = Version::NoPatch;
    ver.Stage = VersionStage::InDevelopment;

    ASSERT_TRUE(ver.IsExperimental());
    ASSERT_TRUE(ver.IsDevelopmental());

    ver.Stage = VersionStage::Beta;
    ASSERT_FALSE(ver.IsDevelopmental());
    ASSERT_TRUE(ver.IsExperimental());

    ver.Stage = VersionStage::ReleaseCandidate;
    ASSERT_FALSE(ver.IsDevelopmental());
    ASSERT_TRUE(ver.IsExperimental());

    ver.Stage = VersionStage::Release;
    ASSERT_FALSE(ver.IsDevelopmental());
    ASSERT_FALSE(ver.IsExperimental());
}

TEST_F( TestVersion, TestOrder )
{
    Version ver = { 1, 234, 5678, 9, VersionStage::Beta };

    ASSERT_EQ(1, ver.Major);
    ASSERT_EQ(234, ver.Minor);
    ASSERT_EQ(5678, ver.Build);
    ASSERT_EQ(9, ver.Patch);
    ASSERT_EQ(VersionStage::Beta, ver.Stage);
}

TEST_F( TestVersion, TestToString )
{
    Version ver = { 1, 234, 5678, 0, VersionStage::InDevelopment };
    char buff[Version::MaxStringLength];

    const char* expected = "1.234.5678.0-DEV";
    ASSERT_EQ(strlen(ver.ToString(buff)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "1.234.5678.1-BETA";
    ver.Patch = Version::NoPatch + 1;
    ver.Stage = VersionStage::Beta;
    ASSERT_EQ(strlen(ver.ToString(buff)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "23.456.789012.34-RC";
    ASSERT_EQ(strlen(Version::FieldsToString(buff, 23, 456, 789012, 34, VersionStage::ReleaseCandidate)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "23.456.789012.34";
    ASSERT_EQ(strlen(Version::FieldsToString(buff, 23, 456, 789012, 34, VersionStage::Release)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "255.65535.999999999.255-BETA";
    ASSERT_EQ(strlen(Version::FieldsToString(buff,
                                                    Version::MaxMajor, Version::MaxMinor,
                                                    Version::MaxBuild, Version::MaxPatch,
                                                    VersionStage::Beta)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "1.0.0.0";
    ASSERT_EQ(strlen(Version::FieldsToString(buff, 1, 0, 0, 0, VersionStage::Release)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "1.0.0.0-???";
    ASSERT_EQ(strlen(Version::FieldsToString(buff, 1, 0, 0, 0, (VersionStage)7)), strlen(expected));
    ASSERT_STREQ(buff, expected);
}

TEST_F( TestVersion, TestTryParse )
{
    Version ver;

    ASSERT_TRUE(Version::TryParse("0.0.0.0", ver));
    ASSERT_EQ(0, ver.Major);
    ASSERT_EQ(0, ver.Minor);
    ASSERT_EQ(0, ver.Build);
    ASSERT_EQ(0, ver.Patch);
    ASSERT_EQ(VersionStage::Release, ver.Stage);

    ASSERT_TRUE(Version::TryParse("12.345.678901.23-DEV", ver));
    ASSERT_EQ(12, ver.Major);
    ASSERT_EQ(345, ver.Minor);
    ASSERT_EQ(678901, ver.Build);
    ASSERT_EQ(23, ver.Patch);
    ASSERT_EQ(VersionStage::InDevelopment, ver.Stage);

    ASSERT_TRUE(Version::TryParse("255.65535.999999999.255-BETA", ver));
    ASSERT_EQ(Version::MaxMajor, ver.Major);
    ASSERT_EQ(Version::MaxMinor, ver.Minor);
    ASSERT_EQ(Version::MaxBuild, ver.Build);
    ASSERT_EQ(Version::MaxPatch, ver.Patch);
    ASSERT_EQ(VersionStage::Beta, ver.Stage);

    ASSERT_TRUE(Version::TryParse("10.2340.56780.90-RC", ver));
    ASSERT_EQ(10, ver.Major);
    ASSERT_EQ(2340, ver.Minor);
    ASSERT_EQ(56780, ver.Build);
    ASSERT_EQ(90, ver.Patch);
    ASSERT_EQ(VersionStage::ReleaseCandidate, ver.Stage);

    ASSERT_TRUE(Version::TryParse("01.023.0456.078", ver));
    ASSERT_EQ(1, ver.Major);
    ASSERT_EQ(23, ver.Minor);
    ASSERT_EQ(456, ver.Build);
    ASSERT_EQ(78, ver.Patch);
    ASSERT_EQ(VersionStage::Release, ver.Stage);

}

TEST_F( TestVersion, TestInvalidTryParse )
{
    Version ver;

    ASSERT_FALSE(Version::TryParse(nullptr, ver));
    ASSERT_FALSE(Version::TryParse("", ver));
    ASSERT_FALSE(Version::TryParse(" ", ver));
    ASSERT_FALSE(Version::TryParse("x", ver));
    ASSERT_FALSE(Version::TryParse("4", ver));
    ASSERT_FALSE(Version::TryParse("256", ver));
    ASSERT_FALSE(Version::TryParse("4 2", ver));
    ASSERT_FALSE(Version::TryParse("4.x", ver));
    ASSERT_FALSE(Version::TryParse("4.2.", ver));
    ASSERT_FALSE(Version::TryParse("4.2.3", ver));
    ASSERT_FALSE(Version::TryParse("4.2.3e", ver));
    ASSERT_FALSE(Version::TryParse("4.2.0x33", ver));
    ASSERT_FALSE(Version::TryParse("256.0.0.0", ver));
    ASSERT_FALSE(Version::TryParse("0.65536.0.0", ver));
    ASSERT_FALSE(Version::TryParse("0.0.1000000000.0", ver));
    ASSERT_FALSE(Version::TryParse("0.0.10000000000.0", ver));
    ASSERT_FALSE(Version::TryParse("0.0.0.256", ver));
    ASSERT_FALSE(Version::TryParse("0.0.0.0-???", ver));
    ASSERT_FALSE(Version::TryParse("0.0.0.0-DRV", ver));
    ASSERT_FALSE(Version::TryParse("0.0.0.0-RD", ver));
    ASSERT_FALSE(Version::TryParse("0.0.0.0-REL", ver));
}


TEST_F( TestVersion, TestPackageBasic )
{
    PackageVersion ver;

    ver.Set = 1;
    ver.Build = 0;
    ver.Stage = VersionStage::InDevelopment;

    ASSERT_TRUE(ver.IsExperimental());
    ASSERT_TRUE(ver.IsDevelopmental());

    ver.Stage = VersionStage::Beta;
    ASSERT_FALSE(ver.IsDevelopmental());
    ASSERT_TRUE(ver.IsExperimental());

    ver.Stage = VersionStage::ReleaseCandidate;
    ASSERT_FALSE(ver.IsDevelopmental());
    ASSERT_TRUE(ver.IsExperimental());

    ver.Stage = VersionStage::Release;
    ASSERT_FALSE(ver.IsDevelopmental());
    ASSERT_FALSE(ver.IsExperimental());
}

TEST_F( TestVersion, TestPackageOrder )
{
    PackageVersion ver = { 234, 5678, 90, VersionStage::Beta };

    ASSERT_EQ(234, ver.Set);
    ASSERT_EQ(5678, ver.Build);
    ASSERT_EQ(90, ver.Patch );
    ASSERT_EQ(VersionStage::Beta, ver.Stage);
}

TEST_F( TestVersion, TestPackageToString )
{
    PackageVersion ver = { 234, 5678, 90, VersionStage::InDevelopment };
    char buff[PackageVersion::MaxStringLength];

    const char* expected = "234.5678.90-DEV";
    ASSERT_EQ(strlen(ver.ToString(buff)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "234.5678.90-BETA";
    ver.Stage = VersionStage::Beta;
    ASSERT_EQ(strlen(ver.ToString(buff)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "456.789012.34-RC";
    ASSERT_EQ(strlen(PackageVersion::FieldsToString(buff, 456, 789012, 34, VersionStage::ReleaseCandidate)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "65535.999999999.254-BETA";
    ASSERT_EQ(strlen(PackageVersion::FieldsToString(buff, PackageVersion::MaxSet, PackageVersion::MaxBuild,
                                                            PackageVersion::MaxPatch, VersionStage::Beta)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "456.789012.34";
    ASSERT_EQ(strlen(PackageVersion::FieldsToString(buff, 456, 789012, 34, VersionStage::Release)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "1.0.0";
    ASSERT_EQ(strlen(PackageVersion::FieldsToString(buff, 1, 0, 0, VersionStage::Release)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "1.0.0-???";
    ASSERT_EQ(strlen(PackageVersion::FieldsToString(buff, 1, 0, 0, (VersionStage)7)), strlen(expected));
    ASSERT_STREQ(buff, expected);

    expected = "1.0";
    ASSERT_EQ( strlen( PackageVersion::FieldsToString( buff, 1, 0, PackageVersion::PatchNotFitted, VersionStage::Release ) ), strlen( expected ) );
    ASSERT_STREQ( buff, expected );

    expected = "1.0.0";
    ASSERT_EQ( strlen( PackageVersion::FieldsToString( buff, 1, 0, PackageVersion::NoPatch, VersionStage::Release ) ), strlen( expected ) );
    ASSERT_STREQ( buff, expected );

}

TEST_F( TestVersion, TestPackageTryParse )
{
    PackageVersion ver;

    ASSERT_TRUE(PackageVersion::TryParse("0.0", ver));
    ASSERT_EQ(0, ver.Set);
    ASSERT_EQ(0, ver.Build);
    ASSERT_EQ(PackageVersion::PatchNotFitted, ver.Patch);
    ASSERT_EQ(VersionStage::Release, ver.Stage);

    ASSERT_TRUE(PackageVersion::TryParse("345.678901-DEV", ver));
    ASSERT_EQ(345, ver.Set);
    ASSERT_EQ(678901, ver.Build);
    ASSERT_EQ(PackageVersion::PatchNotFitted, ver.Patch);
    ASSERT_EQ(VersionStage::InDevelopment, ver.Stage);

    ASSERT_TRUE(PackageVersion::TryParse("65535.999999999-BETA", ver));
    ASSERT_EQ(PackageVersion::MaxSet, ver.Set);
    ASSERT_EQ(PackageVersion::MaxBuild, ver.Build);
    ASSERT_EQ(PackageVersion::PatchNotFitted, ver.Patch);
    ASSERT_EQ(VersionStage::Beta, ver.Stage);

    ASSERT_TRUE(PackageVersion::TryParse("2340.56780-RC", ver));
    ASSERT_EQ(2340, ver.Set);
    ASSERT_EQ(56780, ver.Build);
    ASSERT_EQ(PackageVersion::PatchNotFitted, ver.Patch);
    ASSERT_EQ(VersionStage::ReleaseCandidate, ver.Stage);

    ASSERT_TRUE(PackageVersion::TryParse("023.0456", ver));
    ASSERT_EQ(23, ver.Set);
    ASSERT_EQ(456, ver.Build);
    ASSERT_EQ(PackageVersion::PatchNotFitted, ver.Patch);
    ASSERT_EQ(VersionStage::Release, ver.Stage);

    // One more time... with PATCHES!
    ASSERT_TRUE( PackageVersion::TryParse( "0.0.0", ver ) );
    ASSERT_EQ( 0, ver.Set );
    ASSERT_EQ( 0, ver.Build );
    ASSERT_EQ( 0, ver.Patch );
    ASSERT_EQ( VersionStage::Release, ver.Stage );

    ASSERT_TRUE( PackageVersion::TryParse( "345.678901.123-DEV", ver ) );
    ASSERT_EQ( 345, ver.Set );
    ASSERT_EQ( 678901, ver.Build );
    ASSERT_EQ( 123, ver.Patch );
    ASSERT_EQ( VersionStage::InDevelopment, ver.Stage );

    ASSERT_TRUE( PackageVersion::TryParse( "65535.999999999.254-BETA", ver ) );
    ASSERT_EQ( PackageVersion::MaxSet, ver.Set );
    ASSERT_EQ( PackageVersion::MaxBuild, ver.Build );
    ASSERT_EQ( PackageVersion::MaxPatch, ver.Patch );
    ASSERT_EQ( VersionStage::Beta, ver.Stage );

    ASSERT_TRUE( PackageVersion::TryParse( "2340.56780.90-RC", ver ) );
    ASSERT_EQ( 2340, ver.Set );
    ASSERT_EQ( 56780, ver.Build );
    ASSERT_EQ( 90, ver.Patch );
    ASSERT_EQ( VersionStage::ReleaseCandidate, ver.Stage );

    ASSERT_TRUE( PackageVersion::TryParse( "023.0456.078", ver ) );
    ASSERT_EQ( 23, ver.Set );
    ASSERT_EQ( 456, ver.Build );
    ASSERT_EQ( 78, ver.Patch );
    ASSERT_EQ( VersionStage::Release, ver.Stage );

}

TEST_F( TestVersion, TestPackageInvalidTryParse )
{
    PackageVersion ver;

    ASSERT_FALSE(PackageVersion::TryParse(nullptr, ver));
    ASSERT_FALSE(PackageVersion::TryParse("", ver));
    ASSERT_FALSE(PackageVersion::TryParse(" ", ver));
    ASSERT_FALSE(PackageVersion::TryParse("x", ver));
    ASSERT_FALSE(PackageVersion::TryParse("4", ver));
    ASSERT_FALSE(PackageVersion::TryParse("256", ver));
    ASSERT_FALSE(PackageVersion::TryParse("4 2", ver));
    ASSERT_FALSE(PackageVersion::TryParse("4.x", ver));
    ASSERT_FALSE(PackageVersion::TryParse("4.2.", ver));
    ASSERT_FALSE(PackageVersion::TryParse("4.2.x", ver));
    ASSERT_FALSE(PackageVersion::TryParse("4.0x33", ver));
    ASSERT_FALSE(PackageVersion::TryParse("65536.0", ver));
    ASSERT_FALSE(PackageVersion::TryParse("0.1000000000", ver));
    ASSERT_FALSE(PackageVersion::TryParse("0.20000000000", ver));
    ASSERT_FALSE(PackageVersion::TryParse("0.0-???", ver));
    ASSERT_FALSE(PackageVersion::TryParse("0.0-DRV", ver));
    ASSERT_FALSE(PackageVersion::TryParse("0.0-RD", ver));
    ASSERT_FALSE(PackageVersion::TryParse("0.0-REL", ver));

    ASSERT_FALSE( PackageVersion::TryParse( "0.0.256", ver ) );
}