/// The ViewModel for the Node Faults Screen
///

#pragma once

#include "TextListViewModel.h"

namespace AVX3
{
    class NodeFaultsViewModel : public TextListViewModel
    {
    public:
        NodeFaultsViewModel() :
            TextListViewModel( "node_faults",
                               SDUGUITypes::MenuBackground::Red,
                               QString( "Node Faults" ) )
        {}

    };
}
