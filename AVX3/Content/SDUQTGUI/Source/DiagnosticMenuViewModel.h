/// The ViewModel for the Diagnostic Menu Screen
///

#pragma once

#include "SubmenuViewModel.h"

namespace AVX3
{
    class DiagnosticMenuViewModel : public SubmenuViewModel
    {
    public:
        DiagnosticMenuViewModel() :
            SubmenuViewModel( "menu_diagnostic",
                              SDUGUITypes::MenuBackground::DarkPurpleBlue,
                              QString( "Information" ),
                              QUrl( "Info.svg" ),
                              false )
        {
            SetTextItem( 0, "Vessel Summary" );
            SetItemCount( 1 );
        }
    };

}
