/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "DataItem.h"
#include "GPIUCommon/GPIUCommonParameters.h"
#include "HJTypes/Types.h"

// Defines

// Types
namespace AVX3
{
    class PCXUInputOutputParameters
    {
    public:
        static void Init();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();
    };

}
// namespace AVX3
