/// The ViewModel for the Unexpected Unit List Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class UnexpectedUnitListViewModel : public TextListViewModel
    {
    public:
        UnexpectedUnitListViewModel() :
            TextListViewModel( "unexpected_units",
                               SDUGUITypes::MenuBackground::Blue,
                               QString( "Unexpected Units" ) )
        {
        }
    };
}
