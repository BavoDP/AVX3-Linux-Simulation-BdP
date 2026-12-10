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

// Includes
#include "LampTester.h"
#include "IlluminationManager.h"
#include "HamRTime/Math/Math.h"

#include "JetAxesLamp.h"

using namespace AVX3;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Local data

// Default to the base `IsLocallyControlled()` - i.e. "Is the LampTester Test in-progress"
JetAxesLamp::IsLocallyControlledFunction JetAxesLamp::_isLocallyControlled( JetAxesLamp::IsUnderLocalControl );

TrackbarIndicator* JetAxesLamp::_psteeringPort = nullptr;
TrackbarIndicator* JetAxesLamp::_psteeringStarboard = nullptr;
TrackbarIndicator* JetAxesLamp::_pbucketUp = nullptr;
TrackbarIndicator* JetAxesLamp::_pbucketDown = nullptr;
Indicator* JetAxesLamp::_pcenter = nullptr;

TrackbarAxisFeedback JetAxesLamp::_steeringFeedback = TrackbarAxisFeedback::NotFitted;
IncDec JetAxesLamp::_steeringPulse = IncDec::None;
TrackbarAxisFeedback JetAxesLamp::_reverseFeedback = TrackbarAxisFeedback::NotFitted;
IncDec JetAxesLamp::_reversePulse = IncDec::None;
bool JetAxesLamp::_centerState = false;
bool JetAxesLamp::_reverseIsInverted = false;


// Class Implementation

void JetAxesLamp::Init( TrackbarIndicator& steeringLeftTrackbar,
                        TrackbarIndicator& steeringRightTrackbar,
                        TrackbarIndicator& bucketTopTrackbar,
                        TrackbarIndicator& bucketBottomTrackbar,
                        AdjustableIndicator& centerIndicator,
                        IsLocallyControlledFunction* plocalControlOverride /*= nullptr*/ )
{
    if ( plocalControlOverride != nullptr )
    {
        _isLocallyControlled = *plocalControlOverride;
    }

    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( steeringLeftTrackbar );
    IlluminationManager::AddIndicator( steeringLeftTrackbar );

    LampTester::AddIndicator( steeringRightTrackbar );
    IlluminationManager::AddIndicator( steeringRightTrackbar );

    LampTester::AddIndicator( bucketTopTrackbar );
    IlluminationManager::AddIndicator( bucketTopTrackbar );

    LampTester::AddIndicator( bucketBottomTrackbar );
    IlluminationManager::AddIndicator( bucketBottomTrackbar );

    LampTester::AddIndicator( centerIndicator );
    IlluminationManager::AddIndicator( centerIndicator );

    // PENDING: NCF: Forward facing only!
    _psteeringPort = &steeringLeftTrackbar;
    _psteeringStarboard = &steeringRightTrackbar;
    _pbucketUp = &bucketTopTrackbar;
    _pbucketDown = &bucketBottomTrackbar;
    _pcenter = &centerIndicator;
}

void JetAxesLamp::Tick()
{
    if ( !IsLocallyControlled() )
    {
        TickBinary();
    }
}

void JetAxesLamp::SetIndicatorsOff()
{
    _steeringFeedback = TrackbarAxisFeedback::Offset;
    _steeringPulse = IncDec::Invalid;
    _reverseFeedback = TrackbarAxisFeedback::Offset;
    _reversePulse = IncDec::Invalid;
    _centerState = false;

    // Tick now if it is locally controlled - otherwise we wait until the next Tick()
    if ( IsLocallyControlled() )
    {
        TickBinary();
    }
}

void JetAxesLamp::SetIndicatorsOn()
{
    _psteeringPort->SetState( true );
    _psteeringStarboard->SetState( true );
    _pbucketDown->SetState( true );
    _pbucketUp->SetState( true );
    _pcenter->SetState( true );
}

void JetAxesLamp::UpdateIndication( TrackbarAxisFeedback steeringFeedback,
                                    IncDec steeringPulse,
                                    TrackbarAxisFeedback reverseFeedback,
                                    IncDec reversePulse )
{
    // Set state for indicators
    _steeringFeedback = steeringFeedback;
    _steeringPulse = steeringPulse;
    _reverseFeedback = reverseFeedback;
    _reversePulse = reversePulse;
    // The center is always on unless we have lost comms
    _centerState = true;
}


void JetAxesLamp::TickBinary()
{
    // Steering
    if ( ( _psteeringPort != nullptr ) && ( _psteeringStarboard != nullptr ) )
    {
        SetAxis( *_psteeringPort, *_psteeringStarboard, _steeringFeedback, _steeringPulse );
    }

    // Bucket
    if ( ( _pbucketUp != nullptr ) && ( _pbucketDown != nullptr ) )
    {
        if ( _reverseIsInverted )
        {
            SetAxis( *_pbucketUp, *_pbucketDown, _reverseFeedback, _reversePulse );
        }
        else
        {
            SetAxis( *_pbucketDown, *_pbucketUp, _reverseFeedback, _reversePulse );
        }
    }

    // Center
    if ( _pcenter != nullptr )
    {
        _pcenter->SetState( _centerState );
    }

    TrackbarIndicator::TickNotFittedAnimation();
}

void JetAxesLamp::SetAxis( TrackbarIndicator& negative, TrackbarIndicator& positive, TrackbarAxisFeedback feedback, IncDec pulse )
{
    switch ( pulse )
    {
    case IncDec::Increment:
        positive.SetPulse();
        break;
    case IncDec::Decrement:
        negative.SetPulse();
        break;
    case IncDec::Invalid:
    default:
        // No pulses
        break;
    }

    // Always set the Feedback even if there is a pulse so that the other direction is still set correctly.
    if ( IsInRange( feedback ) )
    {
        negative.SetValue( ToTrackbarIndicatorValue( feedback, false ) );
        positive.SetValue( ToTrackbarIndicatorValue( feedback, true ) );
    }
    else
    {
        // Cancel the pulse only if it's a change in direction.
        negative.SetInvalid( positive.PulseAnimationIsActive() );
        positive.SetInvalid( negative.PulseAnimationIsActive() );
    }

    negative.TickPulseAnimation();
    positive.TickPulseAnimation();
}

uint_fast8_t JetAxesLamp::ToTrackbarIndicatorValue( TrackbarAxisFeedback value, bool isPositiveDirection )
{
    int_fast8_t numericValue = 0;
    if ( IsInRange( value ) )
    {
        static_assert( TrackbarAxisFeedback::Scale == 1, "Invalid assumption about TrackbarAxisFeedback::Scale!" );
        numericValue = static_cast<int_fast8_t>( value );
    }

    if ( isPositiveDirection )
    {
        return ( numericValue > 0 ) ? numericValue : 0;
    }
    else
    {
        return ( numericValue < 0 ) ? Abs( numericValue ) : 0;
    }
}


bool JetAxesLamp::IsUnderLocalControl()
{
    // Base local control means LampTester only
    return LampTester::TestInProgress();
}
