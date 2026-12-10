/// Class that models the status of Advanced Controls for display on the GUI
///
/// @file   AdvancedControlsStatusViewModel.cpp
/// @date   26/04/17
///

// Includes
#include "AdvancedControlsStatusViewModel.h"
#include "Utilities.h"

using namespace AVX3;
using namespace HamJet::Types;
using HamJet::Types::IsValid;

// Defines & Macros

// Types

/// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
/// PENDING: Duplicate of SDUQTGUI/Types.h
enum class GPSState : int32_t
{
    NoFix = 0,
    OKFix = 1,
    GoodFix = 2,
    NotRelevant = 3,
    Count
};

/// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
enum class ControlModeAndAction : int32_t
{
    ThrustManoeuvring,
    ThrustHold,
    Velocity,
    VelocityHold,
    StationKeepingHold,
    StationKeepingManoeuvring,
    VirtualAnchorHold,
    VirtualAnchorManoeuvring,
    AdvancedControlExternalManoeuvring,
    AdvancedControlExternalHold,
    ThrustExternalManoeuvring,
    ThrustExternalHold,
    HeadingAndVelocityManoeuvring,
    // This is a Zero / Null Thrust "Limbo" State
    HeadingAndVelocityHold,
    Count
};

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

AdvancedControlsStatusViewModel::AdvancedControlsStatusViewModel( const char* pname ) :
    _gpsState( pname, "gpsState", static_cast<int32_t>( GPSState::NotRelevant ) ),
    _controlModeAndAction( pname, "mode", static_cast<int32_t>( ControlModeAndAction::ThrustManoeuvring ) ),
    _gain( pname, "gain", _GainError )
{}

void AdvancedControlsStatusViewModel::Refresh()
{
    _gpsState.NotifyChanged();
    _controlModeAndAction.NotifyChanged();
    _gain.NotifyChanged();
}

bool AdvancedControlsStatusViewModel::SetGPSState( HamJet::Types::HJTypes::PositionFixStatus status )
{
    GPSState state = GPSState::NoFix;
    switch ( status )
    {
    case HJTypes::PositionFixStatus::Unknown:
    case HJTypes::PositionFixStatus::Error:
    case HJTypes::PositionFixStatus::NoFix:
    case HJTypes::PositionFixStatus::Fix2D:
    case HJTypes::PositionFixStatus::Fix2DDifferential:
        state = GPSState::NoFix;
        break;
    case HJTypes::PositionFixStatus::Fix3D:
        state = GPSState::OKFix;
        break;
    case HJTypes::PositionFixStatus::Fix3DDifferential:
        state = GPSState::GoodFix;
        break;
    case HJTypes::PositionFixStatus::NotFitted:
    default:
        state = GPSState::NotRelevant;
        break;
    }

    return _gpsState.SetValue( static_cast<int32_t>( state ) );
}

bool AdvancedControlsStatusViewModel::SetControlModeAndAction( HamJet::Types::HJTypes::ControlMode mode,
                                                               HamJet::Types::HJTypes::ControlAction action )
{
    switch ( mode )
    {
    case HJTypes::ControlMode::Thrust:
        switch ( action )
        {
        case HJTypes::ControlAction::Manoeuvring:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::ThrustManoeuvring ) );
        case HJTypes::ControlAction::Holding:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::ThrustHold ) );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    case HJTypes::ControlMode::ThreeAxisExternal:
        switch ( action )
        {
        case HamJet::Types::HJTypes::ControlAction::Manoeuvring:
            return _controlModeAndAction.SetValue( static_cast< int32_t >( ControlModeAndAction::ThrustExternalManoeuvring ) );
        case HamJet::Types::HJTypes::ControlAction::Holding:
            return _controlModeAndAction.SetValue( static_cast< int32_t >( ControlModeAndAction::ThrustExternalHold ) );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    case HJTypes::ControlMode::Velocity:
        switch ( action )
        {
        case HJTypes::ControlAction::Manoeuvring:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::Velocity ) );
        case HJTypes::ControlAction::Holding:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::VelocityHold ) );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    case HJTypes::ControlMode::VirtualAnchor:
        switch ( action )
        {
        case HJTypes::ControlAction::Manoeuvring:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::VirtualAnchorManoeuvring ) );
        case HJTypes::ControlAction::Holding:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::VirtualAnchorHold ) );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    case HJTypes::ControlMode::StationKeeping:
        switch ( action )
        {
        case HJTypes::ControlAction::Manoeuvring:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::StationKeepingManoeuvring ) );
        case HJTypes::ControlAction::Holding:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::StationKeepingHold ) );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    case HJTypes::ControlMode::StabilisedHelm:
        // TODO: Temp use station keeping here
        switch ( action )
        {
        case HJTypes::ControlAction::Manoeuvring:
        case HJTypes::ControlAction::Transiting:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::StationKeepingManoeuvring ) );
        case HJTypes::ControlAction::Holding:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::StationKeepingHold ) );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    case HJTypes::ControlMode::AdvancedControlExternal:
        switch ( action )
        {
        case HJTypes::ControlAction::Manoeuvring:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::AdvancedControlExternalManoeuvring ) );
        case HJTypes::ControlAction::Holding:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::AdvancedControlExternalHold ) );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    case HJTypes::ControlMode::HeadingAndVelocity:
    case HJTypes::ControlMode::HeadingAndSurgeThrust:
    case HJTypes::ControlMode::YawThrustAndVelocity:
        switch ( action )
        {
        case HJTypes::ControlAction::Manoeuvring:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::HeadingAndVelocityManoeuvring ) );
        case HJTypes::ControlAction::Holding:
            return _controlModeAndAction.SetValue( static_cast<int32_t>( ControlModeAndAction::HeadingAndVelocityHold ) );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    default:
        _DEBUG_ASSERT_( false );
        return false;
    }
}

bool AdvancedControlsStatusViewModel::SetGain( HamJet::Types::HJTypes::PercentageShort gain )
{
    return _gain.SetValue( Utilities::ConvertToPercentageInteger( gain ) );
}
