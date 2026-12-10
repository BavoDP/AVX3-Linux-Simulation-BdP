/// Class that models the Wifi indicator in the GUI
///
/// @file   WifiIndicatorViewModel.h
/// @date   13/09/16
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

class WifiIndicatorViewModel : public ViewModel
{
public:
    /// Construct a WifiIndicatorViewModel
    ///
    WifiIndicatorViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// The possible states of the Enabled attribute
    enum class EnabledState : uint32_t
    {
        DisabledGlobally = 0,
        EnabledHere = 1,
        EnabledElsewhere = 2,
    };

    /// Set the state of the Wifi Enabled attribute
    ///
    bool SetEnabled( EnabledState value );

    /// Set the state of the ESSID attribute
    /// Note this will copy the value string into a local buffer
    /// up to MaximumESSIDLength
    ///
    bool SetESSID( const char* value );

    /// Set the state of the Passkey attribute
    /// Note this will copy the value string into a local buffer
    /// up to MaximumPasskeyLength
    ///
    bool SetPasskey( const char* value );

    /// The maximum lengths of the char* attributes (including terminating '\0')
    static const uint32_t MaximumESSIDLength = 22;
    static const uint32_t MaximumPasskeyLength = 22;

private:
    char _essidBuffer[MaximumESSIDLength];
    char _passkeyBuffer[MaximumPasskeyLength];

    const char* _pName = "wifi";

    // The attributes of this ViewModel
    // Note that to have attributes with enum values, uint32_t is used,
    // but the interface is specified as the enum. This allows the GUIAttribute
    // template class to automatically put them in messages
    GUIAttribute<uint32_t> _enable;
    GUIAttribute<const char*> _essid;
    GUIAttribute<const char*> _passkey;

};
}
