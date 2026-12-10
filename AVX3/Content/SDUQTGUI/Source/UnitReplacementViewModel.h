/// The ViewModel for the Unit Replacement Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class UnitReplacementViewModel : public TextListViewModel
    {
    public:
        UnitReplacementViewModel() :
            TextListViewModel( "unit_replacement",
                              SDUGUITypes::MenuBackground::Blue,
                              QString( "Unit Replacement" ) )
        {
        }
    };
}
