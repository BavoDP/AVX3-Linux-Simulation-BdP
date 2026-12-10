/// The ViewModel for the Jet Setup Procedure List Screen

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class JetSetupProcedureListViewModel : public TextListViewModel
    {
    public:
        JetSetupProcedureListViewModel() :
            TextListViewModel( "jetsetup_procedure",
                               SDUGUITypes::MenuBackground::HJBlue,
                               QString( "" ) )
        {
        }
    };

}
