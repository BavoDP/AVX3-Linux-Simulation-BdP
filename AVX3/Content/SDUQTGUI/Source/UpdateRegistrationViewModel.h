/// The ViewModel for the UpdateRegistration Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class UpdateRegistrationViewModel : public TextListViewModel
    {
    public:
        UpdateRegistrationViewModel() :
            TextListViewModel( "update_registration",
                               SDUGUITypes::MenuBackground::Blue,
                               QString( "Update Registration" ) )
        {
        }
    };
}
