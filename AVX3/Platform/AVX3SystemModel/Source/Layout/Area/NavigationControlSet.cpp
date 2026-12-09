/// A Navigation Control Set in the System Model.
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
/// Owns Sources for specific Navigation-based Control Modes (Heading and Velocity); and is bound to an XCIU.
///

// Includes
#include "AVX3SystemModel/Layout/Area/NavigationControlSet.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

NavigationControlSet::NavigationControlSet() :
    _navigationControlInputGroupData(),
    _headingInput( AVX3Types::DiagnosticCode::HeadingInput, _navigationControlInputGroupData ),
    _velocityInput( AVX3Types::DiagnosticCode::VelocityInput, _navigationControlInputGroupData ),
    _surgeThrustInput( AVX3Types::DiagnosticCode::SurgeThrustInput, _navigationControlInputGroupData ),
    _yawThrustInput( AVX3Types::DiagnosticCode::YawThrustInput, _navigationControlInputGroupData ),
    _rateOfTurnLimitInput( AVX3Types::DiagnosticCode::RateOfTurnLimitInput, _navigationControlInputGroupData ),
    _controlModeInput( AVX3Types::DiagnosticCode::ControlModeInput, _navigationControlInputGroupData )
{ }


void NavigationControlSet::Tick()
{
    // Tick base class RemoteControlSet sources
    // This will tick the 'TakeControlInput' source and call its own Trigger
    RemoteControlSet::Tick();

    // Tick NavigationControlSet sources
    {
        SourceEvents eventFlags;
        _headingInput.Tick( eventFlags );
        _velocityInput.Tick( eventFlags );
        _surgeThrustInput.Tick( eventFlags );
        _yawThrustInput.Tick( eventFlags );
        _rateOfTurnLimitInput.Tick( eventFlags );
        _controlModeInput.Tick( eventFlags );
        // Always Tick the PotentialSourceData LAST!
        _navigationControlInputGroupData.Tick();

        PullUpdatedTriggerIfRelevant<NavigationControlSet>( NavigationControlInputsUpdated, *this, eventFlags );
    }
}

bool NavigationControlSet::Host( IVisitor<IModelItem&>& visitor )
{
    // Visit NavigationControlSet and base class sources
    bool keepHosting =
        RemoteControlSet::Host( visitor ) &&
        visitor.Visit( _headingInput ) &&
        visitor.Visit( _velocityInput ) &&
        visitor.Visit( _surgeThrustInput ) &&
        visitor.Visit( _yawThrustInput ) &&
        visitor.Visit( _rateOfTurnLimitInput ) &&
        visitor.Visit( _controlModeInput );
    return keepHosting;
}


void NavigationControlSet::UpdateSourceExpiryTimes( bool inControl )
{
    uint16_t newOvertime;
    uint16_t newTimeout = CalculateSourceExpiryTimes( inControl, newOvertime );

    RemoteControlSet::SetSourceExpiryTimes( newTimeout, newOvertime );

    _navigationControlInputGroupData.SetTimeout( newTimeout );
    _navigationControlInputGroupData.Overtime = newOvertime;
}

void NavigationControlSet::SetParentOperatingPosition( OperatingPosition& parent )
{
    _pparent = &( parent );
    _index = parent.NavigationControlSetCount();
    parent.AddNavigationControlSet( *this );
    // Make sure we're only adding it ONCE...
    if ( _globalIndex == UINT8_MAX )
    {
        _globalIndex = parent.ParentControlStation()->ParentArea()->ParentSystem()->NavigationControlSets().Count();
        parent.ParentControlStation()->ParentArea()->ParentSystem()->NavigationControlSets().Add( *this );
    }
}


// Source Updaters - Update Sources by processing incoming messages

void NavigationControlSet::UpdateControlInputSources( const ControlInput& message,
                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork )
{
    auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().NavigationControlSet()
                                                    : nullptr;
    if ( ( psourceOwner != nullptr ) && ( message.ControlType == HJTypes::ControlSetType::Navigation ) )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents inputEvents;
        SourceEvents takeControlEvents;

        switch ( message.InputControlMode )
        {
        case ControlMode::HeadingAndVelocity:
            // Translate message Position[2] ('Yaw' for 3-Axis) into Heading Angle
            {
                // This scales -100% => 0.0 degrees and +100% => 360.0 degrees
                auto input = Convert::ScaleTo<AngleDegrees, SignalBipolar>( message.Position[2] );
                psourceOwner->_headingInput.Update( input, sourceNetwork, inputEvents );
            }
            // Translate message Position[1] ('Sway' for 3-Axis) into Rate of Turn Limit
            {
                auto input = Convert::ScaleTo<AngularVelocity, SignalBipolar>( message.Position[1] );
                psourceOwner->_rateOfTurnLimitInput.Update( input, sourceNetwork, inputEvents );
            }
            // Translate message Position[0] ('Surge' for 3-Axis) into Velocity
            {
                auto input = Convert::ScaleTo<VelocityBipolar, SignalBipolar>( message.Position[0] );
                psourceOwner->_velocityInput.Update( input, sourceNetwork, inputEvents );
            }
            // These are unused in this Mode - 'Update' to their current value so they don't cause Faults...
            psourceOwner->_surgeThrustInput.Update( psourceOwner->_surgeThrustInput.Value( SignalBipolar::NotFitted ), sourceNetwork, inputEvents );
            psourceOwner->_yawThrustInput.Update( psourceOwner->_yawThrustInput.Value( SignalBipolar::NotFitted ), sourceNetwork, inputEvents );
            break;
        case ControlMode::HeadingAndSurgeThrust:
            // Translate message Position[2] ('Yaw' for 3-Axis) into Heading Angle
            {
                // This scales -100% => 0.0 degrees and +100% => 360.0 degrees
                auto input = Convert::ScaleTo<AngleDegrees, SignalBipolar>( message.Position[2] );
                psourceOwner->_headingInput.Update( input, sourceNetwork, inputEvents );
            }
            // Translate message Position[1] ('Sway' for 3-Axis) into Rate of Turn Limit
            {
                auto input = Convert::ScaleTo<AngularVelocity, SignalBipolar>( message.Position[1] );
                psourceOwner->_rateOfTurnLimitInput.Update( input, sourceNetwork, inputEvents );
            }
            // Position[0] = 'Surge' for 3-Axis
            psourceOwner->_surgeThrustInput.Update( message.Position[0], sourceNetwork, inputEvents );
            // These are unused in this Mode - 'Update' to their current value so they don't cause Faults...
            psourceOwner->_velocityInput.Update( psourceOwner->_velocityInput.Value( VelocityBipolar::NotFitted ), sourceNetwork, inputEvents );
            psourceOwner->_yawThrustInput.Update( psourceOwner->_yawThrustInput.Value( SignalBipolar::NotFitted ), sourceNetwork, inputEvents );
            break;
        case ControlMode::YawThrustAndVelocity:
            // Translate message Position[0] ('Surge' for 3-Axis) into Velocity
            {
                auto input = Convert::ScaleTo<VelocityBipolar, SignalBipolar>( message.Position[0] );
                psourceOwner->_velocityInput.Update( input, sourceNetwork, inputEvents );
            }
            // Translate message Position[1] ('Sway' for 3-Axis) into Rate of Turn Limit
            {
                auto input = Convert::ScaleTo<AngularVelocity, SignalBipolar>( message.Position[1] );
                psourceOwner->_rateOfTurnLimitInput.Update( input, sourceNetwork, inputEvents );
            }
            // Position[2] = 'Yaw' for 3-Axis
            psourceOwner->_yawThrustInput.Update( message.Position[2], sourceNetwork, inputEvents );
            // These are unused in this Mode - 'Update' to their current value so they don't cause Faults...
            psourceOwner->_headingInput.Update( psourceOwner->_headingInput.Value( AngleDegrees::NotFitted ), sourceNetwork, inputEvents );
            psourceOwner->_surgeThrustInput.Update( psourceOwner->_surgeThrustInput.Value( SignalBipolar::NotFitted ), sourceNetwork, inputEvents );
            break;
        default:
            psourceOwner->_headingInput.Update( AngleDegrees::NotFitted, sourceNetwork, inputEvents );
            psourceOwner->_velocityInput.Update( VelocityBipolar::NotFitted, sourceNetwork, inputEvents );
            psourceOwner->_surgeThrustInput.Update( SignalBipolar::NotFitted, sourceNetwork, inputEvents );
            psourceOwner->_yawThrustInput.Update( SignalBipolar::NotFitted, sourceNetwork, inputEvents );
            psourceOwner->_rateOfTurnLimitInput.Update( AngularVelocity::NotFitted, sourceNetwork, inputEvents );
            break;
        }
        psourceOwner->_controlModeInput.Update( message.InputControlMode, sourceNetwork, inputEvents );
        psourceOwner->_takeControlInput.Update( message.TakeControl, sourceNetwork, takeControlEvents );

        // Notify users of potential changes
        PullUpdatedTriggerIfRelevant<RemoteControlSet>( TakeControlInputUpdated, *psourceOwner, takeControlEvents );
        PullUpdatedTriggerIfRelevant<NavigationControlSet>( NavigationControlInputsUpdated, *psourceOwner, inputEvents );
    }
}

}
// namespace HamJet::Models::SystemModels::AVX3
