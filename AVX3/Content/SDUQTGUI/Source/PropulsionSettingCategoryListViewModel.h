/// The ViewModel for the Propulsion Setting Category List Screen

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class PropulsionSettingCategoryListViewModel : public TextListViewModel
    {
    public:
        PropulsionSettingCategoryListViewModel() :
            TextListViewModel( "propulsion_setting_cat",
                               SDUGUITypes::MenuBackground::HJBlue,
                               QString( "" ))
        {
        }
    };
}
