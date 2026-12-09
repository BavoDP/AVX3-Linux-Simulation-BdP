/// Class that models the vessel layout for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3
{
class VesselViewModel : public ViewModel
{
public:
    explicit VesselViewModel( const char* pname );

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

private:
    // The attributes of this ViewModel
    GUIAttribute<uint8_t> _invertVessel;
};
}
