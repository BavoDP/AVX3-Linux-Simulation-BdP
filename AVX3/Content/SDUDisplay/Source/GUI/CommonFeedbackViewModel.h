/// Class that models RPM feedback for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"


// Defines

// Types

namespace AVX3 {

class CommonFeedbackViewModel : public ViewModel
{
public:
    // Duplicated in SDUQTGUI/Types.h
   enum class HybridColourID : int32_t
    {
        Fault = 0,
        Green,
        Blue,
        Orange,
        DarkGreen,
        Brown,
        FlashingFault,
        FlashingGreen,
        FlashingBlue,
        FlashingOrange,
        FlashingDarkGreen,
        FlashingBrown,
        Count
    };

    //PENDING: Can display shaft speed RPM up to 4-jets.
    static constexpr uint32_t MaximumDisplayedShaftSpeedRPM = 4;

    /// Construct a Common Feedback ViewModel
    ///
    CommonFeedbackViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    bool SetShowRPM( bool value );
    bool SetPLineCount( uint8_t value );
    bool SetShowPowerMode( bool value );

    /// Set the value of RPM for the given Location
    ///
    bool SetRPM( HamJet::Types::HJTypes::RPMBipolar value, uint32_t index );

    /// Set the value of propulsion line power mode for the given location
    ///
    bool SetPlinePowerMode(HamJet::Types::AVX3Types::PropulsionLinePowerMode mode, uint32_t index);

    /// Set the value of the propulsion line power mode based on the power mode of its associated electrical system.
    /// This is used for Series Hybrid, where the P-Line mode is always electric, but the electrical system's power
    /// source is selectable.
    ///
    bool SetPlinePowerMode( HamJet::Types::AVX3Types::ElectricalSystemPowerMode powerMode, uint32_t index );

    /// Set the value of ZTES activation for the given Location
    ///
    bool SetZeroThrustElectricStopIsActive( bool value, uint32_t index );

    bool SetPowerLimitIsActive( bool value, uint32_t index );

protected:
    const char* _pName = "common";

    GUIAttribute<bool> _showRPM;
    GUIAttribute<bool> _showPowerMode;
    GUIAttribute<uint8_t> _pLineCount;
    GUIAttributeList<uint32_t, MaximumDisplayedShaftSpeedRPM> _pLinePowerMode;
    GUIAttributeList<int32_t, MaximumDisplayedShaftSpeedRPM> _shaftSpeedRPMs;
    GUIAttributeList<bool, MaximumDisplayedShaftSpeedRPM> _ztesIsActive;
    GUIAttributeList<bool, MaximumDisplayedShaftSpeedRPM> _powerLimitIsActive;
};
}
