/// Class to manage the Wifi Passcode Menu Screen in the MainScreen area
///

// Includes
#include "SupportPasscodeScreen.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

SupportPasscodeScreen::SupportPasscodeScreen( ConfirmationAttemptHandler* pconfirmationAttempt ) :
    PasscodeScreen( _supportPasscodeViewModel ),
    _confirmationAttempt( *pconfirmationAttempt )
{}


void SupportPasscodeScreen::ValidPasscodeEntryAction( uint32_t passcode )
{
    _confirmationAttempt( passcode );
}
