/// The ViewModel for the Alarm Menu Screen
///

#pragma once

#include "SubmenuViewModel.h"

namespace AVX3
{
    class AlarmMenuViewModel : public SubmenuViewModel
    {
    public:
        AlarmMenuViewModel() :
            SubmenuViewModel( "menu_alarm",
                              SDUGUITypes::MenuBackground::Red,
                              QString( "Alarms" ),
                              QUrl( "Alarm.svg" ),
                              false )
        {
        }
    };

}
