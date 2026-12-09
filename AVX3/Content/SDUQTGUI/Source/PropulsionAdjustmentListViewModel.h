/// The ViewModel for the Propulsion Adjustment List Screen
///
/// @file PropulsionAdjustmentListViewModel.h
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class PropulsionAdjustmentListViewModel : public TextListViewModel
    {
    public:
        PropulsionAdjustmentListViewModel() :
            TextListViewModel( "propulsion_adjustments",
                               SDUGUITypes::MenuBackground::HJBlue,
                               QString( "" ) )
        {
        }
    };

}
