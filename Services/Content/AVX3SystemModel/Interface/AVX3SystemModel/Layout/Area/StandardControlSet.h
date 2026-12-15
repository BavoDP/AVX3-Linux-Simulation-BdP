/// A Standard Control Set in the System Model.
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating
/// Position.
/// Owns a Source for Steering input; and is bound to a HWU/HJU/HTU/SJU/etc.
/// Also owns 2 Dual-Inputs for Reverse and Throttle input (which may come from a "Combined"
/// Dual-Input) and provides access to these Sources as if they were part of this class.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Layout/Area/RemoteControlSet.h"
#include "AVX3SystemModel/Layout/Area/DualInput.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;

    /// A Standard Control Set in the System Model.
    /// Implements a specific type of Remote Control Set - and is therefore linked to an Operating
    /// Position.
    /// Owns a Source for Steering input; and is bound to a HWU, HJU or HTU.
    /// Also owns 2 Dual-Inputs for Reverse and Throttle input (which may come from a "Combined"
    /// Dual-Input) and provides access to these Sources as if they were part of this class.
    ///
    class StandardControlSet : public RemoteControlSet
    {
    public:
        StandardControlSet();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        HamJet::Types::HJTypes::ControlSetType Type() const override { return HamJet::Types::HJTypes::ControlSetType::Standard; }

        /// @see RemoteControlSet::UpdateSourceExpiryTimes
        ///
        void UpdateSourceExpiryTimes( bool inControl ) override;

        // Sources
        // These Sources are ALL MANDATORY!
        Source<HamJet::Types::HJTypes::SignalBipolar>& SteeringInput() { return _steeringInput; }

        HamJet::Types::HJTypes::MixedLeverOrientation MixedLeverOrientation() const;
        bool HasMixedLevers() const { return ( MixedLeverOrientation() != HamJet::Types::HJTypes::MixedLeverOrientation::NotFitted ); }

        DualInput* GetDualInput( DualInput::UnitConfiguration type ) const;
        DualInput* GetDualInput( uint32_t instance ) const;
        DualInput* GetDualInput( DualInput::UnitConfiguration type, HamJet::Types::AVX3Types::DesignReference reference ) const;

        // This Source function MAY return 'nullptr' if there is no matching Throttle/Reverse Lever in this Control Set!
        InputTargetedSignalBipolarSource* Input( HamJet::Types::HJTypes::InputTarget target,
                                                 HamJet::Types::HJTypes::ControlSurface surface );

        bool HasFunctionalThrottleInput( HamJet::Types::HJTypes::InputTarget target );

        // It is possible during binding that users will see a Standard Control Set that hasn't yet been configured with any Dual Inputs.
        // In this state it is invalid to access any of the DualInputs, or check whether they are Combined.
        bool HasDualInputs() const;

        bool ReverseAndThrottleInputsAreCombined() const;

        void AddDualInput( HamJet::RTE::Memory::Heap& sourceOwnerHeap,
                           HamJet::Types::AVX3Types::DesignReference dualInputReference,
                           HamJet::Types::HJTypes::ControlSurface( &controlSurfaces )[DualInput::MaxInputs],
                           HamJet::Types::HJTypes::InputTarget( &targets )[DualInput::MaxInputs] );

        void AddSharedDualInput( DualInput& dualInput );

        // Model
        void SetParentOperatingPosition( OperatingPosition& parent );

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update ControlInput-related Sources by processing ControlInput messages
        /// (expected from CIUConsole Nodes [HWU, HJU, HTU, and DLU])
        static void UpdateControlInputSources( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that a Standard Control Set Dual Input source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(StandardControlDualInputUpdated, Function)
        ///
        static void StandardControlDualInputUpdated( DualInput& dualInput, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Standard Control Set Steering source has been updated,
        /// or has been 'Ticked'.
        ///
        /// @attribute Trigger(StandardControlSteeringInputUpdated, Function)
        ///
        static void StandardControlSteeringInputUpdated( StandardControlSet& controlSet, const SourceEvents& eventFlags );


        // Properties
        // -- No 'private' members --

        // Sources
        // This Source is MANDATORY!
        AutoSource<HamJet::Types::HJTypes::SignalBipolar> _steeringInput;

        static constexpr uint_fast8_t _MaxDualLeversInControlSet = 2;
        DualInput* _pdualInput[_MaxDualLeversInControlSet] = { nullptr, nullptr };
    };

}
// namespace HamJet::Models::SystemModels::AVX3