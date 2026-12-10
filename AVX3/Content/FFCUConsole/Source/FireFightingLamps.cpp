/// Manages the Fire Fighting Indicators
///

// Includes
#include <optional>
#include "FFCUConsole.h"
#include "FireFightingLamps.h"

#include "HJTypes/Utilities.h"

#include "LampTester.h"
#include "Context.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types::HJTypes;


// Types

// External data

// Local data
Indicator* FireFightingLamps::_ppumpStationActive = nullptr;
FlashableIndicator FireFightingLamps::_jetfighterMode;
Indicator* FireFightingLamps::_pjetfighterAvailable = nullptr;
Indicator* FireFightingLamps::_pthrottleIdleAvailable = nullptr;

JETfighterState FireFightingLamps::_fifiState = JETfighterState::Unknown;


// Class Implementation

void FireFightingLamps::Init( Indicator& pumpStationActive,
                              Indicator& jetfighterMode,
                              Indicator& jetfighterAvailable,
                              Indicator& throttleIdleAvailable )
{
    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( pumpStationActive );
    LampTester::AddIndicator( jetfighterMode );
    LampTester::AddIndicator( jetfighterAvailable );
    LampTester::AddIndicator( throttleIdleAvailable );

    _ppumpStationActive = &pumpStationActive;
    _jetfighterMode.SetIndicator( jetfighterMode );
    _pjetfighterAvailable = &jetfighterAvailable;
    _pthrottleIdleAvailable = &throttleIdleAvailable;
}

void FireFightingLamps::HandleFFSStatusUpdated( FFSController& ffsController, const SourceEvents& eventFlags )
{
    _fifiState = ffsController.State().Value( JETfighterState::Unknown );
}

void FireFightingLamps::HandleJETfighterActivateButtonStateChanged( ButtonState state )
{
    _activateButtonIsUsable = Utilities::ButtonIsUsable( state );
}

void FireFightingLamps::HandleJETfighterIdleThrottleButtonChanged( ButtonState state )
{
    _throttleIdleButtonIsUsable = Utilities::ButtonIsUsable( state );
}

void FireFightingLamps::Update()
{
    bool pumpStationActive = false;
    bool jetfighterOn = false;
    bool jetfighterPriming = false;
    bool fifiAvailable = false;
    bool throttleIdleAvailable = false;
    if ( FFCUConsole::ThisStationIsInControl() )
    {
        switch ( _fifiState )
        {
            case JETfighterState::PumpStationMode:
                pumpStationActive = true;
                [[fallthrough]];
            case JETfighterState::Active:
                throttleIdleAvailable = ( _fifiState != JETfighterState::PumpStationMode );
                jetfighterOn = true;
                [[fallthrough]];
            case JETfighterState::Available:
            case JETfighterState::Priming:
                fifiAvailable = true;
                [[fallthrough]];
            default:
                // Default to false
                break;
        }
        jetfighterPriming = ( _fifiState == JETfighterState::Priming );
    }
    // else, default all states to false

    if ( _ppumpStationActive != nullptr )
    {
        _ppumpStationActive->Set( pumpStationActive );
    }
    {
        _jetfighterMode.Set( jetfighterPriming ? FlashableIndicator::OnOff
                                               : jetfighterOn ? FlashableIndicator::On
                                                              : FlashableIndicator::Off );
    }
    if ( _pjetfighterAvailable != nullptr )
    {
        // Turn OFF the button if it is un-usable, even if the feature is available.
        // PENDING: FiFi: this behaviour may go system wide in the future but we are
        //          focusing on the FiFi project here as directed by the PO.
        _pjetfighterAvailable->Set( _activateButtonIsUsable && fifiAvailable );
    }
    if ( _pthrottleIdleAvailable != nullptr )
    {
        _pthrottleIdleAvailable->Set( _throttleIdleButtonIsUsable && throttleIdleAvailable );
    }
}
