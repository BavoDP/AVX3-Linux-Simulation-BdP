/// The ViewModel for the Propulsion Settings Menu
///

#pragma once

#include "SubmenuViewModel.h"

namespace AVX3
{
    class PropulsionSettingsMenuViewModel : public SubmenuViewModel
    {
    public:
        PropulsionSettingsMenuViewModel() :
            SubmenuViewModel( "menu_propulsion_settings",
                              SDUGUITypes::MenuBackground::HJBlue,
                              QString( "Propulsion Settings" ),
                              QUrl( "Jet.svg" ),
                              true )
        {
        }
    };
}
