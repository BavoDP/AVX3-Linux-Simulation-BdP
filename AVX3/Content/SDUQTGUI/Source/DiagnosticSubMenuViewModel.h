/// The ViewModel for the Diagnostic Sub Menu Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class DiagnosticSubMenuViewModel : public TextListViewModel
    {
    public:
        DiagnosticSubMenuViewModel() :
            TextListViewModel( "diagnostic_submenu",
                               SDUGUITypes::MenuBackground::DarkPurpleBlue,
                               QString( "" ) )
        {
        }
    };

}
