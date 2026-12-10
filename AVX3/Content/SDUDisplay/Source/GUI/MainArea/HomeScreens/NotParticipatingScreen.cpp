/// Static class to manage the Not Participating Screen in the MainScreen area
///

// Includes
#include "NotParticipatingScreen.h"

// Defines & Macros
using namespace AVX3;

// Local data
NotParticipatingViewModel NotParticipatingScreen::_screenViewModel( "not_participating" );

// Class Implementation

void NotParticipatingScreen::Refresh()
{
    // Refresh all
    _screenViewModel.Refresh();
}

void NotParticipatingScreen::SetSplashScreen( const char * value )
{
    _screenViewModel.SetSplashScreen( value );

    // call refresh as this may change from any home screen or from the menu.
    Refresh();
}
