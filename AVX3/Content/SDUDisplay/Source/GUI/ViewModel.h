/// Class that provides a ViewModel interface in the GUI.
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class ViewModel
{
public:
    /// Refresh all attributes in this ViewModel (send the current values to the GUI)
    ///
    virtual void Refresh() = 0;

};

}
