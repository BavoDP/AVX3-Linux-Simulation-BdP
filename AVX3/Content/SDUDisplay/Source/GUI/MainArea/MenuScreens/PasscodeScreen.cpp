/// Base Passcode Screen Class to manage Passcode Menu Screens in the MainScreen area
///

// Includes
#include "PasscodeScreen.h"
#include "PasscodeDigits.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

AVX3::PasscodeScreen::PasscodeScreen( PasscodeViewModel& passcodeViewModel ) :
    _passcodeViewModel( passcodeViewModel )
{}

void PasscodeScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _passcodeViewModel.Refresh();
}

void PasscodeScreen::EnterFromTop()
{
    // Start over with the prompt turned off
    _passcodeViewModel.SetCursor( 0 );
    for ( uint_fast8_t i = 0; i < _passcodeViewModel.DigitCount(); i++ )
    {
        _passcodeViewModel.SetDigit( i, (uint32_t)SpecialDigitValues::DigitNone );
    }
    _passcodeViewModel.SetDigit( 0, 0 );

    _passcodeViewModel.SetPrompt( false );

    Refresh();
}

void PasscodeScreen::NotifyFailed()
{
    // Start over and turn the prompt on
    _passcodeViewModel.SetCursor( 0 );
    for ( uint_fast8_t i = 0; i < _passcodeViewModel.DigitCount(); i++ )
    {
        _passcodeViewModel.SetDigit( i, (uint32_t)SpecialDigitValues::DigitNone );
    }
    _passcodeViewModel.SetDigit( 0, 0 );

    _passcodeViewModel.SetPrompt( true );
}

void PasscodeScreen::HandleNavUp()
{
    uint32_t cursor = _passcodeViewModel.Cursor();
    uint32_t current = _passcodeViewModel.Digit(cursor);
    if ( current == (uint32_t)SpecialDigitValues::DigitHighestNumerical )
    {
        if ( cursor == 0 )
        {
            // Don't allow back arrow on the first digit
            current = 0;
        }
        else
        {
            current = (uint8_t)SpecialDigitValues::DigitBackArrow;
        }
    }
    else if ( current == (uint8_t)SpecialDigitValues::DigitBackArrow )
    {
        current = 0;
    }
    else
    {
        current++;
    }
    _passcodeViewModel.SetDigit( cursor, current );
}

void PasscodeScreen::HandleNavSelect()
{
    uint32_t cursor = _passcodeViewModel.Cursor();
    uint32_t current = _passcodeViewModel.Digit( cursor );
    if ( current == (uint32_t)SpecialDigitValues::DigitBackArrow )
    {
        if ( cursor > 0 )
        {
            _passcodeViewModel.SetDigit( cursor, (uint32_t)SpecialDigitValues::DigitNone );
            _passcodeViewModel.SetCursor( cursor - 1 );
        }
        else
        {
            // Cursor already at start, this option shouldn't be available
            _DEBUG_ASSERT_( false );
        }
    }
    else if ( current == (uint32_t)SpecialDigitValues::DigitNone )
    {
        // DigitNone in currently selected digit box. This shouldn't happen.
        _DEBUG_ASSERT_( false );
    }
    else if ( cursor < _passcodeViewModel.DigitCount() - 1 )
    {
        // Go to next
        _passcodeViewModel.SetCursor( cursor + 1 );
        _passcodeViewModel.SetDigit( cursor + 1, 0 );
    }
    else
    {
        // Determine the number from reading the digits
        uint32_t passcode = 0;
        uint16_t placeMultiplier = 1;
        bool entryValid = true;
        for ( uint_fast8_t i = 0; i < _passcodeViewModel.DigitCount(); i++ )
        {
            uint32_t digit = _passcodeViewModel.Digit( _passcodeViewModel.DigitCount() - 1 - i );
            if ( ( digit == (uint32_t)SpecialDigitValues::DigitNone ) ||
               ( digit == (uint32_t)SpecialDigitValues::DigitBackArrow ) ||
               ( digit > (uint32_t)SpecialDigitValues::DigitHighestNumerical ) )
            {
                entryValid = false;
            }
            else
            {
                passcode += ( placeMultiplier * digit );
                placeMultiplier *= 10;
            }
        }
        entryValid &= ( passcode <= _passcodeViewModel.PasscodeMaximum() );
        // Something has gone wrong with our input processing
        _DEBUG_ASSERT_( entryValid );
        if ( entryValid )
        {
            ValidPasscodeEntryAction( passcode );
        }
        else
        {
            // Start again
            NotifyFailed();
        }
    }
}

void PasscodeScreen::HandleNavDown()
{
    uint32_t cursor = _passcodeViewModel.Cursor();
    uint32_t current = _passcodeViewModel.Digit( cursor );
    if ( current == 0 )
    {
        if ( cursor == 0 )
        {
            // Don't allow back arrow on the first digit
            current = (uint32_t)SpecialDigitValues::DigitHighestNumerical;
        }
        else
        {
            current = (uint32_t)SpecialDigitValues::DigitBackArrow;
        }
    }
    else if ( current == (uint32_t)SpecialDigitValues::DigitBackArrow )
    {
        current = (uint32_t)SpecialDigitValues::DigitHighestNumerical;
    }
    else
    {
        current--;
    }
    _passcodeViewModel.SetDigit( cursor, current );
}
