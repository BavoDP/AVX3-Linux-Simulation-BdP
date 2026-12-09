/// Class that RPM feedback for display on the GUI
///

// Includes
#include "CommonFeedbackViewModel.h"
#include "SDUDisplayParameters.h"
#include "Utilities.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using HamJet::Types::IsInRange;
using HamJet::Types::AVX3Types::ElectricalSystemPowerMode;

CommonFeedbackViewModel::CommonFeedbackViewModel() :
    _showRPM( _pName, "show_RPM", false ),
    _showPowerMode( _pName, "show_PowerMode", false ),
    _pLineCount( _pName, "pLineCnt", UINT8_MAX ),
    _pLinePowerMode( _pName, "pLinePowerMode_", static_cast<uint32_t>( HybridColourID::Count ) ),
    _shaftSpeedRPMs( _pName, "rpm_", static_cast<uint32_t>( HamJet::Types::HJTypes::RPMBipolar::NotFitted ) ),
    _ztesIsActive( _pName, "ztes_", false ),
    _powerLimitIsActive( _pName, "powerLimit_", false )
{
}

void CommonFeedbackViewModel::Refresh()
{
    _showRPM.NotifyChanged();
    _showPowerMode.NotifyChanged();
    _pLineCount.NotifyChanged();
    _shaftSpeedRPMs.NotifyChanged();
    _pLinePowerMode.NotifyChanged();
    _ztesIsActive.NotifyChanged();
    _powerLimitIsActive.NotifyChanged();
}

bool CommonFeedbackViewModel::SetPLineCount( uint8_t value )
{
    // Return false when `value` exceeds the number of jets supported as there is not enough space to display the RPM values.
    if ( 0 < value && value <= MaximumDisplayedShaftSpeedRPM )
    {
        _pLineCount.SetValue( value );
        return true;
    }

    return false;
}

bool CommonFeedbackViewModel::SetShowRPM( bool value )
{
    return _showRPM.SetValue( value );
}

bool CommonFeedbackViewModel::SetShowPowerMode( bool value )
{
    return _showPowerMode.SetValue( value );
}

bool CommonFeedbackViewModel::SetRPM( HamJet::Types::HJTypes::RPMBipolar value, uint32_t index )
{
    if ( index < MaximumDisplayedShaftSpeedRPM )
    {
        return _shaftSpeedRPMs.SetValue( index, static_cast<uint32_t>( value ) );
    }
    else
    {
        return false;
    }
}

bool CommonFeedbackViewModel::SetPlinePowerMode( HamJet::Types::AVX3Types::PropulsionLinePowerMode mode, uint32_t index )
{
    const auto powerMode = []( HamJet::Types::AVX3Types::PropulsionLinePowerMode mode ) -> HybridColourID
    {
        switch ( mode )
        {
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::Diesel:
            return HybridColourID::Orange;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::EngagingDiesel:
            return HybridColourID::FlashingOrange;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::Electric:
            return HybridColourID::Green;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::EngagingElectric:
            return HybridColourID::FlashingGreen;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::Generation:
            return HybridColourID::Blue;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::EngagingGeneration:
            return HybridColourID::FlashingBlue;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::Boost:
            return HybridColourID::DarkGreen;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::EngagingBoost:
            return HybridColourID::FlashingDarkGreen;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::EngagingFailsafe:
            return HybridColourID::FlashingFault;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::Failsafe:
            return HybridColourID::Fault;
        case HamJet::Types::AVX3Types::PropulsionLinePowerMode::Invalid:
        default:
            return HybridColourID::Count;
        }
    }( mode );

    if ( index < MaximumDisplayedShaftSpeedRPM )
    {
        return _pLinePowerMode.SetValue( index, static_cast<uint32_t>( powerMode ) );
    }
    else
    {
        return false;
    }
}

bool CommonFeedbackViewModel::SetPlinePowerMode( ElectricalSystemPowerMode mode, uint32_t index )
{
    // PENDING: We're using the HybridColourID enum values to set the UI colour for the electrical system.
    // We should consider generalising the API into colours rather than modes.
    const auto powerMode = []( ElectricalSystemPowerMode powerMode ) -> HybridColourID
    {
        switch ( powerMode )
        {
        case ElectricalSystemPowerMode::Electric:
            return HybridColourID::Green;
        case ElectricalSystemPowerMode::EngagingElectric:
            return HybridColourID::FlashingGreen;
        case ElectricalSystemPowerMode::GensetNominal:
            return HybridColourID::DarkGreen;
        case ElectricalSystemPowerMode::EngagingGensetNominal:
            return HybridColourID::FlashingDarkGreen;
        case ElectricalSystemPowerMode::GensetMaximum:
            return HybridColourID::Brown;
        case ElectricalSystemPowerMode::EngagingGensetMaximum:
            return HybridColourID::FlashingBrown;
        case ElectricalSystemPowerMode::DieselElectric:
            return HybridColourID::Fault;
        case ElectricalSystemPowerMode::EngagingDieselElectric:
            return HybridColourID::FlashingFault;
        case ElectricalSystemPowerMode::Off:
        default:
            return HybridColourID::Count;
        }
    } ( mode );

    if ( index < MaximumDisplayedShaftSpeedRPM )
    {
        return _pLinePowerMode.SetValue( index, static_cast<uint32_t>( powerMode ) );
    }
    else
    {
        return false;
    }
}

bool CommonFeedbackViewModel::SetZeroThrustElectricStopIsActive( bool value, uint32_t index )
{
    if ( index < MaximumDisplayedShaftSpeedRPM )
    {
        return _ztesIsActive.SetValue( index, value );
    }
    else
    {
        return false;
    }
}

bool CommonFeedbackViewModel::SetPowerLimitIsActive( bool value, uint32_t index )
{
    if ( index < MaximumDisplayedShaftSpeedRPM )
    {
        return _powerLimitIsActive.SetValue( index, value );
    }
    else
    {
        return false;
    }
}