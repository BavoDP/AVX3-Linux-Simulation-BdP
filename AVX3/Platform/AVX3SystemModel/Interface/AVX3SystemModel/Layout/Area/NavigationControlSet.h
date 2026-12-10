/// A Navigation Control Set in the System Model.
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
/// Owns Sources for specific Navigation-based Control Modes (Heading and Velocity); and is bound to an XCIU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Layout/Area/RemoteControlSet.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
// Forward declaration of classes referenced by this class
class Node;


/// A Navigation Control Set in the System Model.
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
/// Owns Sources for specific Navigation-based Control Modes (Heading and Velocity); and is bound to an XCIU.
///
class NavigationControlSet : public RemoteControlSet
{
public:
    NavigationControlSet();

    /// @see ISystemFunction::Tick()
    void Tick() override;

    /// Source Owners must host Visitors of IModelItem& for all of the Sources and other Source Owners they own.
    /// @see ISystemFunction::IHost::Host()
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


    // Properties
    HamJet::Types::HJTypes::ControlSetType Type() const override { return HamJet::Types::HJTypes::ControlSetType::Navigation; }

    /// @see RemoteControlSet::UpdateSourceExpiryTimes
    ///
    void UpdateSourceExpiryTimes( bool inControl ) override;

    // Sources
    // These Sources are MANDATORY!
    Source<HamJet::Types::HJTypes::AngleDegrees>& HeadingInput() { return _headingInput; }
    Source<HamJet::Types::HJTypes::VelocityBipolar>& VelocityInput() { return _velocityInput; }
    Source<HamJet::Types::HJTypes::SignalBipolar>& SurgeThrustInput() { return _surgeThrustInput; }
    Source<HamJet::Types::HJTypes::SignalBipolar>& YawThrustInput() { return _yawThrustInput; }

    Source<HamJet::Types::HJTypes::AngularVelocity>& RateOfTurnLimitInput() { return _rateOfTurnLimitInput; }

    Source<HamJet::Types::HJTypes::ControlMode>& ControlModeInput() { return _controlModeInput; }

    // Model
    void SetParentOperatingPosition( OperatingPosition& parent );

    // Source Updaters - Update Sources by processing incoming messages
    // ALL must be 'static' so they are removed if not used!
    // See also 'ThreeAxisControlSet'

    /// Update ControlInput-related Sources by processing ControlInput messages
    /// (expected from XCIUControlInterface Nodes)
    static void UpdateControlInputSources( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                                           AVX3::Node* psourceNode, uint8_t sourceNetwork );

private:
    // Triggers

    /// Indicates, to any handlers, that the Navigation Control Set Input sources have been updated,
    /// or have been 'Ticked'
    ///
    /// @attribute Trigger(NavigationControlInputsUpdated, Function)
    ///
    static void NavigationControlInputsUpdated( NavigationControlSet& controlSet, const SourceEvents& eventFlags );

    // Properties
    // -- No 'private' members --

    // Sources
    AVX3PotentialSourceData _navigationControlInputGroupData;
    GroupedAutoSource<HamJet::Types::HJTypes::AngleDegrees> _headingInput;
    GroupedAutoSource<HamJet::Types::HJTypes::VelocityBipolar> _velocityInput;
    GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> _surgeThrustInput;
    GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> _yawThrustInput;
    GroupedAutoSource<HamJet::Types::HJTypes::AngularVelocity> _rateOfTurnLimitInput;
    GroupedAutoSource<HamJet::Types::HJTypes::ControlMode> _controlModeInput;

    // Model
    // -- Nothing required --
};

}
// namespace HamJet::Models::SystemModels::AVX3
