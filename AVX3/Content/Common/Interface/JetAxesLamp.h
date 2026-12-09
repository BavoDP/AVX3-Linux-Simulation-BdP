/// Base class for managing the Jet Axes Indicators corresponding to the state of the Steering Axis
/// and Reverse Axis of the Jet.
///
/// Indicators include:
///    Jet Steering Trackbar
///    Jet Reverse Trackbar
///    Trackbar center indicator
///
/// NOTE that this class provides a base - it is expected to be used by a derived class to actually control the Trackbar Lamps
/// for the particular Unit it is in.
///

#pragma once

// Includes
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "TrackbarIndicator.h"

#include "HamRTime/Patterns/Functor.h"


// Types

namespace AVX3
{
    class JetAxesLamp
    {
    public:
        using IsLocallyControlledFunction = HamJet::RTE::Patterns::Function<bool>;

        /// Initialise the JetAxesLamp with the Indicators that it will use, and an
        /// optional override for the base IsLocallyControlled()
        ///
        static void Init( TrackbarIndicator& steeringLeftTrackbar,
                          TrackbarIndicator& steeringRightTrackbar,
                          TrackbarIndicator& bucketTopTrackbar,
                          TrackbarIndicator& bucketBottomTrackbar,
                          AdjustableIndicator& centerIndicator,
                          IsLocallyControlledFunction* plocalControlOverride = nullptr );

        static void UpdateIndication( HamJet::Types::AVX3Types::TrackbarAxisFeedback steeringFeedback,
                                      HamJet::Types::HJTypes::IncDec steeringPulse,
                                      HamJet::Types::AVX3Types::TrackbarAxisFeedback reverseFeedback,
                                      HamJet::Types::HJTypes::IncDec reversePulse );

        /// Manually set the indications to off.
        /// NOTE: the lamp state will not be set until the next tick if lamps are NOT controlled locally
        ///       (i.e. they ARE listening to external messages).
        ///
        static void SetIndicatorsOff();

        /// Manually set the indications to on
        /// NOTE: the states will be overwritten if lamps are NOT controlled locally
        ///       (i.e. they ARE listening to external messages).
        ///
        static void SetIndicatorsOn();

        /// Invert the reverse axis indication
        ///
        static void SetReverseIsInverted( bool inverted ) { _reverseIsInverted = inverted; }

    private:
        // Private constructor as this is a static class
        JetAxesLamp() = delete;

        /// Handle Active and Inactive Indicator states
        ///
        static void TickBinary();

        /// Set an axis (both negative and positive Indicators) to the correct state given the feedback and the pulse
        ///
        static void SetAxis( TrackbarIndicator& negative, TrackbarIndicator& positive,
                             HamJet::Types::AVX3Types::TrackbarAxisFeedback feedback,
                             HamJet::Types::HJTypes::IncDec pulse );

        /// Convert TrackbarAxisFeedback into a TrackbarIndicator Value, depending on whether the trackbar in question is for the positive direction
        ///
        static uint_fast8_t ToTrackbarIndicatorValue( HamJet::Types::AVX3Types::TrackbarAxisFeedback value, bool isPositiveDirection );

        /// 'Local' control means another class in this Node App - I.e. NOT this class.
        /// See IsLocallyControlled.
        ///
        static bool IsUnderLocalControl();

    protected:
        /// Is the lamp being controlled locally?
        /// 'Local' control means another class in this Node App - I.e. NOT this class.
        ///
        static bool IsLocallyControlled()
        {
            return _isLocallyControlled();
        }

        // This is expected to be Ticked by an implementing class - and it MUST be at the `_TickPeriod`
        static void Tick();

        // Keep this aligned with the Tick period on the Handler
        static constexpr uint32_t _TickPeriod = 100;

        static IsLocallyControlledFunction _isLocallyControlled;

        static Indicator* _pcenter;
        static TrackbarIndicator* _psteeringPort;
        static TrackbarIndicator* _psteeringStarboard;
        static TrackbarIndicator* _pbucketUp;
        static TrackbarIndicator* _pbucketDown;

        static HamJet::Types::AVX3Types::TrackbarAxisFeedback _steeringFeedback;
        static HamJet::Types::HJTypes::IncDec _steeringPulse;
        static HamJet::Types::AVX3Types::TrackbarAxisFeedback _reverseFeedback;
        static HamJet::Types::HJTypes::IncDec _reversePulse;
        static bool _centerState;

        static bool _reverseIsInverted;

    };

}
