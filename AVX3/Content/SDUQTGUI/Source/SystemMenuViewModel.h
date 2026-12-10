/// The ViewModel for the System Menu
///

#pragma once

#include "SubmenuViewModel.h"

namespace AVX3
{
    class SystemMenuViewModel : public SubmenuViewModel
    {
    public:
        SystemMenuViewModel() :
            SubmenuViewModel( "menu_system",
                              SDUGUITypes::MenuBackground::Blue,
                              QString( "Maintenance" ),
                              QUrl( "Service.svg" ),
                              false )
        {}
    };
}
