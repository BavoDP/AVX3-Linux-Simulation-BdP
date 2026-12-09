/// A class to manage an alarm overlay screen in the LCU
///

// Includes
#include "GUI/AlarmOverlayScreen.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJDataUtilities/DataHelpers.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::RTE::Utilities;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

AlarmOverlayScreen::AlarmOverlayScreen( const char* ptextLine1, const char* ptextLine2 ) :
    AlertOverlayScreen( Widgets::Red, "ALARM", ptextLine1, ptextLine2 )
{}

void AlarmOverlayScreen::Draw( HamJet::Drivers::GraphicsDriver& graphicsDriver )
{
    AssignAlarmCountDependentTitleText();
    AlertOverlayScreen::Draw( graphicsDriver );
}


void AlarmOverlayScreen::SetAlarmCount( int32_t alarmCount )
{
    _alarmCount = alarmCount;
}

void AlarmOverlayScreen::AssignAlarmCountDependentTitleText()
{
    if ( _alarmCount > 1 )
    {
        StringHelper::Format( _titleText, NUM_ELEMS( _titleText ), "%d ALARMS", _alarmCount );
        _title.pText = _titleText;
    }
    else
    {
        _title.pText = "ALARM";
    }
}
