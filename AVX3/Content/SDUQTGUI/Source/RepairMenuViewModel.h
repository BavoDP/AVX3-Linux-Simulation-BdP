/// The ViewModel for the Registration Menu Screen
///
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class RepairMenuViewModel : public TextListViewModel
    {
    public:
        RepairMenuViewModel() :
            TextListViewModel( "repair_menu",
                               SDUGUITypes::MenuBackground::Blue,
                               QString( "System Repair" ) )
        {
            SetTextItem( 0, "Unit Replacement" );
            SetTextItem( 1, "Registration Status" );
            SetTextItem( 2, "System Recovery" );
            SetTextItem( 3, "Update Registration" );
            SetItemCount( 4 );
        }
    };
}
