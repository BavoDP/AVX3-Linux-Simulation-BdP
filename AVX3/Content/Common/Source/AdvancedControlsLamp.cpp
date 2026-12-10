/// Manages the Advanced Control (JETanchor) Indicators
///

// Includes
#include "AdvancedControlsLamp.h"

#include "LampTester.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types::HJTypes;


// Defines

// Types

// External data

// Local data
bool AdvancedControlsLamp::_stationKeepingInputIsFitted = false;
bool AdvancedControlsLamp::_virtualAnchorInputIsFitted = false;
Indicator* AdvancedControlsLamp::_pvirtualAnchorAvailable = nullptr;
Indicator* AdvancedControlsLamp::_pstationKeepingAvailable = nullptr;
Indicator* AdvancedControlsLamp::_pvirtualAnchorActive = nullptr;
Indicator* AdvancedControlsLamp::_pstationKeepingActive = nullptr;
Indicator* AdvancedControlsLamp::_pvessel = nullptr;
Indicator* AdvancedControlsLamp::_ptext = nullptr;
AdvancedControlsLamp::IndicatorsEnabledFunction* AdvancedControlsLamp::_pindicatorsEnabled = nullptr;

bool AdvancedControlsLamp::_virtualAnchorAvailableState = false;
bool AdvancedControlsLamp::_stationKeepingAvailableState = false;
bool AdvancedControlsLamp::_virtualAnchorActiveState = false;
bool AdvancedControlsLamp::_stationKeepingActiveState = false;

bool AdvancedControlsLamp::_inControlState = false;
const ControlSetContext* AdvancedControlsLamp::_plocalContext = nullptr;


// Local Functions
void AdvancedControlsLamp::Init( Indicator& virtualAnchorAvailableIndicator,
                                 Indicator& stationKeepingAvailableIndicator,
                                 Indicator& virtualAnchorActiveIndicator,
                                 Indicator& stationKeepingActiveIndicator,
                                 Indicator& vesselIndicator,
                                 Indicator& textIndicator,
                                 IndicatorsEnabledFunction* pindicatorsEnabled /*= nullptr*/ )
{
    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( virtualAnchorAvailableIndicator );
    LampTester::AddIndicator( stationKeepingAvailableIndicator );
    LampTester::AddIndicator( virtualAnchorActiveIndicator );
    LampTester::AddIndicator( stationKeepingActiveIndicator );
    LampTester::AddIndicator( vesselIndicator );
    LampTester::AddIndicator( textIndicator );

    _pvirtualAnchorAvailable = &virtualAnchorAvailableIndicator;
    _pstationKeepingAvailable = &stationKeepingAvailableIndicator;
    _pvirtualAnchorActive = &virtualAnchorActiveIndicator;
    _pstationKeepingActive = &stationKeepingActiveIndicator;
    _pvessel = &vesselIndicator;
    _ptext = &textIndicator;
    _pindicatorsEnabled = pindicatorsEnabled;
}

void AdvancedControlsLamp::Tick()
{
    if ( !LampTester::TestInProgress() )
    {
        TickBinary();
    }
}

void AdvancedControlsLamp::HandleParametersUpdated( bool stationKeepingInputIsFitted,
                                                    bool virtualAnchorInputIsFitted )
{
    _stationKeepingInputIsFitted = stationKeepingInputIsFitted;
    _virtualAnchorInputIsFitted = virtualAnchorInputIsFitted;
}


void AdvancedControlsLamp::HandleInControlSetUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        bool inControl = false;
        if ( _plocalContext != nullptr )
        {
            if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
                 inControlSet.has_value() )
            {
                // If the source is functional (not expired or invalid), then the call to this function
                // should have come via an Update from the SourceManager.
                // We assume that SourceManager checks the OperatingCondition is Operational before updating
                // Sources and triggering this Trigger, and it will also have filtered out any Triggers that
                // aren't from OUR Leader.
                _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );
                inControl = inControlSet.value().ControlSetMatches( _plocalContext->AreaIndex(),
                                                                    _plocalContext->ControlStationIndex(),
                                                                    _plocalContext->OperatingPositionIndex(),
                                                                    _plocalContext->ControlSetIndex(),
                                                                    _plocalContext->Type() );
            }
            else
            {
                // Default to not in control
            }
        }
        else
        {
            // Default to not in control
        }
        _inControlState = inControl;
    }
}

void AdvancedControlsLamp::HandleRemoteAvailabilityUpdated( RemoteController & remoteController, const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _stationKeepingAvailableState = ( _stationKeepingInputIsFitted &&
                                          remoteController.StationKeepingIsAvailable().Value( false ) );

        _virtualAnchorAvailableState = ( _virtualAnchorInputIsFitted &&
                                         remoteController.VirtualAnchorIsAvailable().Value( false ) );
    }
}

void AdvancedControlsLamp::HandleControlModeAndActionUpdated( RemoteController & remoteController, const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _stationKeepingActiveState = remoteController.ControlMode().Equals( ControlMode::StationKeeping );
        _virtualAnchorActiveState = remoteController.ControlMode().Equals( ControlMode::VirtualAnchor );
    }
}

void AdvancedControlsLamp::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                    OperatingConditionSTM::State previous,
                                                                    OperatingConditionSTM::State current )
{
    if ( !psignallingSTM->SubstateOfOperational( current ) )
    {
        // Not operational - turn all lamps off
        _inControlState = false;
    }
}

void AdvancedControlsLamp::SetLocalContext( ControlSetContext* plocalContext )
{
    _plocalContext = plocalContext;
}

void AdvancedControlsLamp::TickBinary()
{
    bool indicatorsEnabled = ( ( _pindicatorsEnabled == nullptr ) || _pindicatorsEnabled() );

    if ( _pvirtualAnchorAvailable != nullptr )
    {
        _pvirtualAnchorAvailable->SetState( indicatorsEnabled && _virtualAnchorAvailableState && _inControlState );
    }
    if ( _pstationKeepingAvailable != nullptr )
    {
        _pstationKeepingAvailable->SetState( indicatorsEnabled && _stationKeepingAvailableState && _inControlState );
    }
    if ( _pvirtualAnchorActive != nullptr )
    {
        _pvirtualAnchorActive->SetState( indicatorsEnabled && _virtualAnchorActiveState && _inControlState );
    }
    if ( _pstationKeepingActive != nullptr )
    {
        _pstationKeepingActive->SetState( indicatorsEnabled && _stationKeepingActiveState && _inControlState );
    }
    if ( _pvessel != nullptr )
    {
        _pvessel->SetState( indicatorsEnabled && _inControlState );
    }
    if ( _ptext != nullptr )
    {
        _ptext->SetState( indicatorsEnabled && _inControlState );
    }
}
