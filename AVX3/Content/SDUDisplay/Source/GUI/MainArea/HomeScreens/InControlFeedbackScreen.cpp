/// Static class to manage the InControl Feedback Screen in the MainScreen area
///

// Includes
#include "InControlFeedbackScreen.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJTypes/Utilities.h"
#include "GUI/PropulsionLineModel.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "DisplayModelManager.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Math/Average.h"
#include "HJDataUtilities/Convert.h"

#include "SDUDisplayParameters.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Data;

// Types

// External Functions & Data

// Global data

// Local data
StandardFeedbackViewModel InControlFeedbackScreen::_standardFeedbackViewModel;
VesselViewModel InControlFeedbackScreen::_vesselViewModel( "feedback" );

constexpr auto JetAxisZero = Zero<HJTypes::PercentageBipolar>;
constexpr auto JetAxisChangeThreshold = Convert::ConstantTo<HJTypes::PercentageBipolar>( 0.2 );
constexpr auto ThrottleZero = Zero<HJTypes::Signal>;
constexpr auto ThrottleChangeThreshold = Convert::ConstantTo<HJTypes::Signal>( 0.35 );
constexpr auto ThrottleContributionZero = Zero<HJTypes::PercentageShort>;
constexpr auto ThrottleContributionChangeThreshold = Convert::ConstantTo<HJTypes::PercentageShort>( 1 );

ChangeFilter<HJTypes::PercentageBipolar> InControlFeedbackScreen::_portReverse( JetAxisZero, JetAxisChangeThreshold );
ChangeFilter<HJTypes::PercentageBipolar> InControlFeedbackScreen::_portInnerReverse( JetAxisZero, JetAxisChangeThreshold );
ChangeFilter<HJTypes::PercentageBipolar> InControlFeedbackScreen::_centreReverse( JetAxisZero, JetAxisChangeThreshold );
ChangeFilter<HJTypes::PercentageBipolar> InControlFeedbackScreen::_stbdInnerReverse( JetAxisZero, JetAxisChangeThreshold );
ChangeFilter<HJTypes::PercentageBipolar> InControlFeedbackScreen::_stbdReverse( JetAxisZero, JetAxisChangeThreshold );
ChangeFilter<HJTypes::Signal> InControlFeedbackScreen::_portThrottle( ThrottleZero, ThrottleChangeThreshold );
ChangeFilter<HJTypes::Signal> InControlFeedbackScreen::_portInnerThrottle( ThrottleZero, ThrottleChangeThreshold );
ChangeFilter<HJTypes::Signal> InControlFeedbackScreen::_centreThrottle( ThrottleZero, ThrottleChangeThreshold );
ChangeFilter<HJTypes::Signal> InControlFeedbackScreen::_stbdInnerThrottle( ThrottleZero, ThrottleChangeThreshold );
ChangeFilter<HJTypes::Signal> InControlFeedbackScreen::_stbdThrottle( ThrottleZero, ThrottleChangeThreshold );
ChangeFilter<HJTypes::PercentageBipolar> InControlFeedbackScreen::_steering( JetAxisZero, JetAxisChangeThreshold );
ChangeFilter<HJTypes::PercentageShort> InControlFeedbackScreen::_portElectricThrottleContribution( ThrottleContributionZero, ThrottleContributionChangeThreshold );
ChangeFilter<HJTypes::PercentageShort> InControlFeedbackScreen::_stbdElectricThrottleContribution( ThrottleContributionZero, ThrottleContributionChangeThreshold );


// Constant data

// Local Functions

// Class Implementation
void InControlFeedbackScreen::Refresh()
{
    // Refresh all
    _standardFeedbackViewModel.Refresh();
    _vesselViewModel.Refresh();
}

void InControlFeedbackScreen::UpdateFeedback()
{
    // At most we will need to take the average of Outer, Inner and Centre for each side - EXCEPT FOR STEERING!!! THAT USES ALL OF THE JETS THAT HAVE STEERING!!!
    constexpr uint32_t MaximumPropulsionLinesPerSide = SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines / 2;
    using SteeringAverage =
        IntegerAverage<HJTypes::PercentageBipolar, HJTypes::PercentageBipolar::BaseT, SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
    using ReverseAverage =
        IntegerAverage<HJTypes::PercentageBipolar, HJTypes::PercentageBipolar::BaseT, MaximumPropulsionLinesPerSide>;
    using ThrottleAverage =
        IntegerAverage<HJTypes::Signal, HJTypes::Signal::BaseT, MaximumPropulsionLinesPerSide>;

    ReverseAverage portReverseAverage( HJTypes::PercentageBipolar::Error );
    ReverseAverage portInnerReverseAverage( HJTypes::PercentageBipolar::Error );
    HJTypes::PercentageBipolar centreReverse = HJTypes::PercentageBipolar::Error;
    ReverseAverage stbdInnerReverseAverage( HJTypes::PercentageBipolar::Error );
    ReverseAverage stbdReverseAverage( HJTypes::PercentageBipolar::Error );

    ThrottleAverage portThrottleAverage( HJTypes::Signal::Error );
    ThrottleAverage portInnerThrottleAverage( HJTypes::Signal::Error );
    HJTypes::Signal centreThrottle = HJTypes::Signal::Error;
    ThrottleAverage stbdInnerThrottleAverage( HJTypes::Signal::Error );
    ThrottleAverage stbdThrottleAverage( HJTypes::Signal::Error );

    bool portOuterFiFiActivated( false );
    bool portInnerFiFiActivated( false );
    bool centreFiFiActivated( false );
    bool stbdInnerFiFiActivated( false );
    bool stbdOuterFiFiActivated( false );

    SteeringAverage steeringAverage( HJTypes::PercentageBipolar::Error );
    HJTypes::PercentageShort portElectricThrottleContribution( HJTypes::PercentageShort::Error );
    HJTypes::PercentageShort stbdElectricThrottleContribution( HJTypes::PercentageShort::Error );

    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    bool showPortJet = false;
    bool showCentreJet = false;
    bool centreJetReverseIsHighlighted = false;
    bool showStarboardJet = false;
    bool showInnerJets = false;

    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        PropulsionLine& propulsionLine = iterator.Item();
        HJTypes::PropulsionLineLocation location = propulsionLine.BoundLocation();
        bool isBoostJet = HJTypes::Utilities::IsBoostRole( propulsionLine.Role() );
        bool jetIsInner = false;

        switch ( location )
        {
        case HJTypes::PropulsionLineLocation::CentrePort:
        case HJTypes::PropulsionLineLocation::PortInner:
            jetIsInner = true;

            // Show inner jets when any inner jets is Boost or has FFS fitted.
            // Outer jet can't be a boost jet.
            // PENDING: FiFi: 5 & 6 Jets Support
            showInnerJets = ( showInnerJets || ( isBoostJet || SDUDisplayParameters::FFSIsFittedToAnyPropulsionLine() ) );
            [[fallthrough]];
        case HJTypes::PropulsionLineLocation::PortOuter:

            showPortJet = true;

            // Add the actual Feedback values to the relevant Averages.
            // Only average the in-range feedbacks. These are defaulted to Error if no in-range values.
            // NOTE that this accesses *Control* Feedback - which is only available when in a non-Vectored Control Mode...
            if ( showInnerJets && jetIsInner )
            {
                // PENDING BstJ:(WLF:) NOTE that this means that for a Hex-Jet (6) with 4 inner Boost Jets, if one Boost is in N and
                // one in D the bar will show 50% Reverse - this needs Systems Engineer sign-off (when we actually do 5 & 6 Jet Support...)
                portInnerReverseAverage.Add( PropulsionLineModel::GetReverseFeedback( propulsionLine ), &IsInRange );
                portInnerThrottleAverage.Add( PropulsionLineModel::GetThrottleFeedback( propulsionLine ), &IsInRange );
            }
            else
            {
                portReverseAverage.Add( PropulsionLineModel::GetReverseFeedback( propulsionLine ), &IsInRange );
                portThrottleAverage.Add( PropulsionLineModel::GetThrottleFeedback( propulsionLine ), &IsInRange );
            }

            if ( jetIsInner )
            {
                // PENDING: FiFi: No Hex-Jet support for FiFi yet... but for completeness, if either FiFi is active,
                //          inner FiFi is active.
                portInnerFiFiActivated = ( portInnerFiFiActivated || PropulsionLineModel::FiFiIsActivated( propulsionLine ) );
            }
            else
            // Outer
            {
                // PENDING - IPA - Only support twin-jets for hybrid
                portElectricThrottleContribution = PropulsionLineModel::GetElectricThrottleContributionFeedback( propulsionLine, true );

                portOuterFiFiActivated = PropulsionLineModel::FiFiIsActivated( propulsionLine );
            }

            break;

        case HJTypes::PropulsionLineLocation::Centre:
            showCentreJet = true;
            // Boost Jets still display Reverse Feedback - they show 0% (Zero-Speed) when in Neutral and 100% (Full Ahead) when in Drive.
            // They just show it in a different colour...
            centreJetReverseIsHighlighted = isBoostJet;

            // Add the actual Feedback values:
            // NOTE that this accesses *Control* Feedback - which is only available when in a non-Vectored Control Mode...
            centreReverse = PropulsionLineModel::GetReverseFeedback( propulsionLine );
            centreThrottle = PropulsionLineModel::GetThrottleFeedback( propulsionLine );

            centreFiFiActivated = PropulsionLineModel::FiFiIsActivated( propulsionLine );

            break;

        case HJTypes::PropulsionLineLocation::CentreStarboard:
        case HJTypes::PropulsionLineLocation::StarboardInner:
            jetIsInner = true;

            // Show inner jets when any inner jets is Boost or has FFS fitted.
            // Outer jet can't be a boost jet.
            // PENDING: FiFi: 5 & 6 Jets Support
            showInnerJets = ( showInnerJets || ( isBoostJet || SDUDisplayParameters::FFSIsFittedToAnyPropulsionLine() ) );
            [[fallthrough]];
        case HJTypes::PropulsionLineLocation::StarboardOuter:
            showStarboardJet = true;

            // Add the actual Feedback values to the relevant Averages.
            // Only average the in-range feedbacks. These are defaulted to Error if no in-range values.
            // NOTE that this accesses *Control* Feedback - which is only available when in a non-Vectored Control Mode...
            if ( showInnerJets && jetIsInner )
            {
                // PENDING BstJ:(WLF:) NOTE that this means that for a Hex-Jet (6) with 4 inner Boost Jets, if one Boost is in N and
                // one in D the bar will show 50% Reverse - this needs Systems Engineer sign-off (when we actually do 5 & 6 Jet Support...)
                stbdInnerReverseAverage.Add( PropulsionLineModel::GetReverseFeedback( propulsionLine ), &IsInRange );
                stbdInnerThrottleAverage.Add( PropulsionLineModel::GetThrottleFeedback( propulsionLine ), &IsInRange );
            }
            else
            {
                stbdReverseAverage.Add( PropulsionLineModel::GetReverseFeedback( propulsionLine ), &IsInRange );
                stbdThrottleAverage.Add( PropulsionLineModel::GetThrottleFeedback( propulsionLine ), &IsInRange );
            }

            if( jetIsInner )
            {
                // PENDING: FiFi: No Hex-Jet support for FiFi yet... but for completeness, if either FiFi is activated,
                //          inner FiFi is activated.
                stbdInnerFiFiActivated = ( stbdInnerFiFiActivated || PropulsionLineModel::FiFiIsActivated( propulsionLine ) );
            }
            else
            // Outer
            {
                // PENDING - IPA - Only support twin-jets for hybrid
                stbdElectricThrottleContribution = PropulsionLineModel::GetElectricThrottleContributionFeedback( propulsionLine, true );

                stbdOuterFiFiActivated = PropulsionLineModel::FiFiIsActivated( propulsionLine );
            }

            break;

        case HJTypes::PropulsionLineLocation::Unknown:
        default:
            break;
        }

        // Add the actual Steering Feedback values to the relevant Averages.
        // Only average the in-range and relevant feedbacks. This is defaulted to Error if no in-range values.
        // NOTE that if the Feedback is 'Not Fitted', it will not be added to the Average ('Not Fitted' is Valid but out-of-range).
        // NOTE that this accesses *Control* Feedback - which is only available when in a non-Vectored Control Mode...
        if ( HJTypes::Utilities::RoleHasSteering( propulsionLine.Role() ) )
        {
            steeringAverage.Add( PropulsionLineModel::GetSteeringFeedback( propulsionLine ), &IsInRange );
        }
    }
    // Set the feedback states. Note that the ViewModel will handle the scaling to what the GUI expects.
    _standardFeedbackViewModel.SetShowCentreJet( showCentreJet );
    // PENDING BstJ:(WLF:) Resolve this when we actually do 5 & 6 Jet Support...
    // NOTE that at present we can only show the Centre OR the Inners - NOT BOTH!
    _standardFeedbackViewModel.SetShowInnerJets( !showCentreJet && showInnerJets );
    _standardFeedbackViewModel.SetCentreJetReverseIsHighlighted( centreJetReverseIsHighlighted );
    _standardFeedbackViewModel.SetShowPortJet( showPortJet );
    _standardFeedbackViewModel.SetShowStarboardJet( showStarboardJet );

    // Update the feedbacks
    _portReverse.Update( portReverseAverage.Value() );
    _portInnerReverse.Update( portInnerReverseAverage.Value() );
    _centreReverse.Update( centreReverse );
    _stbdInnerReverse.Update( stbdInnerReverseAverage.Value() );
    _stbdReverse.Update( stbdReverseAverage.Value() );
    _portThrottle.Update( portThrottleAverage.Value() );
    _portInnerThrottle.Update( portInnerThrottleAverage.Value() );
    _centreThrottle.Update( centreThrottle );
    _stbdInnerThrottle.Update( stbdInnerThrottleAverage.Value() );
    _stbdThrottle.Update( stbdThrottleAverage.Value() );
    _steering.Update( steeringAverage.Value() );
    _portElectricThrottleContribution.Update( portElectricThrottleContribution );
    _stbdElectricThrottleContribution.Update( stbdElectricThrottleContribution );
    // No ChangeFilter for RPM, as the resolution of RPMBipolar is 1 anyway

    if ( SDUDisplayParameters::ReverseIsInverted() )
    {
        _portReverse = Utilities::AdditiveInverse<HJTypes::PercentageBipolar>( _portReverse );
        _centreReverse = Utilities::AdditiveInverse<HJTypes::PercentageBipolar>( _centreReverse );
        _stbdReverse = Utilities::AdditiveInverse<HJTypes::PercentageBipolar>( _stbdReverse );
    }

    _standardFeedbackViewModel.SetSteering( _steering );

    _standardFeedbackViewModel.SetReverseCentre( _centreReverse );
    _standardFeedbackViewModel.SetThrottleCentre( _centreThrottle );

    _standardFeedbackViewModel.SetFiFiActivatedCentre( centreFiFiActivated );

    if ( !SDUDisplayParameters::VesselDisplayOrientationIsInverted() )
    {
        _standardFeedbackViewModel.SetReverseLeft( _portReverse );
        _standardFeedbackViewModel.SetReverseLeftInner( _portInnerReverse );
        _standardFeedbackViewModel.SetReverseRightInner( _stbdInnerReverse );
        _standardFeedbackViewModel.SetReverseRight( _stbdReverse );

        _standardFeedbackViewModel.SetThrottleLeft( _portThrottle );
        _standardFeedbackViewModel.SetThrottleLeftInner( _portInnerThrottle );
        _standardFeedbackViewModel.SetThrottleRightInner( _stbdInnerThrottle );
        _standardFeedbackViewModel.SetThrottleRight( _stbdThrottle );

        _standardFeedbackViewModel.SetFiFiActivatedLeft( portOuterFiFiActivated );
        _standardFeedbackViewModel.SetFiFiActivatedLeftInner( portInnerFiFiActivated );
        _standardFeedbackViewModel.SetFiFiActivatedRightInner( stbdInnerFiFiActivated );
        _standardFeedbackViewModel.SetFiFiActivatedRight( stbdOuterFiFiActivated );

        _standardFeedbackViewModel.SetElectricThrottleFeedbackContributionLeft( _portElectricThrottleContribution );
        _standardFeedbackViewModel.SetElectricThrottleFeedbackContributionRight( _stbdElectricThrottleContribution );
    }
    else
    {
        _standardFeedbackViewModel.SetReverseLeft( _stbdReverse );
        _standardFeedbackViewModel.SetReverseLeftInner( _stbdInnerReverse );
        _standardFeedbackViewModel.SetReverseRightInner( _portInnerReverse );
        _standardFeedbackViewModel.SetReverseRight( _portReverse );

        _standardFeedbackViewModel.SetThrottleLeft( _stbdThrottle );
        _standardFeedbackViewModel.SetThrottleLeftInner( _stbdInnerThrottle );
        _standardFeedbackViewModel.SetThrottleRightInner( _portInnerThrottle );
        _standardFeedbackViewModel.SetThrottleRight( _portThrottle );

        _standardFeedbackViewModel.SetFiFiActivatedLeft( stbdOuterFiFiActivated );
        _standardFeedbackViewModel.SetFiFiActivatedLeftInner( stbdInnerFiFiActivated );
        _standardFeedbackViewModel.SetFiFiActivatedRightInner( portInnerFiFiActivated );
        _standardFeedbackViewModel.SetFiFiActivatedRight( portOuterFiFiActivated );

        _standardFeedbackViewModel.SetElectricThrottleFeedbackContributionLeft( _stbdElectricThrottleContribution );
        _standardFeedbackViewModel.SetElectricThrottleFeedbackContributionRight( _portElectricThrottleContribution );
    }
}
