/// Provides helpful platform independant wrappers for C style (char*) strings.
///
/// @file   StringHelper.cpp
/// @date   03/03/2017
///

// Includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Memory/SystemHeap.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE;


// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
namespace
{
    // StringHelper declared overloads of Copy and Concatenate that have optional filter functions.
    // We don't want the overload without a filter to take any performance hit, but we also don't want
    // to write multiple copies of these functions that are duplicated except for a single check.
    // So these internal implementations take the filter as a function object, as a template type parameter.
    // Because of this, the compiler is able to "see through" implementations and optimise accordingly,
    // which it couldn't do with a function pointer.
    // At -O2, this means that using the NoFilter function object generates identical code to a hand-coded
    // implementation that has no filtering check at all.
    // This lets us reduce duplication without incurring any extra runtime overhead for cases where no filtering is required.
    template<typename F>
    uint32_t CopyImpl( char* pinto, uint32_t count, const char* psource, const F& filter )
    {
        uint32_t copied = 0;
        if ( ( pinto == nullptr ) || ( count == 0 ) )
        {
            // Do nothing
        }
        else if ( ( count == 1 ) || ( psource == nullptr ) )
        {
            // Just null terminate
            pinto[0] = '\0';
        }
        else
        {
            // Copy each character until there's only one space left, or we hit the end of the source string
            // Note this won't copy the null terminator from psource, so we always null terminate
            while ( ( copied < count - 1 ) && ( *psource != '\0' ) )
            {
                if ( filter( *psource ) )
                {
                    pinto[copied++] = *psource;
                }
                // else: Skip
                psource++;
            }
            // null terminate
            pinto[copied] = '\0';
        }

        return copied;
    }

    template<typename F>
    uint32_t ConcatenateImpl( char* pinto, uint32_t intoSize, const char* paddendum, const F& filter )
    {
        // Safely handle unsafe buffer
        if ( ( pinto == nullptr ) || ( intoSize == 0 ) )
        {
            return 0;
        }

        uint32_t intoLength = Utilities::StringHelper::Length( pinto, ( intoSize - 1 ) );

        // Safely handle unsafe addendum
        if ( paddendum == nullptr )
        {
            return intoLength;
        }

        uint32_t added = 0;
        // Copy each character until there's only one space left, or we hit the end of the source string
        // Note this won't copy the null terminator from paddendum, so we always null terminate
        while ( ( intoLength < ( intoSize - 1 ) ) && ( paddendum[added] != '\0' ) )
        {
            if ( filter( paddendum[added] ) )
            {
                pinto[intoLength++] = paddendum[added];
            }
            // else: skip
            added++;
        }
        // null terminate
        pinto[intoLength] = '\0';

        return intoLength;
    }

    // This is deliberately a lambda, so it has a unique type and the compiler is able to optimise it away.
    // This forces the compiler to generate multiple copies of CopyImpl and ConcatenateImpl, which can sometimes be a bad thing
    // but is exactly what we want to happen here, so that in the NoFilter implementation the branch for filtering can be
    // completely optimised out, leaving the generated code exactly the way it was before the addition of filtering.
    // If this were just a function, the compiler would generate a single F=bool(char) implementation without this optimisation.
    constexpr auto NoFilter = []( [[maybe_unused]] char c ) { return true; };
}

namespace HamJet::RTE::Utilities
{

int32_t StringHelper::Format( char* pinto, uint32_t count, const char* pformat, ... )
{
    va_list args;
    va_start( args, pformat );
    int32_t written = VFormat( pinto, count, pformat, args );
    va_end( args );

    return written;
}

uint32_t StringHelper::Copy( char* pinto, uint32_t count, const char* psource )
{
    return CopyImpl( pinto, count, psource, NoFilter );
}

uint32_t StringHelper::Copy( char* pinto, uint32_t count, const char* psource, bool( *pfilter )( char ) )
{
    // If the caller has chosen this overload, they will have probably have specified a non-nullptr filter.
    // In this case, use a capturing lambda to wrap the filter function pointer in a function object.
    // Because we are not using std::function, it's fine to use a capturing lambda here.
    // If the caller has given us a nullptr filter, we'll just call the non-filtering overload for them.
    return ( pfilter != nullptr ) ? CopyImpl( pinto, count, psource, [=]( char c ) { return ( *pfilter )( c ); } )
                                  : Copy( pinto, count, psource );
}

bool StringHelper::ConvertToFloat( const char* pstring, float& value )
{
    bool parsedOK = false;
    // strtof will return 0.000 for "", which we don't want!
    if ( ( pstring != nullptr ) && ( pstring[0] != '\0' ) )
    {
        char* pend;
        float temp = strtof( pstring, &pend );
        if ( ( pend != nullptr ) && ( *pend == '\0' ) )
        {
            // Only accept finite numbers (not NaN or infinite)
            if ( Math::IsFinite( temp ) )
            {
                value = temp;
                parsedOK = true;
            }
        }
    }
    return parsedOK;
}

bool StringHelper::ConvertToDouble( const char* pstring, double& value )
{
    bool parsedOK = false;
    // strtod will return 0.000 for "", which we don't want!
    if ( ( pstring != nullptr ) && ( pstring[0] != '\0' ) )
    {
        char* pend;
        double temp = strtod( pstring, &pend );
        if ( ( pend != nullptr ) && ( *pend == '\0' ) )
        {
            // Only accept finite numbers (not NaN or infinite)
            if ( Math::IsFinite( temp ) )
            {
                value = temp;
                parsedOK = true;
            }
        }
    }
    return parsedOK;
}

bool StringHelper::ConvertToInteger( const char* pstring, int32_t& value )
{
    // Assume failure until proven otherwise
    bool parsedOK = false;

    if ( pstring != nullptr )
    {
        int32_t result = strtol( pstring, nullptr, 10 );
        if ( result != 0L )
        {
            // Any non-zero result must be valid
            value = result;
            parsedOK = true;
        }
        else
        {
            // strtol() will return 0 for "" or "$#@" or "  \m/ Metallica Rulz \m/", which we don't want! We want to count these as errors!
            // So check that any '0' value IS actually 0 (i.e. "\s*0", "\s*+0", "\s*-0" ONLY) - otherwise it's an error...
            // Jump over ANY whitespace
            while ( (*pstring != '\0') &&
                    ((*pstring == '\t') || (*pstring == '\n') || (*pstring == '\v') || (*pstring == '\f') || (*pstring == '\r') || (*pstring == ' ')) )
            {
                pstring++;
            }
            if ( (*pstring == '+') || (*pstring == '-') )
            {
                pstring++;
            }
            if ( '0' == *pstring )
            {
                // ACTUALLY '0' - for reals...
                value = result;
                parsedOK = true;
            }
        }
    }
    return parsedOK;
}

bool StringHelper::ConvertToIntegerFromHex( const char* pstring, uint32_t& value )
{
    // Assume failure until proven otherwise
    bool parsedOK = false;

    if ( pstring != nullptr )
    {
        uint32_t result = strtoul( pstring, nullptr, 16 );
        if ( result != 0uL )
        {
            // Any non-zero result must be valid
            value = result;
            parsedOK = true;
        }
        else
        {
            // strtoul() will return 0 for "" or "$#@" or "  \m/ Metallica Rulz \m/", which we don't want! We want to count these as errors!
            // So check that any '0' value IS actually 0 (i.e. "\s*[0x]0", "\s*+[0x]0", "\s*-[0x]0" ONLY) - otherwise it's an error...
            // Jump over ANY whitespace
            while ( (*pstring != '\0') &&
                ((*pstring == '\t') || (*pstring == '\n') || (*pstring == '\v') || (*pstring == '\f') || (*pstring == '\r') || (*pstring == ' ')) )
            {
                pstring++;
            }
            if ( (*pstring == '+') || (*pstring == '-') )
            {
                pstring++;
            }
            if ( ('0' == *pstring) && ( ('x' != *(pstring + 1)) || ('0' == *(pstring + 2)) ) )
            {
                // ACTUALLY '0' - for reals...
                value = result;
                parsedOK = true;
            }
        }
    }
    return parsedOK;
}

bool StringHelper::ConvertToIntegerFromHexLong( const char* pstring, uint64_t& value )
{
    // Assume failure until proven otherwise
    bool parsedOK = false;

    if ( pstring != nullptr )
    {
        uint64_t result = strtoull( pstring, nullptr, 16 );
        if ( result != 0uL )
        {
            // Any non-zero result must be valid
            value = result;
            parsedOK = true;
        }
        else
        {
            // strtoul() will return 0 for "" or "$#@" or "  \m/ Metallica Rulz \m/", which we don't want! We want to count these as errors!
            // So check that any '0' value IS actually 0 (i.e. "\s*[0x]0", "\s*+[0x]0", "\s*-[0x]0" ONLY) - otherwise it's an error...
            // Jump over ANY whitespace
            while ( ( *pstring != '\0' ) &&
                ( ( *pstring == '\t' ) || ( *pstring == '\n' ) || ( *pstring == '\v' ) || ( *pstring == '\f' ) || ( *pstring == '\r' ) || ( *pstring == ' ' ) ) )
            {
                pstring++;
            }
            if ( ( *pstring == '+' ) || ( *pstring == '-' ) )
            {
                pstring++;
            }
            if ( ( '0' == *pstring ) && ( ( 'x' != *( pstring + 1 ) ) || ( '0' == *( pstring + 2 ) ) ) )
            {
                // ACTUALLY '0' - for reals...
                value = result;
                parsedOK = true;
            }
        }
    }
    return parsedOK;
}

bool StringHelper::ParseDigits( const char* pinputString, uint32_t& result, uint32_t min, uint32_t max, uint32_t ndigits )
{
    uint32_t temp = 0;
    for ( uint32_t i = 0; i < ndigits; i++, pinputString++ )
    {
        if ( ( *pinputString < '0' ) || ( '9' < *pinputString ) )
        {
            if ( ( ndigits == UINT32_MAX ) && ( i > 0 ) )
            {
                // "Go As Far As Possible" Mode - exit the 'for' loop and check we're within the limits
                break;
            }
            // Invalid (non-digit) character - FAIL!
            return false;
        }
        temp *= 10;
        temp += *pinputString - '0';
    }
    if ( ( ( min != 0 ) && ( temp < min ) ) || ( max < temp ) )
    {
        // Out-Of-Range - FAIL!
        return false;
    }
    // PASS!
    result = temp;
    return true;
}

bool StringHelper::ParseHexDigits( const char* pinputString, uint32_t& result, uint32_t min /*=0*/, uint32_t max /*=15*/, uint32_t ndigits /*=1*/ )
{
    if ( pinputString == nullptr )
    {
        return false;
    }
    uint32_t temp = 0;
    for ( uint32_t i = 0; i < ndigits; i++, pinputString++ )
    {
        if (   (*pinputString < '0') ||
             ( ('9' < *pinputString) && (*pinputString < 'A') ) ||
             ( ('F' < *pinputString) && (*pinputString < 'a') ) ||
               ('f' < *pinputString) )
        {
            // Not a valid HEX-digit character
            if ( (ndigits == UINT32_MAX) && (i > 0) )
            {
                // "Go As Far As Possible" Mode - exit the 'for' loop and check we're within the limits
                break;
            }
            // Invalid (non-digit) character - FAIL!
            return false;
        }
        // IS a valid HEX-digit character - add to the total...
        temp *= 0x10;
        if ( 'a' <= *pinputString )
        {
            temp += *pinputString - 'a' + 10;
        }
        else if ( 'A' <= *pinputString )
        {
            temp += *pinputString - 'A' + 10;
        }
        else
        {
            temp += *pinputString - '0';
        }
    }
    if ( ((min != 0) && (temp < min)) || (max < temp) )
    {
        // Out-Of-Range - FAIL!
        return false;
    }
    // PASS!
    result = temp;
    return true;
}

char StringHelper::ToLower(const char upperChar)
{
    char lower = upperChar;
    if ( (lower >= 'A') && (lower <= 'Z') )
    {
        lower += _UpperToLowerOffset;
    }
    return lower;
}

char StringHelper::ToUpper( const char lowerChar )
{
    char upper = lowerChar;
    if ( ( upper >= 'a' ) && ( upper <= 'z' ) )
    {
        upper -= _UpperToLowerOffset;
    }
    return upper;
}

int StringHelper::CompareCaseInsensitive(const char* pstring1, const char* pstring2, uint32_t count)
{
    int result = 0;
    uint32_t i = 0;
    while ( ( result == 0 ) && ( i < count ) )
    {
        result = ToLower( pstring1[i] ) - ToLower( pstring2[i] );

        // End of either strings.
        if ( (pstring1[i] == '\0') || (pstring2[i] == '\0') )
        {
            break;
        }
        else
        {
            i++;
        }
    }
    return result;
}

int StringHelper::CompareCaseInsensitive(const char* pstring1, const char* pstring2)
{
    uint32_t minLength = Math::Min( strlen(pstring1), strlen(pstring2) );
    // Compare including the null terminator.
    return CompareCaseInsensitive( pstring1, pstring2, minLength + 1 );
}

char* StringHelper::DuplicateString(const char* pstring)
{
    if ( pstring == nullptr )
    {
        // Nothing to duplicate.
        return nullptr;
    }

    int bufferSize = strlen(pstring) + 1;
    char* pdupString = new char[bufferSize];
    if ( pdupString != nullptr )
    {
        Copy( pdupString, bufferSize, pstring );
    }
    return pdupString;
}

const char* StringHelper::LocateSubString(const char* pstring, const char* psubString)
{
    if ( (pstring == nullptr) || (psubString==nullptr) )
    {
        return nullptr;
    }

    // Find the first instance of the first character in the substring, then check the remaining
    // characters (ie, the result must start with the substring).
    // Repeat if the check of the remaining characters fails, until we can no longer Locate
    // the first character.
    pstring = Locate( pstring, psubString[0] );
    while ( pstring != nullptr )
    {
        // We know that pstring[0] == psubString[0] already,
        // and we know that pstring[0] != '\0',
        // So in this block we can safely access the string starting from the next character
        // in both strings.
        // However, if the substring is only one character, we have found it, so return it straight away.
        // StartsWith( ..., "" ) will always return false.
        if ( ( psubString[1] == '\0' ) ||
             ( StartsWith( pstring + 1, psubString + 1 ) ) )
        {
            return pstring;
        }
        else
        {
            // Find the next candidate
            pstring = Locate( pstring + 1, psubString[0] );
        }
    }

    // Not found
    return nullptr;
}

const char* StringHelper::Locate( const char* pstring, char character )
{
    if ( ( pstring == nullptr ) || ( character == '\0' ) )
    {
        return nullptr;
    }

    while ( *pstring != character )
    {
        if ( *pstring == '\0' )
        {
            // Hit the end of the string without finding it
            return nullptr;
        }
        pstring++;
    }

    // At this point, pstring is either nullptr or is pointing to the character
    return pstring;
}

bool StringHelper::StartsWith( const char* pstring, const char* pcandidate )
{
    // Return false if either string is null or empty (empty pstring will be caught automatically later)
    if ( pstring == nullptr ||
         pcandidate == nullptr ||
         *pcandidate == '\0')
    {
        return false;
    }

    while ( *pcandidate != '\0' )
    {
        // We know here that *pcandidate is not \0,
        // so if *pstring is \0 then it will bung out here,
        // without needing an extra check.
        if ( *pstring != *pcandidate )
        {
            return false;
        }
        pstring++;
        pcandidate++;
    }

    // Got to the end of the candidate string
    return true;
}

bool StringHelper::EndsWith( const char* pstring, const char* pending )
{
    // Could be made more efficient by searching from the end, but at least it's correct...
    // Find the last instance of the ending string as a substring in the given string.
    // We'll know it's the end if the length of the remaining string
    // is equal to the length of the ending we're looking for.
    pstring = LocateSubString( pstring, pending );
    while ( pstring != nullptr )
    {
        if ( strlen( pstring ) == strlen( pending ) )
        {
            return true;
        }
        else
        {
            pstring = LocateSubString( pstring + 1, pending );
        }
    }

    // Didn't find an instance of the ending at the end of the string
    return false;
}

uint32_t StringHelper::Length( const char * pstring, uint32_t maximumLength /* = UINT32_MAX */ )
{
    uint32_t length = 0;
    if ( pstring != nullptr )
    {
        length = strnlen( pstring, maximumLength );
    }
    else
    {
        // nullptr
    }
    return length;
}

uint32_t StringHelper::Concatenate( char* pinto, uint32_t intoSize, const char* paddendum )
{
    return ConcatenateImpl( pinto, intoSize, paddendum, NoFilter );
}

uint32_t StringHelper::Concatenate( char* pinto, uint32_t intoSize, const char* paddendum, bool( *pfilter )( char ) )
{
    // If the caller has chosen this overload, they will have probably have specified a non-nullptr filter.
    // In this case, use a capturing lambda to wrap the filter function pointer in a function object.
    // Because we are not using std::function, it's fine to use a capturing lambda here.
    // If the caller has given us a nullptr filter, we'll just call the non-filtering overload for them.
    return ( pfilter != nullptr ) ? ConcatenateImpl( pinto, intoSize, paddendum, [=]( char c ) { return ( *pfilter )( c ); } )
                                  : Concatenate( pinto, intoSize, paddendum );
}

}
