/// Class that models steering, dual reverse and dual throttle state (input/demand/feedback/output) for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HJTypes/Types.h"

// Defines

// Types

namespace AVX3 {

class StandardFeedbackViewModel : public ViewModel
{
public:
    /// Construct a Standard Feedback ViewModel
    ///
    StandardFeedbackViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the state of the ReverseLeft attribute
    ///
    bool SetReverseLeft( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set the state of the ReverseLeftInner attribute
    ///
    bool SetReverseLeftInner( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set the state of the ReverseCentre attribute
    ///
    bool SetReverseCentre( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set the state of the ReverseRightInner attribute
    ///
    bool SetReverseRightInner( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set the state of the ReverseRight attribute
    ///
    bool SetReverseRight( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set the state of the ThrottleLeft attribute
    ///
    bool SetThrottleLeft( HamJet::Types::HJTypes::Signal value );

    /// Set the state of the ThrottleLeftInner attribute
    ///
    bool SetThrottleLeftInner( HamJet::Types::HJTypes::Signal value );

    /// Set the state of the ThrottleCentre attribute
    ///
    bool SetThrottleCentre( HamJet::Types::HJTypes::Signal value );

    /// Set the state of the ThrottleRightInner attribute
    ///
    bool SetThrottleRightInner( HamJet::Types::HJTypes::Signal value );

    /// Set the state of the ThrottleRight attribute
    ///
    bool SetThrottleRight( HamJet::Types::HJTypes::Signal value );

    /// Set the state of the fifiActivatedLeft/LeftInner/Centre/RightInner/Right attribute
    ///
    bool SetFiFiActivatedLeft( bool active );
    bool SetFiFiActivatedLeftInner( bool active );
    bool SetFiFiActivatedCentre( bool active );
    bool SetFiFiActivatedRightInner( bool active );
    bool SetFiFiActivatedRight( bool active );

    /// Set the state of the ElectricThrottleFeedbackContributionLeft attribute
    ///
    bool SetElectricThrottleFeedbackContributionLeft( HamJet::Types::HJTypes::PercentageShort value );

    /// Set the state of the ElectricThrottleFeedbackContributionRight attribute
    ///
    bool SetElectricThrottleFeedbackContributionRight( HamJet::Types::HJTypes::PercentageShort value );

    /// Set the state of the Steering attribute
    ///
    bool SetSteering( HamJet::Types::HJTypes::PercentageBipolar value );

    /// Set whether a Port Jet is shown
    ///
    bool SetShowPortJet( bool isFitted );

    /// Set whether a Starboard Jet is shown
    ///
    bool SetShowStarboardJet( bool isFitted );

    /// Set whether the Port + Starboard Inner Jets are shown
    ///
    bool SetShowInnerJets( bool areFitted );

    /// Set whether the Centre Jet is shown
    ///
    bool SetShowCentreJet( bool isFitted );

    /// Set whether the Centre Jet has Reverse "highlighted" (highlightCentreReverse)
    ///
    bool SetCentreJetReverseIsHighlighted( bool isHighlighted );

protected:

    static const int8_t _ReverseError = INT8_MAX;
    static const uint8_t _ThrottleError = UINT8_MAX;
    static const int8_t _SteeringError = INT8_MAX;

    const char* _pName = "feedback";

    // The attributes of this ViewModel
    // Note these are all -100 to +100, or 0 to +100 with room for error values
    GUIAttribute<int8_t> _reverseLeft;
    GUIAttribute<int8_t> _reverseLeftInner;
    GUIAttribute<int8_t> _reverseCentre;
    GUIAttribute<int8_t> _reverseRightInner;
    GUIAttribute<int8_t> _reverseRight;

    GUIAttribute<uint8_t> _throttleLeft;
    GUIAttribute<uint8_t> _throttleLeftInner;
    GUIAttribute<uint8_t> _throttleCentre;
    GUIAttribute<uint8_t> _throttleRightInner;
    GUIAttribute<uint8_t> _throttleRight;

    GUIAttribute<bool> _fifiActivatedLeft;
    GUIAttribute<bool> _fifiActivatedLeftInner;
    GUIAttribute<bool> _fifiActivatedCentre;
    GUIAttribute<bool> _fifiActivatedRightInner;
    GUIAttribute<bool> _fifiActivatedRight;

    GUIAttribute<uint8_t> _electricThrottleContibutionLeft;
    GUIAttribute<uint8_t> _electricThrottleContibutionRight;

    GUIAttribute<int8_t> _steering;

    GUIAttribute<bool> _showLeft;
    GUIAttribute<bool> _showRight;
    GUIAttribute<bool> _showInners;
    GUIAttribute<bool> _showCentre;
    GUIAttribute<bool> _highlightCentreReverse;
    GUIAttribute<bool> _swapReverseThrottleFeedback;
};

}
