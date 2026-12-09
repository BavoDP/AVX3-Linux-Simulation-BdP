/// Class that models the View of a Jet Setup
///

// Includes
#include "JetSetupViewModel.h"
#include "JetSetupController.h"

#include "HJDataUtilities/Convert.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;
using namespace HamJet::Data::Utilities::Convert;

JetSetupViewModel::JetSetupViewModel() :
    _state( "jet_setup", "state", static_cast< uint32_t >( JetSetupController::JetSetupStageState::EnteringSetup ) ),
    _positionFeedback0("jet_setup", "position_0", 0.0  ),
    _positionFeedback1( "jet_setup", "position_1", 0.0 ),
    _midPointText( "jet_setup", "mid_point", "" ),
    _result( "jet_setup", "result", static_cast< uint32_t >( HamJet::Types::AVX3Types::JetSetupResult::Measuring ) )
{}

void JetSetupViewModel::Refresh()
{
    _positionFeedback0.SetValue( JetSetupController::PositionFeedback0() );
    _positionFeedback1.SetValue( JetSetupController::PositionFeedback1() );

    // Detect state change.
    if ( (uint32_t) JetSetupController::State() != _state.Value() )
    {
        _state.SetValue( (uint32_t)JetSetupController::State() );
    }

    // Detect result change.
    if ( ( uint32_t )JetSetupController::Result() != _result.Value() )
    {
        _result.SetValue( ( uint32_t )JetSetupController::Result() );
    }

    _state.NotifyChanged();
    _positionFeedback0.NotifyChanged();
    _positionFeedback1.NotifyChanged();
    _midPointText.NotifyChanged();
    _result.NotifyChanged();
}

bool JetSetupViewModel::SetMidPointText( const char* value )
{
    return _midPointText.SetValue( value );
}
