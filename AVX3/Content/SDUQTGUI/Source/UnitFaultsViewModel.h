/// The ViewModel for the Unit Faults Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class UnitFaultsViewModel : public TextListViewModel
    {
    public:
        UnitFaultsViewModel() :
            TextListViewModel( "unit_faults",
                               SDUGUITypes::MenuBackground::Red,
                               QString( "Unit Faults" ) )
        {
        }

    };
}
