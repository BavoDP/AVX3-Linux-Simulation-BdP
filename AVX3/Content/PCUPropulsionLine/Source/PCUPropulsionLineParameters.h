/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"

#include "PropulsionControlParameters.h"

// Defines

// Types
namespace AVX3
{
    class PCUPropulsionLineParameters
    {
    public:
        static void Init();

        /// Override Interface Configuration
        static bool OverrideInterfaceIsFitted();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

    };
}
