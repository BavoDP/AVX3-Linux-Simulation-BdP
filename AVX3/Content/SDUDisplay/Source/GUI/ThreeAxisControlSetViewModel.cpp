/// Class that models three axis control (yaw, surge and sway) state (input/demand/feedback/output) for display on the GUI
///
/// @file   ThreeAxisControlSetViewModel.cpp
/// @date   05/02/18
///

// Includes
#include "ThreeAxisControlSetViewModel.h"
#include "Utilities.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using HamJet::Types::IsInRange;

ThreeAxisControlSetViewModel::ThreeAxisControlSetViewModel( const char* name ) :
_yaw( name, "yaw", _YawError),
_surge( name, "surge", _SurgeError),
_sway( name, "sway", _SwayError )
{
    _DEBUG_ASSERT_( name != nullptr );
}

void ThreeAxisControlSetViewModel::Refresh()
{
    _yaw.NotifyChanged();
    _surge.NotifyChanged();
    _sway.NotifyChanged();
}

bool ThreeAxisControlSetViewModel::SetYaw( HamJet::Types::HJTypes::SignalBipolar value )
{
    return _yaw.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool ThreeAxisControlSetViewModel::SetSurge(HamJet::Types::HJTypes::SignalBipolar value)
{
    return _surge.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool ThreeAxisControlSetViewModel::SetSway(HamJet::Types::HJTypes::SignalBipolar value)
{
    return _sway.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}
