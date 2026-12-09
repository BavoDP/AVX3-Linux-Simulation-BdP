/// Class that models a passcode entry for display in the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3
{
class PasscodeViewModel : public ViewModel
{
public:

    /// @see ViewModel::Refresh
    ///
    void Refresh() override
    {
        _cursor.NotifyChanged();
        _prompt.NotifyChanged();
    }

    /// Get the state of the Passcode Cursor attribute
    /// This is the index of the Digit currently selected by the user.
    ///
    uint32_t Cursor() { return _cursor.Value(); }

    /// Set the state of the Passcode Cursor attribute
    /// This is the index of the Digit currently selected by the user.
    ///
    bool SetCursor( uint32_t value )
    {
        if ( value >= DigitCount() )
        {
            // Invalid value
            _DEBUG_ASSERT_( false );
            return false;
        }
        return _cursor.SetValue( value );
    }

    /// Set the state of the Passcode Prompt attribute
    /// This determines whether a prompt should be shown to the user.
    ///
    bool SetPrompt( bool value ) { return _prompt.SetValue( value ); }

    /// Get the state of a Digit attribute in the passcode
    /// Each Digit holds a single digit corresponding to the user-entered passcode
    /// Returns DigitNone if the index is greater than DigitCount
    ///
    virtual uint32_t Digit( uint32_t index ) = 0;

    /// Set the state of a Digit attribute in the passcode
    /// Each Digit holds a single digit corresponding to the user-entered passcode
    /// Returns false and has no effect if the index is greater than DigitCount
    ///
    virtual bool SetDigit( uint32_t index, uint32_t value ) = 0;

    /// Get the Count of Digits
    ///
    const uint32_t DigitCount() { return _DigitCount; }

    /// Returns the Maximum value of all entered digits as if they were a single integer
    /// Should be sourced from a Type's Maximum
    ///
    virtual uint32_t PasscodeMaximum() = 0;

private:

protected:
    /// Abstract class
    ///
    PasscodeViewModel( const char* pName, uint32_t digitCount ) :
        _pName( pName ),
        _DigitCount( digitCount ),
        _cursor( _pName, "cursor", 0 ),
        _prompt( _pName, "prompt", false ) {};

    const char* _pName;
    const uint32_t _DigitCount;

    // The templated attributes of this Model
    GUIAttribute<uint32_t> _cursor;
    GUIAttribute<bool> _prompt;
};
}
