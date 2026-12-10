/// Class that models the status of Virtual Anchor for display on the GUI
///

#pragma once

// Includes
#include "GUI/MainArea/HomeScreens/AdvancedControlsStatusViewModel.h"

// Defines

// Types

namespace AVX3
{
    class VirtualAnchorViewModel : public AdvancedControlsStatusViewModel
    {
    public:

        VirtualAnchorViewModel( const char* pname );

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the state of the Distance Error attribute
        ///
        bool SetDistanceError( HamJet::Types::HJTypes::DistanceLowBipolar surgeError, HamJet::Types::HJTypes::DistanceLowBipolar swayError );

        /// Set the state of the Yaw Delta attribute
        ///
        bool SetYawDelta( HamJet::Types::HJTypes::AngleDegreesBipolarShortish angle );

    private:
        // The attributes of this ViewModel
        GUIAttribute<int32_t> _distanceError;
        GUIAttribute<int32_t> _yawDelta;

    };
}
