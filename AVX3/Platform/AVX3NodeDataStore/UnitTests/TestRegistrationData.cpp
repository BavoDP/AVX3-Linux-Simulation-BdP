/// Test the Registration Data
///

// Includes
#include "gtest/gtest.h"

#include "AVX3NodeDataStore/RegistrationData.h"
#include "HamRTime/Utilities/CRC32STM.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Repositories::System::AVX3Node;

class TestRegistrationData : public testing::Test
{

};


TEST_F( TestRegistrationData, TestMatch )
{
    PackageVersion packageVersion( 14, 1337, 0, VersionStage::Beta );
    constexpr Key32 unitGUIDDigest = 0x12345678;

    RegistrationData lastValidRegistrationData( unitGUIDDigest, packageVersion );
    RegistrationData currentRegistrationData( unitGUIDDigest, packageVersion );

    ASSERT_EQ( currentRegistrationData, lastValidRegistrationData );
}

TEST_F( TestRegistrationData, TestCodeMismatch )
{
    PackageVersion packageVersion( 14, 1342, 1, VersionStage::ReleaseCandidate );
    constexpr Key32 lastValidUnitGUIDDigest = 0x12345678;
    constexpr Key32 currentUnitGUIDDigest = 0x87654321;

    RegistrationData lastValidRegistrationData( lastValidUnitGUIDDigest, packageVersion );
    RegistrationData currentRegistrationData( currentUnitGUIDDigest, packageVersion );

    ASSERT_NE( currentRegistrationData, lastValidRegistrationData );
}

TEST_F( TestRegistrationData, TestVersionMismatch )
{
    PackageVersion lastValidPackageVersion( 14, 1337, 0, VersionStage::Beta );
    PackageVersion currentPackageVersion( 14, 1337, 1, VersionStage::Beta );
    constexpr Key32 unitGUIDDigest = 0x12345678;

    RegistrationData lastValidRegistrationData( unitGUIDDigest, lastValidPackageVersion );
    RegistrationData currentRegistrationData( unitGUIDDigest, currentPackageVersion );

    ASSERT_NE( currentRegistrationData, lastValidRegistrationData );
}

TEST_F( TestRegistrationData, TestConfirm )
{
    PackageVersion packageVersion( 14, 1342, 0, VersionStage::ReleaseCandidate );
    constexpr Key32 currentUnitGUIDDigest = 0x87654321;
    RegistrationData currentRegistrationData( currentUnitGUIDDigest, packageVersion );

    ASSERT_FALSE( currentRegistrationData.Confirm( FiveDigitPIN::Maximum + 1 ) );
    ASSERT_FALSE( currentRegistrationData.Confirm( FiveDigitPIN::Error ) );
    ASSERT_FALSE( currentRegistrationData.Confirm( FiveDigitPIN::NotFitted ) );
    ASSERT_FALSE( currentRegistrationData.Confirm( FiveDigitPIN( 12345 ) ) );
    // Found by debugging the test itself so only good for regression testing:
    ASSERT_TRUE( currentRegistrationData.Confirm( FiveDigitPIN( 19484 ) ) );
}

TEST_F( TestRegistrationData, TestCaptainMurchisonUpgrade )
{
    /// A test using real data and a real scenario on 26 Feb 2020:
    constexpr uint32_t UnitGUIDList[21] =
    {
        18323342, 18323343, 18340384, 18353411, 18353412, 19065483, 19085514,
        19091525, 19091526, 19091529, 19091530, 19098534, 19127561, 19147588,
        19147589, 19161603, 19161604, 19326081, 19326082, 19339127, 19339128
    };

    HamJet::RTE::Utilities::CRC32STM crc( UnitGUIDList, sizeof( UnitGUIDList ) );
    Key32 unitGUIDDigest = crc.Hash();
    PackageVersion originalPackageVersion( 13, 781, 1, VersionStage::Release );

    RegistrationData lastValidRegistrationData( unitGUIDDigest, originalPackageVersion );
    ASSERT_TRUE( lastValidRegistrationData.Confirm( FiveDigitPIN( 43790 ) ) );

    PackageVersion upgradedPackageVersion( 14, 824, 0, VersionStage::Release );
    RegistrationData currentRegistrationData( unitGUIDDigest, upgradedPackageVersion );
    ASSERT_TRUE( currentRegistrationData.Confirm( FiveDigitPIN( 10631 ) ) );

}
