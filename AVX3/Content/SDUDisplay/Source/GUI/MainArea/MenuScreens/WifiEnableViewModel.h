/// Class that models the Wifi Enable dropdown attribute in the GUI
///
/// @file   WifiEnableViewModel.h
/// @date   29/09/16
///

#pragma once

// Includes
#include "DropdownViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class WifiEnableViewModel : public DropdownViewModel
{
public:
    enum class WifiEnableState
    {
        Disable = 0,
        Enable = 1,
    };
    /// Construct a WifiEnableViewModel
    ///
    WifiEnableViewModel() :
        DropdownViewModel( "wifi_enable", 2, true )
    {}

    /// Get the state of the WifiEnableViewModel's Selected attribute
    ///
    WifiEnableState Selection() { return DropdownViewModel::Selection<WifiEnableState>(); }

    /// Set the state of the WifiEnableViewModel's Selected attribute
    ///
    bool SetSelection( WifiEnableState value ) { return DropdownViewModel::SetSelection<WifiEnableState>( value ); }

};
}
