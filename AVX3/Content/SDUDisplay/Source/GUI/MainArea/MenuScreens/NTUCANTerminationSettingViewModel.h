/// Class that models the Wifi Enable dropdown attribute in the GUI
///

#pragma once

// Includes
#include "DropdownViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class NTUCANTerminationSettingViewModel : public DropdownViewModel
{
public:
    enum class NTUCANTerminationState
    {
        Off = 0,
        On = 1,
    };
    /// Construct a NTUCANTerminationEnableViewModel
    ///
    NTUCANTerminationSettingViewModel() :
        DropdownViewModel( "ntu_can_termination_setting", 2, true )
    {}

    /// Get the state of the NTUCANTerminationEnableViewModel's Selected attribute
    ///
    NTUCANTerminationState Selection() { return DropdownViewModel::Selection<NTUCANTerminationState>(); }

    /// Set the state of the NTUCANTerminationEnableViewModel's Selected attribute
    ///
    bool SetSelection( NTUCANTerminationState value ) { return DropdownViewModel::SetSelection<NTUCANTerminationState>( value ); }

};
}
