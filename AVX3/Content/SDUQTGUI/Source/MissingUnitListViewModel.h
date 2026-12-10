/// The ViewModel for the Missing Unit List Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class MissingUnitListViewModel : public TextListViewModel
    {
    public:
        MissingUnitListViewModel() :
            TextListViewModel( "missing_units",
                               SDUGUITypes::MenuBackground::Blue,
                               QString( "Missing Units" ) )
        {
        }
    };
}
