/// The ViewModel for the Adjustment List Screen
///
/// @file AdjustmentListViewModel.h
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class AdjustmentListViewModel : public TextListViewModel
    {
    public:
        AdjustmentListViewModel() :
            TextListViewModel( "adjustments",
                               SDUGUITypes::MenuBackground::DarkBlue,
                               QString( "" ) )
        {
        }
    };

}
