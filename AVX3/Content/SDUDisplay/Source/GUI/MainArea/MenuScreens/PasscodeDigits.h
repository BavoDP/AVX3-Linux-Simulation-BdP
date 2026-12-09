/// Class that models a passcode entry for display by a viewmodel in the GUI
///

#pragma once

// Includes
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3
{
enum class SpecialDigitValues : uint32_t
{
    /// Special values for Digit fields
    ///
    DigitHighestNumerical = 9,
    DigitNone = 10,
    DigitBackArrow = 11,
};

template <uint32_t digitCount>
class PasscodeDigits
{
public:

    PasscodeDigits( const char* pName ) :
        _digits( pName, "digit_", (uint32_t)SpecialDigitValues::DigitNone )
    {}

    /// Notification of changes to GUI attributes
    ///
    void Refresh() { _digits.NotifyChanged(); }

    /// Get the state of a Digit attribute in the passcode
    /// Each Digit holds a single digit corresponding to the user-entered passcode
    /// Returns DigitNone if the index is greater than DigitCount
    ///
    uint32_t Digit( uint32_t index )
    {
        if ( index >= digitCount )
        {
            // Invalid index
            _DEBUG_ASSERT_( false );
            return (uint32_t)SpecialDigitValues::DigitNone;
        }
        return _digits.Value( index );
    }

    /// Set the state of a Digit attribute in the passcode
    /// Each Digit holds a single digit corresponding to the user-entered passcode
    /// Returns false and has no effect if the index is greater than DigitCount
    ///
    bool SetDigit( uint32_t index, uint32_t value )
    {
        if ( index >= digitCount )
        {
            // Invalid index
            _DEBUG_ASSERT_( false );
            return false;
        }
        return _digits.SetValue( index, value );
    }

private:
    GUIAttributeList<uint32_t, digitCount> _digits;
};
}
