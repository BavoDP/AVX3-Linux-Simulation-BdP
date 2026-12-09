/// Class that models the View of a Jet Setup Summary
///

// Includes
#include "JetSetupSummaryViewModel.h"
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
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities::Convert;

JetSetupSummaryViewModel::JetSetupSummaryViewModel() :
    CollectionViewModel( "jet_setup_sum" ),
    _steeringHigh0( "jet_setup_sum", "s_high_0", NAN ),
    _steeringMid0( "jet_setup_sum", "s_mid_0", NAN ),
    _steeringLow0( "jet_setup_sum", "s_low_0", NAN ),
    _steeringHigh1( "jet_setup_sum", "s_high_1", NAN ),
    _steeringMid1( "jet_setup_sum", "s_mid_1", NAN ),
    _steeringLow1( "jet_setup_sum", "s_low_1", NAN ),
    _steeringIPlus( "jet_setup_sum", "s_plus", NAN ),
    _steeringIMinus( "jet_setup_sum", "s_minus", NAN ),
    _reverseHigh0( "jet_setup_sum", "r_high_0", NAN ),
    _reverseMid0( "jet_setup_sum", "r_mid_0", NAN ),
    _reverseLow0( "jet_setup_sum", "r_low_0", NAN ),
    _reverseHigh1( "jet_setup_sum", "r_high_1", NAN ),
    _reverseMid1( "jet_setup_sum", "r_mid_1", NAN ),
    _reverseLow1( "jet_setup_sum", "r_low_1", NAN ),
    _reverseIPlus( "jet_setup_sum", "r_plus", NAN ),
    _reverseIMinus( "jet_setup_sum", "r_minus", NAN )
{}

void JetSetupSummaryViewModel::Refresh()
{
    CollectionViewModel::Refresh();

    JetAxis axis = JetAxis::Steering;
    {
        // Steering Positions 0
        JetSetupController::PositionMeasurement node0SteeringPosition = JetSetupController::Node0Position( axis );
        _steeringHigh0.SetValue( node0SteeringPosition.High );
        _steeringMid0.SetValue( node0SteeringPosition.Mid );
        _steeringLow0.SetValue( node0SteeringPosition.Low );
    }

    {
        // Steering Positions 1
        JetSetupController::PositionMeasurement node1SteeringPosition = JetSetupController::Node1Position( axis );
        _steeringHigh1.SetValue( node1SteeringPosition.High );
        _steeringMid1.SetValue( node1SteeringPosition.Mid );
        _steeringLow1.SetValue( node1SteeringPosition.Low );
    }

    {
        // Steering IDeandbands
        JetSetupController::DeadbandMeasurement node0SteeringDeadband = JetSetupController::Node0Deadband( axis );
        _steeringIPlus.SetValue( node0SteeringDeadband.Plus );
        _steeringIMinus.SetValue( node0SteeringDeadband.Minus );
    }

    axis = JetAxis::Reverse;
    {
        // Reverse Positions 0
        JetSetupController::PositionMeasurement node0ReversePosition = JetSetupController::Node0Position( axis );
        _reverseHigh0.SetValue( node0ReversePosition.High );
        _reverseMid0.SetValue( node0ReversePosition.Mid );
        _reverseLow0.SetValue( node0ReversePosition.Low );
    }

    {
        // Reverse Positions 1
        JetSetupController::PositionMeasurement node1ReversePosition = JetSetupController::Node1Position( axis );
        _reverseHigh1.SetValue( node1ReversePosition.High );
        _reverseMid1.SetValue( node1ReversePosition.Mid );
        _reverseLow1.SetValue( node1ReversePosition.Low );
    }

    {
        // Reverse IDeandbands
        JetSetupController::DeadbandMeasurement node0ReverseDeadband = JetSetupController::Node0Deadband( axis );
        _reverseIPlus.SetValue( node0ReverseDeadband.Plus );
        _reverseIMinus.SetValue( node0ReverseDeadband.Minus );
    }

    _steeringHigh0.NotifyChanged();
    _steeringMid0.NotifyChanged();
    _steeringLow0.NotifyChanged();

    _steeringHigh1.NotifyChanged();
    _steeringMid1.NotifyChanged();
    _steeringLow1.NotifyChanged();

    _steeringIPlus.NotifyChanged();
    _steeringIMinus.NotifyChanged();

    _reverseHigh0.NotifyChanged();
    _reverseMid0.NotifyChanged();
    _reverseLow0.NotifyChanged();

    _reverseHigh1.NotifyChanged();
    _reverseMid1.NotifyChanged();
    _reverseLow1.NotifyChanged();

    _reverseIPlus.NotifyChanged();
    _reverseIMinus.NotifyChanged();
}
