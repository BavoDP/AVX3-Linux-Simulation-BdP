/// Class that models steering, dual reverse and dual throttle state (input/demand/feedback/output) for display on the GUI
///

// Includes
#include "StandardControlSetViewModel.h"
#include "Utilities.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

using namespace HamJet::Data::Utilities;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using HamJet::Types::IsInRange;

StandardControlSetViewModel::StandardControlSetViewModel( const char* name ) :
_steering( name, "steering", _SteeringError ),
_reverse0( name, "reverse_0", _ReverseError ),
_reverse1( name, "reverse_1", _ReverseError ),
_throttle0( name, "throttle_0", _ThrottleError ),
_throttle1( name, "throttle_1", _ThrottleError ),
_leverType( name, "leverType", static_cast<uint8_t>( LeverType::Unknown ) ),
_mixedLeverOrientation( name, "mixedLeverOrientation", static_cast<uint8_t>( MixedLeverOrientation::Unknown ) ),
_combined0( name, "combined_0", _CombinedError ),
_combined1( name, "combined_1", _CombinedError )
{
    _DEBUG_ASSERT_( name != nullptr );
}

void StandardControlSetViewModel::Refresh()
{
    _steering.NotifyChanged();
    _reverse0.NotifyChanged();
    _reverse1.NotifyChanged();
    _throttle0.NotifyChanged();
    _throttle1.NotifyChanged();
    _leverType.NotifyChanged();
    _mixedLeverOrientation.NotifyChanged();
    _combined0.NotifyChanged();
    _combined1.NotifyChanged();
}

bool StandardControlSetViewModel::SetSteering( HamJet::Types::HJTypes::SignalBipolar value )
{
    return _steering.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardControlSetViewModel::SetReverse0( HamJet::Types::HJTypes::SignalBipolar value )
{
    return _reverse0.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardControlSetViewModel::SetReverse1( HamJet::Types::HJTypes::SignalBipolar value )
{
    return _reverse1.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardControlSetViewModel::SetThrottle0( HamJet::Types::HJTypes::Signal value )
{
    return _throttle0.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardControlSetViewModel::SetThrottle1( HamJet::Types::HJTypes::Signal value )
{
    return _throttle1.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardControlSetViewModel::SetLeverType( LeverType value )
{
    return _leverType.SetValue( static_cast<uint8_t>( value ) );
}

bool StandardControlSetViewModel::SetMixedLeverOrientation( MixedLeverOrientation value )
{
    return _mixedLeverOrientation.SetValue( static_cast<uint8_t>( value ) );
}

bool StandardControlSetViewModel::SetCombined0( HamJet::Types::HJTypes::SignalBipolar value )
{
    return _combined0.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardControlSetViewModel::SetCombined1( HamJet::Types::HJTypes::SignalBipolar value )
{
    return _combined1.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}
