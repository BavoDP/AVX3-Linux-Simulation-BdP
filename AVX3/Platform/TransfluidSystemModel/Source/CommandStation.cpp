/// A Command Station in the Transfluid Lever-controlled Hybrid System Model.
/// Corresponds to EITHER a Transfluid Hybrid Command Lever OR a Hamilton Jet AVX System.
///

#include "TransfluidSystemModel/CommandStation.h"
#include "TransfluidSystemModel/TransfluidSystemModel.h"
#include "SystemModelBase/SetSourcesEnabledVisitor.h"

using namespace HamJet::Models::System::Transfluid;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::TransfluidProtocol;
using namespace HamJet::Protocols;
using namespace HamJet::Types::TransfluidTypes;
using namespace HamJet::Types;


// NOTE that this is `static` for the Transfluid System Model - there should be only one after all, and we need it static for use
// in the Source Updater functions...
TransfluidSystemModel* CommandStation::_pparentSystem = nullptr;

// Only ONE of each of these exists - ONLY the In-Command Station should be controlling these!! The fate of the world depends on it!!!
BasicNonRedundantSource<TransfluidPotentialSourceData, HamJet::Types::TransfluidTypes::GearState> CommandStation::_gearboxDemands[SystemConstraints::MaximumHybridPropulsionLines]{
    { ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::GearboxDemand ) },
    { ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::GearboxDemand ) } };
BasicNonRedundantSource<TransfluidPotentialSourceData, HamJet::Types::TransfluidTypes::Percent> CommandStation::_throttleDemands[SystemConstraints::MaximumHybridPropulsionLines]{
    { ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::ThrottleDemand ) },
    { ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::ThrottleDemand ) } };
BasicNonRedundantSource<TransfluidPotentialSourceData, bool> CommandStation::_isDemandingBoostMode{ ToHJDiagnosticCode( DiagnosticCode::IsDemandingBoostMode ) };
BasicNonRedundantSource<TransfluidPotentialSourceData, bool> CommandStation::_toggleGenerationMode{ ToHJDiagnosticCode( DiagnosticCode::ToggleGenerationMode ) };
BasicNonRedundantSource<TransfluidPotentialSourceData, bool> CommandStation::_activateDieselMode{ ToHJDiagnosticCode( DiagnosticCode::ActivateDieselMode ) };
BasicNonRedundantSource<TransfluidPotentialSourceData, bool> CommandStation::_activateElectricMode{ ToHJDiagnosticCode( DiagnosticCode::ActivateElectricMode ) };


bool CommandStation::_globalSourcesAreEnabled = true;


bool CommandStation::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    keepHosting = keepHosting && visitor.Visit( _isEnabled );
    keepHosting = keepHosting && visitor.Visit( _isRequestingCommand );
    keepHosting = keepHosting && visitor.Visit( _isInCommand );
    keepHosting = keepHosting && visitor.Visit( _isInThrottleWarmUp );
    // Host() these ONCE only for each pass...
    // Host for the 'In-Command' Station as these Sources only apply to THAT Station.
    // NOTE that this is DIFFERENT from the Tick() function!!!
    // In this case we want to disable / check the global Sources according to the Station In-Command.
    // NOTE that if we have deliberately Disabled this Station then it CANNOT be in-command and CANNOT request command.
    // Such is the way of these things...
    if ( IsInCommand().Value( false ) )
    {
        keepHosting = keepHosting && visitor.Visit( _isDemandingBoostMode );
        keepHosting = keepHosting && visitor.Visit( _toggleGenerationMode );
        keepHosting = keepHosting && visitor.Visit( _activateDieselMode );
        keepHosting = keepHosting && visitor.Visit( _activateElectricMode );
        for ( uint_fast8_t i = 0; ( i < SystemConstraints::MaximumHybridPropulsionLines ) && keepHosting; i++ )
        {
            keepHosting = keepHosting && visitor.Visit( _gearboxDemands[i] );
            keepHosting = keepHosting && visitor.Visit( _throttleDemands[i] );
        }
    }
    return keepHosting;
}

void CommandStation::Tick()
{
    SourceEvents eventFlags;

    _isEnabled.Tick( eventFlags );
    _isRequestingCommand.Tick( eventFlags );
    _isInCommand.Tick( eventFlags );
    _isInThrottleWarmUp.Tick( eventFlags );
    // It is vital that we only Tick() these ONCE for each Model Tick...
    // Tick for the FIRST CommandStation rather than for the 'In-Command' Station to cover the case when no-one is 'In-Command'
    if ( (_pparentSystem != nullptr) && (_pparentSystem->FindCommandStation( 0uL ) == this) )
    {
        _isDemandingBoostMode.Tick( eventFlags );
        _toggleGenerationMode.Tick( eventFlags );
        _activateDieselMode.Tick( eventFlags );
        _activateElectricMode.Tick( eventFlags );
        for ( uint_fast8_t i = 0; ( i < SystemConstraints::MaximumHybridPropulsionLines ); i++ )
        {
            _gearboxDemands[i].Tick( eventFlags );
            _throttleDemands[i].Tick( eventFlags );
        }
    }
    PullUpdatedTriggerIfRelevant<CommandStation>( CommandStationUpdated, *this, eventFlags );
}


void CommandStation::SetSourcesEnabled( bool enabled )
{
    // ALWAYS disable Sources, but only re-enable on change.
    // This avoids any weirdness if disabling some of the Sources and not others...
    if ( !enabled || !_sourcesAreEnabled || !_globalSourcesAreEnabled )
    {
        // Using the Visitor pattern as implemented in the system model
        SetSourcesEnabledVisitor visitor( enabled );
        // This will cascade through to Sources for any Linked Source Owners too!
        Host( visitor );
        // Update local state
        if ( _sourcesAreEnabled && IsInCommand().Value( false ) )
        {
            _globalSourcesAreEnabled = enabled;
        }
        _sourcesAreEnabled = enabled;
    }
}


const GenericSource<GearState>& CommandStation::GearboxDemand( HJTypes::PropulsionLineLocation location ) const
{
    int32_t index = PropulsionLineMap::Index( location );
    _TRACE_ASSERT_INFO_( (0 <= index) && (index < SystemConstraints::MaximumHybridPropulsionLines), "Illegal PropulsionLineLocation" );
    return _gearboxDemands[index];
}

const GenericSource<Percent>& CommandStation::ThrottleDemand( HJTypes::PropulsionLineLocation location ) const
{
    int32_t index = PropulsionLineMap::Index( location );
    _TRACE_ASSERT_INFO_( (0 <= index) && (index < SystemConstraints::MaximumHybridPropulsionLines), "Illegal PropulsionLineLocation" );
    return _throttleDemands[index];
}


void CommandStation::SetParentSystem( TransfluidSystemModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.AddCommandStation( *this );
}


void CommandStation::Update( const DrivetrainControlRequestHJ& message )
{
    // NOTE! We track ourselves!!! Depends on a Loopback...
    if ( _pparentSystem != nullptr )
    {
        if ( auto* ptarget = _pparentSystem->FindCommandStation( NodeID::HJStation );
             ptarget != nullptr )
        {
            ptarget->UpdateDrivetrainControlRequest( message );
        }
    }
}

void CommandStation::Update( const DrivetrainControlRequestTF& message )
{
    if ( _pparentSystem != nullptr )
    {
        if ( auto* ptarget = _pparentSystem->FindCommandStation( NodeID::TransfluidStation );
             ptarget != nullptr )
        {
            ptarget->UpdateDrivetrainControlRequest( message );
        }
    }
}

void CommandStation::Update( const DrivetrainControl& message )
{
    if ( (_pparentSystem != nullptr) && message.StationCommand )
    {
        // Only ONE of each of these exists - ONLY the In-Command Station should be controlling these!! The fate of the world depends on it!!!
        SourceEvents eventFlags;

        // NOTE: Only Boost is a 'Demand' State - other Mode changes are essentially 'Activate' Events (and successive 'Generation' events toggle
        // the Mode On/Off).
        _isDemandingBoostMode.Update( message.BoostMode, eventFlags );
        _toggleGenerationMode.Update( message.GenerationMode, eventFlags );
        _activateDieselMode.Update( message.DieselMode, eventFlags );
        _activateElectricMode.Update( message.ElectricMode, eventFlags );

        // As per http://hamctl/trac/ticket/8695
        // When the Transfuild lever is in control, and in warm-up mode, the PortGear and StarboardGear fields
        // may still show a demand. We suppress the demand here, and pass Neutral into AVX.
        auto portIndex = PropulsionLineMap::Index( HJTypes::PropulsionLineLocation::PortOuter );
        _gearboxDemands[portIndex].Update( message.StationWarm ? TransfluidTypes::GearState::Neutral
                                                               : message.PortGear,
                                           eventFlags );
        _throttleDemands[portIndex].Update( message.PortThrottle, eventFlags );

        auto starboardIndex = PropulsionLineMap::Index( HJTypes::PropulsionLineLocation::StarboardOuter );
        if ( message.Synchronised )
        {
            // 'Synchronised' means Port and Starboard use the same demand...
            _gearboxDemands[starboardIndex].Update( message.StationWarm ? TransfluidTypes::GearState::Neutral
                                                                        : message.PortGear,
                                                    eventFlags );
            _throttleDemands[starboardIndex].Update( message.PortThrottle, eventFlags );
        }
        else
        {
            _gearboxDemands[starboardIndex].Update( message.StationWarm ? TransfluidTypes::GearState::Neutral
                                                                        : message.StarboardGear,
                                                    eventFlags );
            _throttleDemands[starboardIndex].Update( message.StarboardThrottle, eventFlags );
        }
        auto* pInCommandStation = _pparentSystem->FindCommandStationInCommand();
        if ( pInCommandStation != nullptr )
        {
            PullUpdatedTriggerIfRelevant<CommandStation>( CommandStationUpdated, *pInCommandStation, eventFlags );
        }
    }
}


void CommandStation::UpdateDrivetrainControlRequest( const BaseProtocol::IParameterGroup& message )
{
    // NOTE that this relies on the Drivetrain Control request HJ/TF messages being IDENTICAL - which they currently are...
    const DrivetrainControlRequestHJ& requestMessage = static_cast<const DrivetrainControlRequestHJ&>( message );
    SourceEvents eventFlags;

    _isEnabled.Update( requestMessage.StationActive, eventFlags );
    _isRequestingCommand.Update( requestMessage.StationCommandRequest, eventFlags );
    _isInCommand.Update( requestMessage.StationCommand, eventFlags );
    _isInThrottleWarmUp.Update( requestMessage.StationWarm, eventFlags );

    PullUpdatedTriggerIfRelevant<CommandStation>( CommandStationUpdated, *this, eventFlags );
}
