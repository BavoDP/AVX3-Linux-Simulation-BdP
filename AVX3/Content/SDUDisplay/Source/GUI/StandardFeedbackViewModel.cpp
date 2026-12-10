/// Class that models steering, dual reverse and dual throttle state (input/demand/feedback/output) for display on the GUI
///

// Includes
#include "StandardFeedbackViewModel.h"
#include "SDUDisplayParameters.h"
#include "Utilities.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using HamJet::Types::IsInRange;

StandardFeedbackViewModel::StandardFeedbackViewModel() :
    _reverseLeft( _pName, "reverse_L", _ReverseError ),
    _reverseLeftInner( _pName, "reverse_LI", _ReverseError ),
    _reverseCentre( _pName, "reverse_C", _ReverseError ),
    _reverseRightInner( _pName, "reverse_RI", _ReverseError ),
    _reverseRight( _pName, "reverse_R", _ReverseError ),
    _throttleLeft( _pName, "throttle_L", _ThrottleError ),
    _throttleLeftInner( _pName, "throttle_LI", _ThrottleError ),
    _throttleCentre( _pName, "throttle_C", _ThrottleError ),
    _throttleRightInner( _pName, "throttle_RI", _ThrottleError ),
    _throttleRight( _pName, "throttle_R", _ThrottleError ),
    _fifiActivatedLeft( _pName, "fifi_L", false ),
    _fifiActivatedLeftInner( _pName, "fifi_LI", false ),
    _fifiActivatedCentre( _pName, "fifi_C", false ),
    _fifiActivatedRightInner( _pName, "fifi_RI", false ),
    _fifiActivatedRight( _pName, "fifi_R", false ),
    _electricThrottleContibutionLeft( _pName, "electric_throttle_contribution_L", _ThrottleError ),
    _electricThrottleContibutionRight( _pName, "electric_throttle_contribution_R", _ThrottleError ),
    _steering( _pName, "steering", _SteeringError ),
    _showLeft( _pName, "show_L", false ),
    _showRight( _pName, "show_R", false ),
    _showInners( _pName, "show_LIRI", false ),
    _showCentre( _pName, "show_C", false ),
    _highlightCentreReverse( _pName, "highlight_CR", false ),
    _swapReverseThrottleFeedback( _pName, "swapReverseThrottleFeedback", false )
{
}

void StandardFeedbackViewModel::Refresh()
{
    _reverseLeft.NotifyChanged();
    _reverseLeftInner.NotifyChanged();
    _reverseCentre.NotifyChanged();
    _reverseRightInner.NotifyChanged();
    _reverseRight.NotifyChanged();
    _throttleLeft.NotifyChanged();
    _throttleLeftInner.NotifyChanged();
    _throttleCentre.NotifyChanged();
    _throttleRightInner.NotifyChanged();
    _throttleRight.NotifyChanged();
    _fifiActivatedLeft.NotifyChanged();
    _fifiActivatedLeftInner.NotifyChanged();
    _fifiActivatedCentre.NotifyChanged();
    _fifiActivatedRightInner.NotifyChanged();
    _fifiActivatedRight.NotifyChanged();
    _electricThrottleContibutionLeft.NotifyChanged();
    _electricThrottleContibutionRight.NotifyChanged();
    _steering.NotifyChanged();
    _showLeft.NotifyChanged();
    _showRight.NotifyChanged();
    _showInners.NotifyChanged();
    _showCentre.NotifyChanged();
    _highlightCentreReverse.NotifyChanged();

    _swapReverseThrottleFeedback.SetValue( SDUDisplayParameters::ReverseAndThrottleAreSwapped() );
    _swapReverseThrottleFeedback.NotifyChanged();
}

bool StandardFeedbackViewModel::SetReverseLeft( PercentageBipolar value )
{
    return _reverseLeft.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetReverseLeftInner( PercentageBipolar value )
{
    return _reverseLeftInner.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetReverseCentre( PercentageBipolar value )
{
    return _reverseCentre.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetReverseRightInner( PercentageBipolar value )
{
    return _reverseRightInner.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetReverseRight( PercentageBipolar value )
{
    return _reverseRight.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetThrottleLeft( Signal value )
{
    return _throttleLeft.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetThrottleLeftInner( Signal value )
{
    return _throttleLeftInner.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetThrottleCentre( Signal value )
{
    return _throttleCentre.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetThrottleRightInner( Signal value )
{
    return _throttleRightInner.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetThrottleRight( Signal value )
{
    return _throttleRight.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetFiFiActivatedLeft( bool active )
{
    return _fifiActivatedLeft.SetValue( active );
}

bool StandardFeedbackViewModel::SetFiFiActivatedLeftInner( bool active )
{
    return _fifiActivatedLeftInner.SetValue( active );
}

bool StandardFeedbackViewModel::SetFiFiActivatedCentre( bool active )
{
    return _fifiActivatedCentre.SetValue( active );
}

bool StandardFeedbackViewModel::SetFiFiActivatedRightInner( bool active )
{
    return _fifiActivatedRightInner.SetValue( active );
}

bool StandardFeedbackViewModel::SetFiFiActivatedRight( bool active )
{
    return _fifiActivatedRight.SetValue( active );
}

bool StandardFeedbackViewModel::SetSteering( PercentageBipolar value )
{
    return _steering.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetElectricThrottleFeedbackContributionLeft( PercentageShort value )
{
    return _electricThrottleContibutionLeft.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetElectricThrottleFeedbackContributionRight( PercentageShort value )
{
    return _electricThrottleContibutionRight.SetValue( Utilities::ConvertToPercentageInteger( value ) );
}

bool StandardFeedbackViewModel::SetShowPortJet( bool show )
{
    return _showLeft.SetValue( show );
}

bool StandardFeedbackViewModel::SetShowStarboardJet( bool show )
{
    return _showRight.SetValue( show );
}

bool StandardFeedbackViewModel::SetShowInnerJets( bool show )
{
    return _showInners.SetValue( show );
}

bool StandardFeedbackViewModel::SetShowCentreJet( bool show )
{
    return _showCentre.SetValue( show );
}

bool StandardFeedbackViewModel::SetCentreJetReverseIsHighlighted( bool isHighlighted )
{
    return _highlightCentreReverse.SetValue( isHighlighted );
}
