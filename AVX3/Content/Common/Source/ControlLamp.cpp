/// Manages the indicators on and around the Take Control button.
/// Its purpose is to show the system control state information relevant to the Unit in question (CIU, MBU, xJU, etc) to the operator.
/// Namely In-Control, Lock, and Button Availability.
///
/// Consists of three Indicators (usually dimmable).
///

// Includes
#include "ControlLamp.h"

#include "LampTester.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;


// Defines

// Types

// External data

// Local data
Indicator* ControlLamp::_pctrl = nullptr;
Indicator* ControlLamp::_plock = nullptr;
Indicator* ControlLamp::_pbtn = nullptr;
ControlLamp::IndicatorsEnabledFunction* ControlLamp::_peyebrowEnabled = nullptr;

bool ControlLamp::_ctrlState = false;
bool ControlLamp::_lockState = false;
bool ControlLamp::_btnState = false;

const ControlSetContext* ControlLamp::_plocalContext = nullptr;


// Local Functions
void ControlLamp::Init( Indicator& ctrlIndicator,
                        Indicator& lockIndicator,
                        Indicator& btnIndicator,
                        IndicatorsEnabledFunction* peyebrowEnabled /*= nullptr*/ )
{
    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( ctrlIndicator );
    LampTester::AddIndicator( lockIndicator );
    LampTester::AddIndicator( btnIndicator );

    _pctrl = &ctrlIndicator;
    _plock = &lockIndicator;
    _pbtn = &btnIndicator;
    _peyebrowEnabled = peyebrowEnabled;
}

void ControlLamp::Tick()
{
    if ( !LampTester::TestInProgress() )
    {
        TickBinary();
    }
}

void ControlLamp::HandleInControlSetUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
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
                inControl = ( inControlSet.value() == *_plocalContext );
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
        _ctrlState = inControl;
    }
}

void ControlLamp::HandleControlTransferLockedUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        bool controlTransferIsLockedAtThisStation = false;
        if ( _plocalContext != nullptr )
        {
            const auto inControlSet = remoteController.InControlSetContext().Latched();
            if ( const auto locked = remoteController.ControlTransferLocked().Latched();
                 locked.has_value() && inControlSet.has_value() )
            {
                // If the sources are functional (not expired or invalid), then the call to this function
                // should have come via an Update from the SourceManager.
                // We assume that SourceManager checks the OperatingCondition is Operational before updating
                // Sources and triggering this Trigger, and it will also have filtered out any Triggers that
                // aren't from OUR Leader.
                _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

                if ( inControlSet.value().ControlStationMatches( _plocalContext->AreaIndex(), _plocalContext->ControlStationIndex() ) )
                {
                    controlTransferIsLockedAtThisStation = locked.value();
                }
                else
                {
                    // Default to unlocked.
                }
            }
            else
            {
                // Default to unlocked.
            }
        }
        else
        {
            // Default to unlocked.
        }
        _lockState = controlTransferIsLockedAtThisStation;
    }
}

void ControlLamp::HandleTakeControlAvailableUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceUpdated )
    {
        // We assume that SourceManager checks the OperatingCondition is Operational before updating
        // Sources and triggering this Trigger, and it will also have filtered out any Triggers that
        // aren't from OUR Leader.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        _btnState = remoteController.TakeControlAvailable().Value( false );
    }
    // Only follow our current Leader...
    else if ( eventFlags.LatchedSourceExpired &&
              MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        // Always process expiries, not matter what the OperatingCondition, but only handle the expiry if it relates to OUR Leader.
        // This Trigger only gets pulled if the TakeControlAvailable source is non-functional
        _btnState = false;
    }
    else
    {
        // Irrelevant Status flag
    }
}

void ControlLamp::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
        OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    if ( !psignallingSTM->SubstateOfOperational( current ) )
    {
        // Not operational - turn all lamps off
        _ctrlState = false;
        _lockState = false;
        _btnState = false;
    }
}

void ControlLamp::SetLocalContext( const ControlSetContext* plocalContext )
{
    _plocalContext = plocalContext;
}

void ControlLamp::TickBinary()
{
    bool eyebrowEnabled = ( ( _peyebrowEnabled == nullptr ) || _peyebrowEnabled() );

    if ( _pctrl != nullptr )
    {
        _pctrl->SetState( eyebrowEnabled && _ctrlState );
    }

    if ( _plock != nullptr )
    {
        _plock->SetState( eyebrowEnabled && _lockState );
    }

    // Note that the Button is NOT disabled along with the eyebrow indicators
    if ( _pbtn != nullptr )
    {
        _pbtn->SetState( _btnState );
    }
}
