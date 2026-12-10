/// The ViewModel for the Alarm Details Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class AlarmDetailsViewModel : public TextListViewModel
    {
    public:
        AlarmDetailsViewModel() :
            TextListViewModel( "alarm_details",
                               SDUGUITypes::MenuBackground::Red,
                               QString( "Alarm Details" ) )
        {}
    };

}
