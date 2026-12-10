/// Manages the Jet Axes Indicators corresponding to the state of the Steering Axis
/// and Reverse Axis of the Jet for the BIU.
///
/// Indicators include:
///    Jet Steering Trackbar
///    Jet Reverse Trackbar
///    Trackbar center indicator
///

// Includes
#include "BackupJetAxesLamp.h"
#include "TerminatorSetupManager.h"
#include "LampTester.h"

using namespace AVX3;
using namespace HamJet::Protocols;


//Local data
uint8_t BackupJetAxesLamp::_coolDownTicks = 0;


// Class Implementation

void BackupJetAxesLamp::Init( TrackbarIndicator& steeringLeftTrackbar,
                              TrackbarIndicator& steeringRightTrackbar,
                              TrackbarIndicator& bucketTopTrackbar,
                              TrackbarIndicator& bucketBottomTrackbar,
                              AdjustableIndicator& centerIndicator )
{
    // This will get *copied* into JetAxesLamp - so it doesn't need to be persistent
    JetAxesLamp::IsLocallyControlledFunction temporaryFunctor( BackupJetAxesLamp::IsUnderLocalControl );

    JetAxesLamp::Init( steeringLeftTrackbar, steeringRightTrackbar,
                       bucketTopTrackbar, bucketBottomTrackbar,
                       centerIndicator,
                       &temporaryFunctor );
}

void BackupJetAxesLamp::Handle( const AVX3Protocol::JetAxesIndication& jetAxesIndication,
                                ISO11783Protocol::Address sourceAddress )
{
    // PENDING: we want to check that the sourceAddress belongs to our Leader
    (void)sourceAddress;

    // Don't need to check for Operational - always show indication if we can see it (confirmed with Systems Team)

    // Set state for indicators
    UpdateIndication( jetAxesIndication.SteeringAxis,
                      jetAxesIndication.SteeringPulse,
                      jetAxesIndication.ReverseAxis,
                      jetAxesIndication.ReversePulse );

    // Reset the cool-down ticks
    static_assert( ( _CoolDownPeriod / _TickPeriod ) <= UINT8_MAX, "Size of BackupJetAxesLamp::_coolDownTicks is too small." );
    _coolDownTicks = ( _CoolDownPeriod / _TickPeriod );
}

void BackupJetAxesLamp::Tick()
{
    if ( !IsLocallyControlled() )
    {
        if ( _coolDownTicks == 0 )
        {
            // NOTE that as we are NOT locally controlled, this will not trigger a write to the
            // Indicator state - that will happen at the end when we Tick the base class...
            JetAxesLamp::SetIndicatorsOff();
        }
        else
        {
            _coolDownTicks--;
        }
    }
    // Tick the base class
    JetAxesLamp::Tick();
}


bool BackupJetAxesLamp::IsUnderLocalControl()
{
    // Local control for BIU can mean LampTester or TerminatorSetupManager
    return ( LampTester::TestInProgress() || TerminatorSetupManager::InSetup() );
}
