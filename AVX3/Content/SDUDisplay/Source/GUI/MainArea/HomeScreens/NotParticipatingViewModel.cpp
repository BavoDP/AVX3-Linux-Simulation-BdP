/// Class that models the status of Not Participating Screen for display on the GUI
///


#include "NotParticipatingViewModel.h"

using namespace AVX3;
using namespace HamJet::Types;

NotParticipatingViewModel::NotParticipatingViewModel( const char* pname ) :
    _splashScreen( pname, "splash", "" )
{ }

void NotParticipatingViewModel::Refresh()
{
    _splashScreen.NotifyChanged();
}

bool NotParticipatingViewModel::SetSplashScreen( const char* value )
{
    return _splashScreen.SetValue( value );
}

