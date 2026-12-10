/// The ViewModel for the Active Alarms Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class ActiveAlarmsViewModel : public TextListViewModel
    {
    public:
        ActiveAlarmsViewModel() :
            TextListViewModel( "active_alarms",
                               SDUGUITypes::MenuBackground::Red,
                               QString( "Active Alarms" ) )
        {}
    };

}
