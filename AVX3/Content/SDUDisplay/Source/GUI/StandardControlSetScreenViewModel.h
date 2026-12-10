/// Class that models the standard control set screen layout on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3
{
class StandardControlSetScreenViewModel : public ViewModel
{
public:
    StandardControlSetScreenViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

private:
    // The attributes of this ViewModel

    // PENDING - This could be made into a "global" GUI setting managed by
    // a new MainAreManager view model - this would remove the need for this
    // view model.
    GUIAttribute<uint8_t> _swapReverseThrottle;
};
}
