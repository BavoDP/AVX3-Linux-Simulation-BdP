/// A Hybrid Propulsion-line in the Transfluid Lever-controlled Hybrid System Model
///
#include "TransfluidSystemModel/HybridPropulsionLine.h"
#include "TransfluidSystemModel/TransfluidSystemModel.h"
#include "SystemModelBase/SetSourcesEnabledVisitor.h"

using namespace HamJet::Models::System::Transfluid;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::TransfluidProtocol;
using namespace HamJet::Protocols;
using namespace HamJet::Types;


// NOTE that this is `static` for the Transfluid System Model - there should be only one after all, and we need it static for use
// in the Source Updater functions...
TransfluidSystemModel* HybridPropulsionLine::_pparentSystem = nullptr;


bool HybridPropulsionLine::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting = true;

    keepHosting = keepHosting && visitor.Visit( _driveMode );
    keepHosting = keepHosting && visitor.Visit( _dieselModeAvailable );
    keepHosting = keepHosting && visitor.Visit( _electricModeAvailable );
    keepHosting = keepHosting && visitor.Visit( _boostModeAvailable );
    keepHosting = keepHosting && visitor.Visit( _generationModeAvailable );
    keepHosting = keepHosting && visitor.Visit( _rpmOutput );
    keepHosting = keepHosting && visitor.Visit( _throttleAttenuation );

    return keepHosting;
}

void HybridPropulsionLine::Tick()
{
    {
        SourceEvents eventFlags;

        _driveMode.Tick( eventFlags );
        _dieselModeAvailable.Tick( eventFlags );
        _electricModeAvailable.Tick( eventFlags );
        _boostModeAvailable.Tick( eventFlags );
        _generationModeAvailable.Tick( eventFlags );
        _rpmOutput.Tick( eventFlags );

        PullUpdatedTriggerIfRelevant<HybridPropulsionLine>( HybridPropulsionLineFeedbackUpdated, *this, eventFlags );
    }
    {
        SourceEvents eventFlags;

        _throttleAttenuation.Tick( eventFlags );

        PullUpdatedTriggerIfRelevant<HybridPropulsionLine>( HybridPropulsionLineThrottleAttenuationUpdated, *this, eventFlags );
    }
}

void HybridPropulsionLine::SetSourcesEnabled( bool enabled )
{
    // ALWAYS disable Sources, but only re-enable on change.
    // This avoids any weirdness if disabling some of the Sources and not others...
    if ( !enabled || !_sourcesAreEnabled )
    {
        // Using the Visitor pattern as implemented in the system model
        SetSourcesEnabledVisitor visitor( enabled );
        // This will cascade through to Sources for any Linked Source Owners too!
        Host( visitor );
        // Update local state
        _sourcesAreEnabled = enabled;
    }
}


void HybridPropulsionLine::SetParentSystem( TransfluidSystemModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.AddHybridPropulsionLine( *this );
}


void HybridPropulsionLine::Update( const ControlFeedbackPort& message )
{
    if ( _pparentSystem != nullptr )
    {
        if ( auto* ptarget = _pparentSystem->FindHybridPropulsionLine( HJTypes::PropulsionLineLocation::PortOuter );
             ptarget != nullptr )
        {
            ptarget->UpdateControlFeedback( message );
        }
    }
}

void HybridPropulsionLine::Update( const ControlFeedbackStarboard& message )
{
    if ( _pparentSystem != nullptr )
    {
        if ( auto* ptarget = _pparentSystem->FindHybridPropulsionLine( HJTypes::PropulsionLineLocation::StarboardOuter );
             ptarget != nullptr )
        {
            ptarget->UpdateControlFeedback( message );
        }
    }
}

void HybridPropulsionLine::Update( const ThrottleAttenuationPort& message )
{
    if ( _pparentSystem != nullptr )
    {
        if ( auto* ptarget = _pparentSystem->FindHybridPropulsionLine( HJTypes::PropulsionLineLocation::PortOuter );
             ptarget != nullptr )
        {
            ptarget->UpdateThrottleAttenuation( message );
        }
    }
}


void HybridPropulsionLine::Update( const ThrottleAttenuationStarboard& message )
{
    if ( _pparentSystem != nullptr )
    {
        if ( auto* ptarget = _pparentSystem->FindHybridPropulsionLine( HJTypes::PropulsionLineLocation::StarboardOuter );
             ptarget != nullptr )
        {
            ptarget->UpdateThrottleAttenuation( message );
        }
    }
}


void HybridPropulsionLine::UpdateControlFeedback( const BaseProtocol::IParameterGroup& message )
{
    // NOTE that this relies on the Control Feedback Port/Starboard messages being IDENTICAL - which they currently are...
    const ControlFeedbackPort& feedbackMessage = static_cast<const ControlFeedbackPort&>( message );
    SourceEvents eventFlags;

    _driveMode.Update( feedbackMessage.DriveMode, eventFlags );
    _dieselModeAvailable.Update( feedbackMessage.DieselModeAvailable, eventFlags );
    _electricModeAvailable.Update( feedbackMessage.ElectricModeAvailable, eventFlags );
    _boostModeAvailable.Update( feedbackMessage.BoostModeAvailable, eventFlags );
    _generationModeAvailable.Update( feedbackMessage.GenerationModeAvailable, eventFlags );
    _rpmOutput.Update( feedbackMessage.RPMOutput, eventFlags );

    PullUpdatedTriggerIfRelevant<HybridPropulsionLine>( HybridPropulsionLineFeedbackUpdated, *this, eventFlags );
}

void HybridPropulsionLine::UpdateThrottleAttenuation( const BaseProtocol::IParameterGroup& message )
{
    // NOTE that this relies on the Throttle Attenuation Port/Starboard messages being IDENTICAL - which they currently are...
    const ThrottleAttenuationPort& attenuationMessage = static_cast<const ThrottleAttenuationPort&>( message );
    SourceEvents eventFlags;

    _throttleAttenuation.Update( attenuationMessage.Attenuation, eventFlags );

    PullUpdatedTriggerIfRelevant<HybridPropulsionLine>( HybridPropulsionLineThrottleAttenuationUpdated, *this, eventFlags );
}
