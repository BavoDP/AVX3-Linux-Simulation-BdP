/// The ViewModel for the Adjustments Menu
///

#pragma once

#include "SubmenuViewModel.h"

namespace AVX3
{
    class AdjustmentsMenuViewModel : public SubmenuViewModel
    {
    public:
        AdjustmentsMenuViewModel() :
            SubmenuViewModel( "menu_adjustments",
                              SDUGUITypes::MenuBackground::DarkBlue,
                              QString( "Vessel Settings" ),
                              QUrl( "BoatIcon.svg" ),
                              true )
        {
        }
    };
}

