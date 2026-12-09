/// Test the String Helper class.
///
/// @file   TestStringHelper.cpp
/// @date   23/11/2017
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::RTE::Utilities;

class TestStringHelper : public testing::Test
{
public:
    int32_t TestVFormat( char* pinto, uint32_t count, const char* pformat, ... )
    {
        va_list args;
        va_start( args, pformat );
        int32_t written = StringHelper::VFormat( pinto, count, pformat, args );
        va_end( args );

        return written;
    }

    void CheckConcatenateResult( const char* pexpected, const char* pactual, uint32_t actualLength )
    {
        ASSERT_EQ( strlen( pexpected ), actualLength );

        for ( uint32_t i = 0; i < actualLength; i++ )
        {
            ASSERT_EQ( pexpected[i], pactual[i] ) << "at character " << i;
        }

        ASSERT_EQ( '\0', pactual[actualLength] );
    }

};

TEST_F( TestStringHelper, TestFormat )
{
    char FormatBuffer[50];
    char SnprintfBuffer[50];

    // 47 Characters including the numbers
    ASSERT_TRUE( StringHelper::Format( FormatBuffer, 50, "This formats %d string in a %d characters buffer", 1, 50 ) == 47 );
    ASSERT_TRUE( snprintf( SnprintfBuffer, 50, "This formats %d string in a %d characters buffer", 1, 50 ) == 47 );
    ASSERT_STREQ( SnprintfBuffer, FormatBuffer );
}

TEST_F( TestStringHelper, TestVFormat )
{
    char VFormatBuffer[50];
    const char* Expected = "This formats 1 string in a 50 characters buffer";
    const char* vString = "string";

    // 47 Characters including the numbers
    int stringHelperWritten = TestVFormat( VFormatBuffer, 50, "This formats %d %s in a %d characters buffer", 1, vString, 50 );
    ASSERT_EQ( stringHelperWritten, 47 );
    ASSERT_EQ( strnlen( Expected, 50 ), 47 );
    ASSERT_STREQ( Expected, VFormatBuffer );
}

TEST_F( TestStringHelper, TestCopy )
{
    const char* testString = "CopyMe!";
    char fullStringSpace[8];
    char partialStringSpace[7];

    ASSERT_EQ( 7, StringHelper::Copy( fullStringSpace, 8, testString ) );
    ASSERT_NE( fullStringSpace, nullptr );
    ASSERT_STREQ( fullStringSpace, testString );
    ASSERT_NE( &testString[0], &fullStringSpace[0] );

    // One char space short, the last char is replaced by a null terminator.
    ASSERT_EQ( 6, StringHelper::Copy( partialStringSpace, 7, testString ) );
    ASSERT_NE( partialStringSpace, nullptr );
    ASSERT_EQ( '\0', partialStringSpace[6] );
}

TEST_F( TestStringHelper, TestCopyWithNullptrFilter )
{
    const char* testString = "CopyMe!";
    char fullStringSpace[8];
    char partialStringSpace[7];

    ASSERT_EQ( 7, StringHelper::Copy( fullStringSpace, 8, testString, nullptr ) );
    ASSERT_NE( fullStringSpace, nullptr );
    ASSERT_STREQ( fullStringSpace, testString );
    ASSERT_NE( &testString[0], &fullStringSpace[0] );

    // One char space short, the last char is replaced by a null terminator.
    ASSERT_EQ( 6, StringHelper::Copy( partialStringSpace, 7, testString, nullptr ) );
    ASSERT_NE( partialStringSpace, nullptr );
    ASSERT_EQ( '\0', partialStringSpace[6] );
}

TEST_F( TestStringHelper, TestCopyWithFilter )
{
    const char* testString = "CopyMe!";
    char fullStringSpace[8];

    ASSERT_EQ( 2, StringHelper::Copy( fullStringSpace, 8, testString, []( char c ) -> bool { return std::isupper( c ); } ) );
    ASSERT_STREQ( fullStringSpace, "CM");
}

TEST_F( TestStringHelper, TestValidConvertToFloat )
{
    float actualNumber;
    const char* validString1 = "3.1415926e+0";

    ASSERT_TRUE( StringHelper::ConvertToFloat( validString1, actualNumber ) );
    ASSERT_FLOAT_EQ( 3.1415926f, actualNumber );

    const char* validString2 = "-314e-2";
    ASSERT_TRUE( StringHelper::ConvertToFloat( validString2, actualNumber ) );
    ASSERT_FLOAT_EQ( -3.14f, actualNumber );

    const char* validString3 = "0xB2";
    ASSERT_TRUE( StringHelper::ConvertToFloat( validString3, actualNumber ) );
    ASSERT_FLOAT_EQ( 178, actualNumber );
}

TEST_F( TestStringHelper, TestInvalidConvertToFloat )
{
    float actualNumber;
    const char* invalidString1 = "\0999";

    ASSERT_FALSE( StringHelper::ConvertToFloat( invalidString1, actualNumber ) );

    const char* invalidString2 = "INF";
    ASSERT_FALSE( StringHelper::ConvertToFloat( invalidString2, actualNumber ) );

    const char* invalidString3 = "0XNUMBER";
    ASSERT_FALSE( StringHelper::ConvertToFloat( invalidString3, actualNumber ) );
}

TEST_F(TestStringHelper, TestValidConvertToDouble)
{
    double actualNumber;
    const char* validString1 = "3.14159265358979";

    ASSERT_TRUE(StringHelper::ConvertToDouble(validString1, actualNumber));
    ASSERT_DOUBLE_EQ(3.14159265358979, actualNumber);

    const char* validString2 = "-31415926535.8979e-10";
    ASSERT_TRUE(StringHelper::ConvertToDouble(validString2, actualNumber));
    ASSERT_DOUBLE_EQ(-3.14159265358979, actualNumber);

    const char* validString3 = "0xB2";
    ASSERT_TRUE(StringHelper::ConvertToDouble(validString3, actualNumber));
    ASSERT_DOUBLE_EQ(178, actualNumber);
}

TEST_F(TestStringHelper, TestInvalidConvertToDouble)
{
    double actualNumber;
    const char* invalidString1 = "\0999";

    ASSERT_FALSE(StringHelper::ConvertToDouble(invalidString1, actualNumber));

    const char* invalidString2 = "INF";
    ASSERT_FALSE(StringHelper::ConvertToDouble(invalidString2, actualNumber));

    const char* invalidString3 = "0XNUMBER";
    ASSERT_FALSE(StringHelper::ConvertToDouble(invalidString3, actualNumber));
}

TEST_F( TestStringHelper, TestToLower )
{
    const char* testString = "S0FtW4r3@Ha^^iLTOnJE7\n";
    const char* expected = "s0ftw4r3@ha^^iltonje7\n";

    for ( uint32_t i = 0; i < strlen( testString ); i++ )
    {
        ASSERT_EQ( expected[i], StringHelper::ToLower( testString[i] ) );
    }
}

TEST_F( TestStringHelper, TestCompareCaseInsensitiveEquals )
{
    const char* testString1 = "C0ntRolSYstOMs";
    const char* expected1 = "C0nTRoLsYstoMS";
    ASSERT_TRUE( StringHelper::CompareCaseInsensitive( testString1, expected1 ) == 0 );

    const char* testString2 = "FiRStvv0rD3Qual0nLY";
    const char* expected2 = "fIRStw0rD3Qual0nLY";
    ASSERT_TRUE( StringHelper::CompareCaseInsensitive( testString2, expected2, 5 ) == 0 );
}

TEST_F( TestStringHelper, TestCompareCaseInsensitiveUnequals )
{
    const char* testString1 = "COntRolSYstOMs";
    const char* testString2 = "C0nTRoLsYstoMS";
    // 'O' is 79 in dec and '0' is 48
    ASSERT_TRUE( StringHelper::CompareCaseInsensitive( testString1, testString2 ) > 0 );

    const char* testString3 = "FiRStv0rD3Qual0nLY";
    const char* testString4 = "fIRStw0rD3Qual0nLY";
    // 'v' is 118 in dec and 'w' is 119
    ASSERT_TRUE( StringHelper::CompareCaseInsensitive( testString3, testString4, 6 ) < 0 );
}

TEST_F( TestStringHelper, TestDuplicateString )
{
    const char* testString = "DuplicateMe!";
    const char* duplicatedString = StringHelper::DuplicateString( testString );

    ASSERT_TRUE( duplicatedString != nullptr );
    ASSERT_STREQ( duplicatedString, testString );
    ASSERT_TRUE( &testString[0] != &duplicatedString[0] );
}

TEST_F( TestStringHelper, TestLocateSubString )
{
    const char* testString = "#&^$LoC4tEsUB3tR1Ng@&&*";
    const char* trueSubString = "C4tE";
    const char* expectedTrueResult = "C4tEsUB3tR1Ng@&&*";
    const char* falseSubString = "SUB3tR1Ng@";
    // Match except for final character (at end of string or at end of substring) to detect off-by-one end conditions:
    const char* falseSubString2 = "@&&0";
    const char* falseSubString3 = "C4t3";
    const char* expectedFalseResult = nullptr;

    ASSERT_STREQ( expectedTrueResult, StringHelper::LocateSubString( testString, trueSubString ) );
    ASSERT_EQ( expectedFalseResult, StringHelper::LocateSubString( testString, falseSubString ) );
    ASSERT_EQ( expectedFalseResult, StringHelper::LocateSubString( testString, falseSubString2 ) );
    ASSERT_EQ( expectedFalseResult, StringHelper::LocateSubString( testString, falseSubString3 ) );
}

TEST_F( TestStringHelper, TestStartsWith )
{
    {
        const char* testString = "String.falseEnd.trueEnd";
        const char* trueEndString = ".trueEnd";
        const char* falseEndString = ".falseEnd";

        ASSERT_TRUE( StringHelper::EndsWith( testString, trueEndString ) );
        ASSERT_FALSE( StringHelper::EndsWith( testString, falseEndString ) );
    }

    // Test that multiple instances of the same substring are correctly handled
    {
        ASSERT_TRUE( StringHelper::StartsWith( "testing testing", "testing" ) );
        ASSERT_FALSE( StringHelper::StartsWith( "resting testing", "testing" ) );
    }

    // Test that single character strings work as expected
    {
        ASSERT_TRUE( StringHelper::StartsWith( "t", "t" ) );
        ASSERT_TRUE( StringHelper::StartsWith( "test", "t" ) );
        ASSERT_FALSE( StringHelper::StartsWith( "r", "t" ) );
        ASSERT_FALSE( StringHelper::StartsWith( "t", "test" ) );
        ASSERT_FALSE( StringHelper::StartsWith( "t", "test" ) );
    }

    // Test that empty strings work as expected
    {
        ASSERT_FALSE( StringHelper::StartsWith( "test", "" ) );
        ASSERT_FALSE( StringHelper::StartsWith( "", "test" ) );
        ASSERT_FALSE( StringHelper::StartsWith( "", "" ) );
    }
}

TEST_F( TestStringHelper, TestEndsWith )
{
    {
        const char* testString = "String.falseEnd.trueEnd";
        const char* trueEndString = ".trueEnd";
        const char* falseEndString = ".falseEnd";

        ASSERT_TRUE( StringHelper::EndsWith( testString, trueEndString ) );
        ASSERT_FALSE( StringHelper::EndsWith( testString, falseEndString ) );
    }

    // Test that multiple instances of the same substring are correctly handled
    {
        ASSERT_TRUE( StringHelper::EndsWith( "testing testing", "testing" ) );
        ASSERT_FALSE( StringHelper::EndsWith( "testing testing one two three", "testing" ) );
    }

    // Test that single character strings work as expected
    {
        ASSERT_TRUE( StringHelper::EndsWith( "t", "t" ) );
        ASSERT_TRUE( StringHelper::EndsWith( "test", "t" ) );
        ASSERT_FALSE( StringHelper::EndsWith( "r", "t" ) );
        ASSERT_FALSE( StringHelper::EndsWith( "t", "test" ) );
        ASSERT_FALSE( StringHelper::EndsWith( "t", "test" ) );
    }

    // Test that empty strings work as expected
    {
        ASSERT_FALSE( StringHelper::EndsWith( "test", "" ) );
        ASSERT_FALSE( StringHelper::EndsWith( "", "test" ) );
        ASSERT_FALSE( StringHelper::EndsWith( "", "" ) );
    }
}

TEST_F( TestStringHelper, TestLength )
{
    const char* testString1 = "#&^$LoC4tEsUB3tR1Ng@&&*";
    const char* testString2 = nullptr;

    ASSERT_EQ( strnlen( testString1, UINT32_MAX ), StringHelper::Length( testString1 ) );
    ASSERT_EQ( 0, StringHelper::Length( testString2 ) );
}

TEST_F( TestStringHelper, TestConcatenateOnBounds )
{
    char textBuffer[11] = {};
    const char* testString1 = "AAAAA";
    const char* testString2 = "BBBBB";

    StringHelper::Copy( textBuffer, std::size( textBuffer ), testString1 );
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), testString2 );

    CheckConcatenateResult( "AAAAABBBBB", textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateBufferTooSmall )
{
    char textBuffer[9] = {};
    const char* testString1 = "CCCCC";
    const char* testString2 = "DDDDD";

    StringHelper::Copy( textBuffer, std::size( textBuffer ), testString1 );
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), testString2 );

    CheckConcatenateResult( "CCCCCDDD", textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateBufferisNullptr )
{
    char textBuffer[6] = {};
    const char* testString1 = "EEEEE";
    StringHelper::Copy( textBuffer, std::size( textBuffer ), testString1 );
    uint32_t length = StringHelper::Concatenate( nullptr, std::size( textBuffer ), testString1 );

    ASSERT_EQ( 0, length );
}

TEST_F( TestStringHelper, TestConcatenateAddendumIsNullptr )
{
    char textBuffer[6] = {};
    const char* testString1 = "FFFFF";
    StringHelper::Copy( textBuffer, std::size( textBuffer ), testString1 );
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), nullptr );

    CheckConcatenateResult( testString1, textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateBufferSizeOne )
{
    char textBuffer[1] = { '\0' };
    const char* testString1 = "GGGGG";
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), testString1 );

    CheckConcatenateResult( "", textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateSingleCharacterString )
{
    char textBuffer[10] = {};
    const char* testString1 = "HHHH";
    StringHelper::Copy( textBuffer, std::size( textBuffer ), testString1 );
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), "1" );

    CheckConcatenateResult( "HHHH1", textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateAddendumIsNullTerminator )
{
    char textBuffer[6] = {};
    const char* testString1 = "IIIII";
    StringHelper::Copy( textBuffer, std::size( textBuffer ), testString1 );
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), "\0" );

    CheckConcatenateResult( testString1, textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateEmptyString )
{
    char textBuffer[6] = {};
    const char* testString1 = "JJJJJ";
    StringHelper::Copy( textBuffer, std::size( textBuffer ), testString1 );
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), "" );

    CheckConcatenateResult( testString1, textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateIntoEmptyString )
{
    char textBuffer[10] = {};
    const char* testString1 = "KKKKK";
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), testString1 );

    CheckConcatenateResult( testString1, textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateEmptyStrings )
{
    char textBuffer[10] = {};
    const char* testString1 = "";
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), testString1 );

    CheckConcatenateResult( testString1, textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateZeroBufferSizeGivenWithNoNullTerminator )
{
    char textBuffer[5] = { 'A', 'A', 'A', 'A', 'A' };
    const char* testString2 = "BBBBB";

    uint32_t length = StringHelper::Concatenate( textBuffer, 0, testString2 );

    ASSERT_EQ( 0, length );
}

TEST_F( TestStringHelper, TestConcatenateBufferSizeGivenWithNoNullTerminator )
{
    char textBuffer[5] = { 'A', 'A', 'A', 'A', 'A' };
    const char* testString2 = "BBBBB";

    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), testString2 );

    CheckConcatenateResult( "AAAA", textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateWithNullptrFilter )
{
    char textBuffer[11] = {};
    const char* testString1 = "AAAAA";
    const char* testString2 = "BBBBB";

    StringHelper::Copy( textBuffer, std::size( textBuffer ), testString1 );
    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), testString2, nullptr );

    CheckConcatenateResult( "AAAAABBBBB", textBuffer, length );
}

TEST_F( TestStringHelper, TestConcatenateWithFilter )
{
    char textBuffer[11] = "AAAAA";

    uint32_t length = StringHelper::Concatenate( textBuffer, std::size( textBuffer ), "BABABABAB", []( char c ) { return c != 'B'; } );

    CheckConcatenateResult( "AAAAAAAAA", textBuffer, length );
}

TEST_F( TestStringHelper, TestConvertToInteger )
{
    int32_t result = 42;
    ASSERT_FALSE( StringHelper::ConvertToInteger( nullptr, result ) );
    ASSERT_EQ( result, 42 );
    ASSERT_FALSE( StringHelper::ConvertToInteger( "", result ) );
    ASSERT_EQ( result, 42 );
    ASSERT_FALSE( StringHelper::ConvertToInteger( "$%#", result ) );
    ASSERT_EQ( result, 42 );
    ASSERT_FALSE( StringHelper::ConvertToInteger( " \\m/ Metallica Rulz! \\m/ ", result ) );
    ASSERT_EQ( result, 42 );
    ASSERT_FALSE( StringHelper::ConvertToInteger( " +++Metallica Rulz!+++ ", result ) );
    ASSERT_EQ( result, 42 );
    ASSERT_FALSE( StringHelper::ConvertToInteger( " +.", result ) );
    ASSERT_EQ( result, 42 );
    ASSERT_FALSE( StringHelper::ConvertToInteger( " +++0", result ) );
    ASSERT_EQ( result, 42 );
    ASSERT_FALSE( StringHelper::ConvertToInteger( "ABC789DEF", result ) );
    ASSERT_EQ( result, 42 );
    ASSERT_TRUE( StringHelper::ConvertToInteger( "9999999999999", result ) );
    ASSERT_EQ( result, INT32_MAX );
    ASSERT_TRUE( StringHelper::ConvertToInteger( "69", result ) );
    ASSERT_EQ( result, 69 );
    ASSERT_TRUE( StringHelper::ConvertToInteger( "-42", result ) );
    ASSERT_EQ( result, -42 );
    ASSERT_TRUE( StringHelper::ConvertToInteger( "   +123", result ) );
    ASSERT_EQ( result, 123 );
    ASSERT_TRUE( StringHelper::ConvertToInteger( "\t\n  -456.12", result ) );
    ASSERT_EQ( result, -456 );
    ASSERT_TRUE( StringHelper::ConvertToInteger( "   +0", result ) );
    ASSERT_EQ( result, 0 );
    ASSERT_TRUE( StringHelper::ConvertToInteger( "   -0.", result ) );
    ASSERT_EQ( result, 0 );
}

TEST_F( TestStringHelper, TestConvertToIntegerFromHex )
{
    uint32_t result = 0x42;
    ASSERT_FALSE( StringHelper::ConvertToIntegerFromHex( nullptr, result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ConvertToIntegerFromHex( "", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ConvertToIntegerFromHex( "$%#", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ConvertToIntegerFromHex( " \\m/ Metallica Rulz! \\m/ ", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ConvertToIntegerFromHex( " +++Metallica Rulz!+++ ", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ConvertToIntegerFromHex( " +.", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ConvertToIntegerFromHex( " +++0", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ConvertToIntegerFromHex( " +++0x0", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "ABC789DEF", result ) );
    ASSERT_EQ( result, UINT32_MAX );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "9999999999999", result ) );
    ASSERT_EQ( result, UINT32_MAX );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "ABCD7890", result ) );
    ASSERT_EQ( result, 0xABCD7890 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "0xABCD7890", result ) );
    ASSERT_EQ( result, 0xABCD7890 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "69", result ) );
    ASSERT_EQ( result, 0x69 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "0x69", result ) );
    ASSERT_EQ( result, 0x69 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "0x0F", result ) );
    ASSERT_EQ( result, 0xF );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "+0x0E.  ", result ) );
    ASSERT_EQ( result, 0xE );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "   +0x0D!  ", result ) );
    ASSERT_EQ( result, 0xD );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "0x1", result ) );
    ASSERT_EQ( result, 1 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "\t0x1", result ) );
    ASSERT_EQ( result, 1 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "-42", result ) );
    ASSERT_EQ( result, 0x42 * -1 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "   +123", result ) );
    ASSERT_EQ( result, 0x123 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "\t\n  -456.12", result ) );
    ASSERT_EQ( result, 0x456 * -1 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "0", result ) );
    ASSERT_EQ( result, 0 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "   +0", result ) );
    ASSERT_EQ( result, 0 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "   -0.", result ) );
    ASSERT_EQ( result, 0 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "   0x0", result ) );
    ASSERT_EQ( result, 0 );
    ASSERT_TRUE( StringHelper::ConvertToIntegerFromHex( "   +0x0", result ) );
    ASSERT_EQ( result, 0 );
}

TEST_F( TestStringHelper, TestParseHexDigits )
{
    uint32_t result = 0x42;
    ASSERT_FALSE( StringHelper::ParseHexDigits( nullptr, result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ParseHexDigits( "", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ParseHexDigits( "$%#", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_FALSE( StringHelper::ParseHexDigits( " \\m/ Metallica Rulz! \\m/ ", result ) );
    ASSERT_EQ( result, 0x42 );
    ASSERT_TRUE( StringHelper::ParseHexDigits( "ABC789DEF", result ) );
    ASSERT_EQ( result, 0xA );
    ASSERT_TRUE( StringHelper::ParseHexDigits( "9999999999999", result, 0, UINT8_MAX, 2 ) );
    ASSERT_EQ( result, 0x99 );
    ASSERT_TRUE( StringHelper::ParseHexDigits( "ABCD7890", result, 0, UINT16_MAX, 4 ) );
    ASSERT_EQ( result, 0xABCD );
}
