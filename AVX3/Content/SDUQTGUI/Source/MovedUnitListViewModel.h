/// The ViewModel for the Moved Unit List Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class MovedUnitListViewModel : public TextListViewModel
    {
    public:
        MovedUnitListViewModel() :
            TextListViewModel( "moved_units",
                               SDUGUITypes::MenuBackground::Blue,
                               QString( "Moved Units" ) )
        {
        }
    };
}
