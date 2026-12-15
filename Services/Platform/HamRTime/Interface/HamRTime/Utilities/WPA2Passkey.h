/// Generate a WPA2 Passkey from a given HJ Access Code
///
/// @file   WPA2Passkey.h
/// @date   28/03/2017
///

#ifndef __WPA2PASSKEY_H__
#define __WPA2PASSKEY_H__

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace RTE {
namespace Utilities
{
class WPA2Passkey
{
public:
    /// Get the WPA2 Passkey from a given HJ Passkey.
    /// Note that lengths do not include the terminating '\0'.
    /// No terminating '\0' is required, and they will be ignored.
    /// It will determine which algorithm to use based off the given accessCodeLength.
    /// If the given lengths are too long, it will apply the same algorithm but will truncate.
    /// If no Pepper is given, the default will be used.
    ///
    WPA2Passkey( const char* accessCode, const uint32_t accessCodeLength, const char* salt, const uint32_t saltLength,
        const char* pepper=DefaultPepper, const uint32_t pepperLength=DefaultPepperLength );
    
    /// Get the passkey.
    /// The return value WILL be null terminated.
    ///
    const char* GetPasskey() const { return _passkey; }

    /// Note: All lengths do not include a terminating '\0'
    static const uint32_t MaximumAccessCodeLength = 10;
    static const uint32_t MaximumSaltLength = 30;
    static const uint32_t MaximumPepperLength = 30;
    static const char DefaultPepper[];
    static const uint32_t DefaultPepperLength;

private:

    /// Anything less than this Access Code Length will result in the passkey being just the given access code.
    /// Anything equal to this Access Code Length will return the R1 algorithm.
    /// Anything greater than this Access Code Length will return the post-R1 algorithm.
    const uint32_t _R1AccessCodeLength = 4;

    /// Get the WPA2 Passkey using the old algorithm.
    /// This is used for SDUs that have 4 digit Access Codes.
    ///
    void CalculateR1Passkey( const char* accessCode );

    /// Get the WPA2 Passkey using the Post R1 algorithm.
    /// This is used for SDUs that have 5 digit passkeys
    ///
    void CalculatePostR1Passkey( const char* accessCode, const uint32_t accessCodeLength, const char* salt, const uint32_t saltLength,
        const char* pepper, const uint32_t pepperLength );

    // WPA2 Spec:
    static const uint32_t _WPA2MaximumPasskeyLength = 63;
    static const uint8_t _WPA2MinimumAllowedCharacter = 32;
    static const uint8_t _WPA2MaximumAllowedCharacter = 126;

    // Character width of 6 gives a kind of base64 encoding.
    static const uint8_t _CharacterWidth = 6;
    // The minimum character allowed in the passkey, which determines the 0 point of the base64 encoding.
    static const uint8_t _CharacterOffset = 58;
    static_assert( _CharacterOffset >= _WPA2MinimumAllowedCharacter, "Character Offset does not meet WPA2 requirments" );

    static const uint8_t _CharacterMaximum = _CharacterOffset + ( 1 << _CharacterWidth );
    static_assert( _CharacterMaximum <= _WPA2MaximumAllowedCharacter, "Character Maximum does not meet WPA2 requirements" );
    
    static const uint32_t _HashWidth = 256;
    static_assert( _HashWidth % 8 == 0, "Unsupported hash width." );
    static const uint32_t _HashLength = ( _HashWidth / 8 );
    // Round up the Hash Width to a multiple of Character Width so we can use Unpacker.
    // If this results in an extra byte, the bits left unspecified by the hash at the end will be set to zero.
    static const uint32_t _OverflowBitCount = ( _CharacterWidth - ( _HashWidth % _CharacterWidth ) );
    static const uint32_t _PasskeyWidth = ( _HashWidth + _OverflowBitCount );
    static_assert( _PasskeyWidth % _CharacterWidth == 0, "Incorrect Passkey Width Calculation" );

    static const uint32_t _PasskeyLength = ( _PasskeyWidth / _CharacterWidth );
    static_assert( ( _PasskeyLength ) <= _WPA2MaximumPasskeyLength, "Passkey Length does not meet WPA2 requirments" );

    // Get the required length of the hash array given the extra bits (may result in an extra byte)
    static const uint32_t _HashArrayLength = ( _HashWidth + _OverflowBitCount + 7 ) / 8;
    static_assert( ( ( _HashArrayLength == _HashLength)  || ( _HashArrayLength == _HashLength + 1 ) ), "Hash Array Length is not as expected" );

    // PostR1 Passkeys will always be exactly _PasskeyLength, the +1 is just for the null terminator
    char _passkey[_PasskeyLength + 1];

};


// Global data

// Macros

// Functions


} // namespace Utilities
} // namespace RTE
} // namespace HamJet

#endif // __WPA2PASSKEY_H__
