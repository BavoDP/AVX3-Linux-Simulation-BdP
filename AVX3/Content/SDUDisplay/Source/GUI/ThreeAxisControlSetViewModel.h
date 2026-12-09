/// Class that models three axis control (yaw, surge and sway) state (input/demand/feedback/output) for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HJTypes/Types.h"

// Defines

// Types

namespace AVX3 {

class ThreeAxisControlSetViewModel : public ViewModel
{
public:
    /// Construct a ThreeAixsControlSet ViewModel with a given name
    ///
    ThreeAxisControlSetViewModel( const char* name );

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the state of the yaw attribute
    ///
    bool SetYaw(HamJet::Types::HJTypes::SignalBipolar value);

    /// Set the state of the surge attribute
    ///
    bool SetSurge(HamJet::Types::HJTypes::SignalBipolar value);

    /// Set the state of the sway attribute
    ///
    bool SetSway(HamJet::Types::HJTypes::SignalBipolar value);

protected:
    // The attribute of this ViewModel
    GUIAttribute<int8_t> _yaw;
    GUIAttribute<int8_t> _surge;
    GUIAttribute<int8_t> _sway;

    static const int8_t _YawError = INT8_MAX;
    static const int8_t _SurgeError = INT8_MAX;
    static const int8_t _SwayError = INT8_MAX;
};
}
