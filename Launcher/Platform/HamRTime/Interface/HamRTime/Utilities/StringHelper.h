/// Provides helpful platform independant wrappers for C style (char*) strings.
///

#pragma once

// Includes
#include <stdint.h>
#include <cstdarg>

// Types
namespace HamJet::RTE::Utilities
{

class StringHelper
{
public:
    struct CStringEqual
    {
        // Fulfils the BinaryPredicate named requirement for null-terminated const char* C-Style strings
        constexpr bool operator()( const char* a, const char* b ) const
        {
            return CompareCaseSensitive( a, b ) == 0;
            // PENDING: Alternative if we end up using string_view (although if we were we could eventually just remove this whole class)
            // return ( std::string_view{ a } == std::string_view{ b } );
        }
    };

    struct CStringLess
    {
        // Fulfils the Compare named requirement for null-terminated const char* C-Style strings, for strictly less-than
        constexpr bool operator()( const char* a, const char* b ) const
        {
            return CompareCaseSensitive( a, b ) < 0;
            // PENDING: Alternative if we end up using string_view (although if we were we could eventually just remove this whole class)
            // return ( std::string_view{ a } < std::string_view{ b } );
        }
    };

    /// Function to take a format string and an additional argument list and
    /// create a formatted string. Serves as a wrapper for snprintf() or
    /// it's equivalent on the target platform.
    /// Note that due to the limitations of some platforms, the return value may be count in the event of truncation,
    /// rather than the actual number of characters required. If the check is undertaken for strictly less than count
    /// then the end result will be identical.
    ///
    /// @return The number of characters that would have been written if count had been sufficiently large,
    ///         not counting the terminating null character. If an encoding error occurs, a negative number is returned.
    ///         Note that only when this returned value is non - negative and less than count, the string has been completely written.
    ///
    static int32_t Format( char* pinto, uint32_t count, const char* pformat, ... );

    /// Function to take a format string and a variable argument list and
    /// create a formatted string. Serves as a wrapper for vsnprintf() or
    /// it's equivalent on the target platform.
    /// Note that due to the limitations of some platforms, the return value may be count in the event of truncation,
    /// rather than the actual number of characters required. If the check is undertaken for strictly less than count
    /// then the end result will be identical.
    ///
    /// @return The number of characters that would have been written if count had been sufficiently large,
    ///         not counting the terminating null character. If an encoding error occurs, a negative number is returned.
    ///         Note that only when this returned value is non - negative and less than count, the string has been completely written.
    ///
    static int32_t VFormat( char* pinto, uint32_t count, const char* pformat, va_list args );

    /// Copy a string from source into pinto. Serves as an alternative for strncpy. Not super optimised,
    /// but has consistent interface and behaviour on all platforms.
    /// Always null terminates, so if count == 1 pinto will always be a single '\0', and return 0.
    /// Does not pad out the rest of the count with null terminators.
    ///
    /// Note that count should NEVER exceed the size of the destination buffer.
    ///
    /// @return the length of the string in pinto (excluding terminating '\0'), or 0 on failure.
    ///         If it returns ( count - 1 ), you know that the copy was truncated.
    ///
    static uint32_t Copy( char* pinto, uint32_t count, const char* psource );

    /// Copy a string from source into pinto, with a filter.
    /// Will only copy characters where the filter function returns true, otherwise the character from source will be skipped.
    /// Serves as an alternative for strncpy. Not super optimised,
    /// but has consistent interface and behaviour on all platforms.
    /// Always null terminates, so if count == 1 pinto will always be a single '\0', and return 0.
    /// Does not pad out the rest of the count with null terminators.
    ///
    /// Note that count should NEVER exceed the size of the destination buffer.
    ///
    /// @return the length of the string in pinto (excluding terminating '\0'), or 0 on failure.
    ///         If it returns a value less than count, you know that the copy was truncated or some characters were filtered out.
    ///
    static uint32_t Copy( char* pinto, uint32_t count, const char* psource, bool( *pfilter )( char ) );

    /// Parse a number in a string into a real value.  Parses strictly
    /// as it is used for parsing data from another machine. The criteria
    /// for a valid string is the same as strtof with some extra criteria:
    ///
    /// an optional sign character( +or - ), followed by one of :
    /// A sequence of digits, optionally containing a decimal - point character( . ),
    /// optionally followed by an exponent part( an e or E character followed by an optional sign and a sequence of digits ).
    /// A 0x or 0X prefix, then a sequence of hexadecimal digits( as in isxdigit ) optionally containing a period which separates
    /// the whole and fractional number parts.Optionally followed by a power of 2 exponent( a p or P character followed by an optional
    /// sign and a sequence of hexadecimal digits ).
    ///
    /// The number must parse all the way to the end of the string.
    /// INF or INFINITY( ignoring case ) will fail to parse.
    /// NAN or NANsequence( ignoring case ), where sequence is a sequence of characters, where each character is either an alphanumeric character
    /// (as in isalnum) or the underscore character(_) will also fail to parse.
    ///
    /// @param pstring  the null terminated string to parse
    /// @param value    on return, contains the parsed value.  The
    ///                 value is not updated unless the string is
    ///                 parsed
    ///
    /// @return         true if the value was parsed successfully
    ///
    static bool ConvertToFloat( const char* pstring, float& value );


    /// Parse a number in a string into a real value.  Parses strictly
    /// as it is used for parsing data from another machine. The criteria
    /// for a valid string is the same as strtod with some extra criteria:
    ///
    /// an optional sign character( +or - ), followed by one of :
    /// A sequence of digits, optionally containing a decimal - point character( . ),
    /// optionally followed by an exponent part( an e or E character followed by an optional sign and a sequence of digits ).
    /// A 0x or 0X prefix, then a sequence of hexadecimal digits( as in isxdigit ) optionally containing a period which separates
    /// the whole and fractional number parts.Optionally followed by a power of 2 exponent( a p or P character followed by an optional
    /// sign and a sequence of hexadecimal digits ).
    ///
    /// The number must parse all the way to the end of the string.
    /// INF or INFINITY( ignoring case ) will fail to parse.
    /// NAN or NANsequence( ignoring case ), where sequence is a sequence of characters, where each character is either an alphanumeric character
    /// (as in isalnum) or the underscore character(_) will also fail to parse.
    ///
    /// @param pstring  the null terminated string to parse
    /// @param value    on return, contains the parsed value.  The
    ///                 value is not updated unless the string is
    ///                 parsed
    ///
    /// @return         true if the value was parsed successfully
    ///
    static bool ConvertToDouble( const char* pstring, double& value );

    /// Parse a decimal number in a string into an integer value.
    /// Parses strictly as it is used for parsing data from another machine.
    /// The criteria for a valid string is exactly the same as atoi()
    ///
    /// @param pstring  the string to parse
    /// @param value    on return, contains the parsed value (not updated unless the string is fully parsed)
    ///
    /// @return         true if the value was parsed successfully
    ///
    static bool ConvertToInteger( const char* pstring, int32_t& value );

    /// Parse a hex number in a string into an integer value.
    /// Parses strictly as it is used for parsing data from another machine.
    /// The criteria for a valid string is exactly the same as strtoul() / strtoull()
    ///
    /// @param pstring  the string to parse
    /// @param value    on return, contains the parsed value (not updated unless the string is fully parsed)
    ///
    /// @return         true if the value was parsed successfully
    ///
    static bool ConvertToIntegerFromHex( const char* pstring, uint32_t& value );

    /// Attempt to parse one or more ASCII HEX digit characters into a number, and check it is within some limits.
    /// Default is to parse a single character.
    /// NOTE that anything bigger than 8-bit is parsed as BIG-Endian!!!
    /// If 'ndigits' is UINT32_MAX, function will stop on first non-digit character, and will succeed provided the result is
    /// within the limits.
    ///
    /// @return true on success, false on failure (result is left unchanged on failure)
    ///
    static bool ParseHexDigits( const char* pinputString, uint32_t& result, uint32_t min = 0, uint32_t max = 15, uint32_t ndigits = 1 );


    /// Parse a hex number in a string into an integer value.
    /// Parses strictly as it is used for parsing data from another machine.
    /// The criteria for a valid string is exactly the same as strtoul() / strtoull()
    ///
    /// @param pstring  the string to parse
    /// @param value    on return, contains the parsed value (not updated unless the string is fully parsed)
    ///
    /// @return         true if the value was parsed successfully
    ///
    //static bool ConvertToIntegerFromHex( const char* pstring, uint32_t& value );
    static bool ConvertToIntegerFromHexLong( const char* pstring, uint64_t& value );

    // Attempt to parse one or more ASCII digit characters into a number, and check it is within some limits.
    // Default is to parse a single character.
    // If 'ndigits' is UINT32_MAX, function will stop on first non-digit character, and will succeed provided the result is
    // within the limits.
    //
    // @return true on success, false on failure (result is left unchanged on failure)
    //
    static bool ParseDigits( const char* pinputString, uint32_t& result, uint32_t min = 0, uint32_t max = 9, uint32_t ndigits = 1 );

    //
    // PENDING: Methods below are untested. Check when unit tests are working and replace
    //          mothod calls to strcasecmp, strncasecmp, and strdup in AVX3 project.

    /// Convert to a lower case alphabet if the given character is an upper case alphabet.
    ///
    /// @return The lower case alphabet value if upperChar is an upper case alphabet A-Z.
    ///         Otherwise it returns the same character.
    ///
    static char ToLower(const char upperChar);

    /// Convert to an upper case alphabet if the given character is a lower case alphabet.
    ///
    /// @return The upper case alphabet value if lowerChar is an lower case alphabet a-z.
    ///         Otherwise it returns the same character.
    ///
    static char ToUpper( const char lowerChar );

    /// Compare two null-terminated strings without case sensitivity for the first n characters.
    ///
    /// @param pstring1 null-terminated string 1 to be compared
    /// @param pstring2 null-terminated string 2 to be compared
    /// @param count    the first n number of characters
    ///
    /// @return Less than 0 if string1 less than string2
    ///         0 if string1 equivalent to string2
    ///         Greater than 0 if string1 greater than string2
    ///
    static int CompareCaseInsensitive(const char* pstring1, const char* pstring2, uint32_t count);

    /// Compare two null-terminated strings without case sensitivity.
    ///
    /// @param pstring1 null-terminated string 1 to be compared
    /// @param pstring2 null-terminated string 2 to be compared
    ///
    /// @return Less than 0 if string1 less than string2
    ///         0 if string1 equivalent to string2
    ///         Greater than 0 if string1 greater than string2
    ///
    static int CompareCaseInsensitive(const char* pstring1, const char* pstring2);

    /// Compare two null-terminated strings with case sensitivity.
    /// Basically a constexpr copy of strcmp.
    ///
    /// @param pstring1 null-terminated string 1 to be compared
    /// @param pstring2 null-terminated string 2 to be compared
    ///
    /// @return Less than 0 if string1 less than string2
    ///         0 if string1 equivalent to string2
    ///         Greater than 0 if string1 greater than string2
    ///
    static constexpr int CompareCaseSensitive( const char* pstring1, const char* pstring2 )
    {
        while ( *pstring1 != '\0' && ( *pstring1 == *pstring2 ) )
        {
            pstring1++;
            pstring2++;
        }
        // The C standard compares as unsigned char, so we will too
        return ( static_cast<const unsigned char>( *pstring1 ) - static_cast<const unsigned char>( *pstring2 ) );
    }

    /// Make a copy of the given null-terminated string into a newly reserved space.
    ///
    /// @param pstring   the string to be duplicated
    ///
    /// @return A pointer to the storage space containing the copied string if success.
    ///         Otherwise a null pointer.
    ///
    static char* DuplicateString(const char* pstring);

    /// Finds the first occurrence of a null-terminated sub string in another null-terminated string.
    ///
    /// @param pstring    the string be searched
    /// @param psubString the searching sub string
    ///
    /// @return A pointer pointed to the start of the sub string located in pstring if found.
    ///         Otherwise, it returns a null pointer.
    ///
    static const char* LocateSubString(const char* pstring, const char* psubString);

    /// Finds the first occurrence of a character in another null-terminated string.
    ///
    /// @param pstring    the string be searched
    /// @param character  the character to find
    ///
    /// @return A pointer pointed to the character in the given string if found.
    ///         Otherwise, it returns a null pointer.
    ///         Note that as '\0' is not "in" the string, Locate( pstring, '\0' );
    ///         will always return nullptr.
    ///
    static const char* Locate( const char* pstring, char character );

    /// Check if a null-terminated string starts with with another null-terminated string.
    ///
    /// @param pstring    the string be searched
    /// @param pcandidate the candidate for the start of the string
    ///
    /// @return True string starts with candidate.
    ///
    static bool StartsWith( const char* pstring, const char* pcandidate );

    /// Check if a null-terminated string ends with with another null-terminated string.
    ///
    /// @param pstring    the string be searched
    /// @param pending    the searching ending string
    ///
    /// @return True string ends with ending.
    ///
    static bool EndsWith( const char* pstring, const char* pending );

    /// Gets the length in bytes of a string.
    ///
    /// @return The length of the string if it is null-terminated and its length does not exceed maximumLength.
    ///         Zero if pstring is nullptr.
    ///         maximumLength if string is not null-terminated or its length exceeds maximumLength.
    ///         Note that for UTF-8 encoded strings this will return the length in bytes,
    ///         which may or may not be equal to the number of Unicode characters the string contains.
    ///
    static uint32_t Length( const char* pstring, uint32_t maximumLength = UINT32_MAX );

    /// Combines the content of two strings into the first string.
    ///
    /// It is required that the first argument contains enough free space to add the second argument.
    /// If not, only remaining space will be filled, or in cases of failure or null arguments,
    /// the string will remain unchanged.
    ///
    /// @return Final assigned length of destination, or zero if destination is not usable.
    ///
    static uint32_t Concatenate( char* pinto, uint32_t intoSize, const char* paddendum );

    /// Combines the content of two strings into the first string, with a filter.
    /// Will only copy characters where the filter function returns true, otherwise the character from source will be skipped.
    ///
    /// It is required that the first argument contains enough free space to add the second argument.
    /// If not, only remaining space will be filled, or in cases of failure or null arguments,
    /// the string will remain unchanged.
    ///
    /// @return Final assigned length of destination, or zero if destination is not usable.
    ///
    static uint32_t Concatenate( char* pinto, uint32_t intoSize, const char* paddendum, bool( *pfilter )( char ) );

private:

    static const char _UpperToLowerOffset = 32;
};

}
