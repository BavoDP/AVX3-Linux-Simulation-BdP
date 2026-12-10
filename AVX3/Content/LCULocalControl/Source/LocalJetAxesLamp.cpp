/// Manages the Jet Axes Indicators corresponding to the state of the Steering Axis
/// and Reverse Axis of the Jet for the LCU.
///
/// Indicators include:
///    Jet Steering Trackbar
///    Jet Reverse Trackbar
///    Trackbar center indicator
///

// Includes
#include "LocalJetAxesLamp.h"

#include "OperatingConditionManager.h"
#include "Context.h"
#include "Utilities.h"
#include "HJTypes/Utilities.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes::Utilities;


// Class Implementation

void LocalJetAxesLamp::HandleIndicationFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    // Only update if Operational and message came from our P-line.
    // Don't worry about any change detection - the checks for that will take about as long as an update anyway...
    // NOTE that as with ALL 'Source Updated' Triggers - this is only pulled if the Latched Source has been Updated or Expired
    if ( OperatingConditionManager::IsOperational() &&
         ( Context::PropulsionLineLocation() == propulsionLine.BoundLocation() ) )
    {
        auto steeringPulse = propulsionLine.IndicationOpenLoopSteeringFeedback().Value( IncDec::Invalid );
        auto reversePulse = propulsionLine.IndicationOpenLoopReverseFeedback().Value( IncDec::Invalid );
        auto steeringFeedback = Utilities::MapToFourSectionTrackbarAxisFeedback( propulsionLine.IndicationSteeringFeedback().Value( PercentageBipolarShortish::Error ) );
        TrackbarAxisFeedback reverseFeedback;
        if ( IsBoostRole( Context::JetRole() ) )
        {
            // Boost Jet? Switch to 'Derived' Feedback...
            reverseFeedback = Utilities::MapToThreeSectionTrackbarAxisFeedback( propulsionLine.BoostJetDerivedReverseFeedback() );
        }
        else
        {
            reverseFeedback = Utilities::MapToThreeSectionTrackbarAxisFeedback( propulsionLine.IndicationReverseFeedback().Value( PercentageBipolarShortish::Error ) );
        }
        // Update indication values
        UpdateIndication( steeringFeedback, steeringPulse, reverseFeedback, reversePulse );
    }
}

void LocalJetAxesLamp::Tick()
{
    if ( !IsLocallyControlled() && !OperatingConditionManager::IsOperational() )
    {
        JetAxesLamp::SetIndicatorsOff();
    }
    // Tick the base class
    JetAxesLamp::Tick();
}
