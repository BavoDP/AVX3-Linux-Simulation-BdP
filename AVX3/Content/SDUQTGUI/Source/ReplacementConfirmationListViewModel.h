/// The ViewModel for the Replacement Confirmation List Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class ReplacementConfirmationListViewModel : public TextListViewModel
    {
    public:
        ReplacementConfirmationListViewModel() :
            TextListViewModel( "available_replacements",
                               SDUGUITypes::MenuBackground::Blue,
                               QString( "Confirm Replacement" ) )
        {
        }
    };
}
