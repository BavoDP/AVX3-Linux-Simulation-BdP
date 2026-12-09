/// Class that models the status of Set Point tracking for display on the GUI
///
/// @file   SetPointTrackingViewModel.h
/// @date   30/04/17
///

#pragma once

// Includes
#include "GUI/MainArea/HomeScreens/AdvancedControlsStatusViewModel.h"

// Defines

// Types

namespace AVX3
{
    // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
    // PENDING: Duplicated in SDUQTGUI Types.h
    enum class SetPointTrackingZoom : int32_t
    {
        Coarse = 0,
        Fine = 1,
        Count
    };

    class SetPointTrackingViewModel : public AdvancedControlsStatusViewModel
    {
    public:

        SetPointTrackingViewModel(const char* pname);

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the state of the Surge Error attribute
        ///
        bool SetSurgeError( HamJet::Types::HJTypes::DistanceLowBipolar distance );

        /// Set the state of the Sway Error attribute
        ///
        bool SetSwayError( HamJet::Types::HJTypes::DistanceLowBipolar distance );

        /// Set the state of the Yaw Error attribute
        ///
        bool SetYawError( HamJet::Types::HJTypes::AngleDegreesBipolarShortish angle );

        /// Set the state of the Zoom attribute
        ///
        bool SetZoom( SetPointTrackingZoom zoom );

    private:
        // The attributes of this ViewModel
        GUIAttribute<int32_t> _surgeError;
        GUIAttribute<int32_t> _swayError;
        GUIAttribute<int32_t> _yawError;
        GUIAttribute<int32_t> _zoom;

    };
}
