/// Manages the Mouse Boat Indicators (Gain and Hold)
///
/// @file   MouseBoatLamp.cpp
/// @date   16/05/2017
///
///


// Includes
#include "MouseBoatLamp.h"

#include "LampTester.h"
#include "IlluminationManager.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"

using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Types;

// Defines

// Types

// External data

// Local data
Indicator* MouseBoatLamp::_pgainDecrementAvailable = nullptr;
Indicator* MouseBoatLamp::_pgainIncrementAvailable = nullptr;
Indicator* MouseBoatLamp::_pholdActive = nullptr;

bool MouseBoatLamp::_inControlState = false;
bool MouseBoatLamp::_holdActiveState = false;

const HamJet::Models::SystemModels::AVX3::ControlSetContext* MouseBoatLamp::_plocalContext = nullptr;

void MouseBoatLamp::Init( AdjustableIndicator& gainDecrementAvailableIndicator,
                          AdjustableIndicator& gainIncrementAvailableIndicator,
                          AdjustableIndicator& holdActiveIndicator )
{
    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( gainDecrementAvailableIndicator );
    IlluminationManager::AddIndicator( gainDecrementAvailableIndicator );

    LampTester::AddIndicator( gainIncrementAvailableIndicator );
    IlluminationManager::AddIndicator( gainIncrementAvailableIndicator );

    LampTester::AddIndicator( holdActiveIndicator );
    IlluminationManager::AddIndicator( holdActiveIndicator );

    _pgainDecrementAvailable = &gainDecrementAvailableIndicator;
    _pgainIncrementAvailable = &gainIncrementAvailableIndicator;
    _pholdActive = &holdActiveIndicator;
}

void MouseBoatLamp::Tick()
{
    if ( !LampTester::TestInProgress() )
    {
        TickBinary();
    }
}

void MouseBoatLamp::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
        const SystemModels::AVX3::SourceEvents& eventFlags )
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

void MouseBoatLamp::HandleControlModeAndActionUpdated( SystemModels::AVX3::RemoteController & remoteController,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        // Active when in ThrustHold or VelocityHold
        _holdActiveState = ( remoteController.ControlAction().Equals( HJTypes::ControlAction::Holding ) &&
                             ( remoteController.ControlMode().Equals( HJTypes::ControlMode::Thrust ) ||
                               remoteController.ControlMode().Equals( HJTypes::ControlMode::Velocity ) ) );
    }
}

void MouseBoatLamp::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
    OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    if ( !psignallingSTM->SubstateOfOperational( current ) )
    {
        // Not operational - turn all lamps off
        _inControlState = false;
        _holdActiveState = false;
    }
}

void MouseBoatLamp::SetLocalContext( HamJet::Models::SystemModels::AVX3::ControlSetContext* plocalContext )
{
    _plocalContext = plocalContext;
}

void MouseBoatLamp::TickBinary()
{
    if ( _pgainDecrementAvailable != nullptr )
    {
        _pgainDecrementAvailable->SetState( _inControlState );
    }

    if ( _pgainIncrementAvailable != nullptr )
    {
        _pgainIncrementAvailable->SetState( _inControlState );
    }

    if ( _pholdActive != nullptr )
    {
        _pholdActive->SetState( _holdActiveState && _inControlState );
    }
}
