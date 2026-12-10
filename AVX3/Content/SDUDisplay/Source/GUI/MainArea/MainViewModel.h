/// Class that models the screen to show in the Main View of the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class MainViewModel : public ViewModel
{
public:
    /// Construct a MainViewModel
    ///
    MainViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    bool SetExternalProgrammingIsInProgress( uint32_t value );
    bool SetNightVisionModeIsEnabled( bool value );

private:
    const char* _pName = "main";

    // The attributes of this ViewModel
    // Note that to have attributes with enum values, uint32_t is used,
    // but the interface is specified as the enum. This allows the GUIAttribute
    // template class to automatically put them in messages
    GUIAttribute<uint32_t> _externalProgrammingIsInProgress;
    GUIAttribute<bool> _nightVisionModeIsEnabled;


};
}
