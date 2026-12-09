/// The ViewModel for the Active Faults Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class ActiveFaultsViewModel : public TextListViewModel
    {
    public:
        ActiveFaultsViewModel() :
            TextListViewModel( "active_faults",
                               SDUGUITypes::MenuBackground::Red,
                               QString( "Active Faults" ) )
        {}
    };

}