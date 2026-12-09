/// Class that models the status of Advanced Controls for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

// Defines

// Types

namespace AVX3
{
    class AdvancedControlsStatusViewModel : public ViewModel
    {
    public:
        explicit AdvancedControlsStatusViewModel( const char* pname );

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the state of the GPS state attribute
        ///
        bool SetGPSState( HamJet::Types::HJTypes::PositionFixStatus status );

        /// Set the state of the Control Mode and Action attribute
        ///
        bool SetControlModeAndAction( HamJet::Types::HJTypes::ControlMode mode, HamJet::Types::HJTypes::ControlAction action );

        /// Set the state of the gain attribute
        ///
        bool SetGain( HamJet::Types::HJTypes::PercentageShort gain );

    protected:
        // Not used in this class but this prevents duplication in the SDUDisplay VirtualAnchorViewModel and StationKeepingViewModel
        // PENDING: Duplicated in SDUQTGUI VirtualAnchorViewModel and StationKeepingViewModel
        // Distances on the wire are expressed in mm, while the GUI will display m
        static constexpr int32_t _DistanceScale = 1000;
        // Angles on the wire are expressed in tenths of degrees, while the GUI will display degrees
        static constexpr int32_t _AngleScale = 10;

        // Send something just out of range of the type we're using as an invalid value
        // NOTE: The intention here is to make values guaranteed to be Out-Of-Range for the HamJet Type.
        // Adding `Scale` looks weird, but it guarantees that integer math won't put us directly on the Maximum when we divide by `Scale`.
        static constexpr int32_t _InvalidDistance = ( HamJet::Types::HJTypes::DistanceLowBipolar::Maximum + HamJet::Types::HJTypes::DistanceLowBipolar::Scale ) *
                                                        _DistanceScale / HamJet::Types::HJTypes::DistanceLowBipolar::Scale;
        static constexpr int32_t _InvalidAngle = ( HamJet::Types::HJTypes::AngleDegreesBipolarShortish::Maximum + HamJet::Types::HJTypes::AngleDegreesBipolarShortish::Scale ) *
                                                        _AngleScale / HamJet::Types::HJTypes::AngleDegreesBipolarShortish::Scale;
    private:
        // The attributes of this ViewModel
        GUIAttribute<int32_t> _gpsState;
        GUIAttribute<int32_t> _controlModeAndAction;
        GUIAttribute<uint8_t> _gain;

        static const uint8_t _GainError = UINT8_MAX;
    };
}
