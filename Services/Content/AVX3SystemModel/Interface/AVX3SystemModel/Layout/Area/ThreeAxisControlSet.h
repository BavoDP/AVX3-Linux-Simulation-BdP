/// A Three Axis Control Set in the System Model.
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
/// Owns Sources for 3-Axis Control; and is bound to a MBU/(S)MJU/HRIU/ etc. OR an XCIU.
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


    /// Collection of Three-Axis Control Set Button related Sources
    /// Grouped together so they can be added or left out as a group
    struct ThreeAxisButtonInputs
    {
        ThreeAxisButtonInputs( AVX3PotentialSourceData& commonData );

        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> HoldInput;
        // PENDING:(WLF:) Do these belong in a separate SourceOwner??? A 'GainAdjusting' Control Set???
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> GainDecrementInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> GainIncrementInput;
        // PENDING: These sources are expected to be moved to AdvancedControlInterface.
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> VirtualAnchorInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> StationKeepingInput;
    };


    /// A Three Axis Control Set in the System Model.
    /// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
    /// Owns Sources for 3-Axis Control; and is bound to a MBU/(S)MJU/HRIU/ etc. OR an XCIU.
    ///
    class ThreeAxisControlSet : public RemoteControlSet
    {
    public:
        ThreeAxisControlSet();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        HamJet::Types::HJTypes::ControlSetType Type() const override { return HamJet::Types::HJTypes::ControlSetType::ThreeAxis; }

        /// @see RemoteControlSet::UpdateSourceExpiryTimes
        ///
        void UpdateSourceExpiryTimes( bool inControl ) override;

        // Sources
        // These Sources are MANDATORY!
        Source<HamJet::Types::HJTypes::SignalBipolar>& SurgeInput() { return _surgeInput; }
        Source<HamJet::Types::HJTypes::SignalBipolar>& SwayInput() { return _swayInput; }
        Source<HamJet::Types::HJTypes::SignalBipolar>& YawInput() { return _yawInput; }

        // NOTE that there is no 'Updated' Trigger for any Station Override Sources. They are expected to only be read on-demand as-required.
        Source<HamJet::Types::HJTypes::PercentageShort>& ThreeAxisGainOverride() { return _threeAxisGainOverride; }

        // These Sources are optional...
        Source<HamJet::Types::HJTypes::ButtonState>& HoldInput();
        // PENDING:(WLF:) Do these belong in a separate SourceOwner??? A 'GainAdjusting' Control Set???
        Source<HamJet::Types::HJTypes::ButtonState>& GainDecrementInput();
        Source<HamJet::Types::HJTypes::ButtonState>& GainIncrementInput();
        // PENDING: These sources are expected to be moved to AdvancedControlInterface.
        Source<HamJet::Types::HJTypes::ButtonState>& VirtualAnchorInput();
        Source<HamJet::Types::HJTypes::ButtonState>& StationKeepingInput();
        void AddThreeAxisButtonInputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfThreeAxisButtonInputSources = sizeof( ThreeAxisButtonInputs );

        void AddAllOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAllOptionalSources = SizeOfThreeAxisButtonInputSources;

        // Model
        void SetParentOperatingPosition( OperatingPosition& parent );

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update ThreeAxisButtonInput-related Sources by processing RemoteButtonInput messages
        /// (expected from MBUConsole and MJUConsole and XCIUControlInterface Nodes)
        static void UpdateThreeAxisButtonInputs( const HamJet::Protocols::AVX3Protocol::RemoteButtonInput& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update ControlInput-related Sources by processing ControlInput messages
        /// (expected from MBUConsole and MJUConsole Nodes)
        static void UpdateControlInputSources( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update StationOverride Sources by processing StationOverride messages
        /// (expected from XCIUControlInterface Nodes)
        /// NOTE that there is no 'Updated' Trigger for any Station Override Sources. They are expected to only be read on-demand as-required.
        static void UpdateStationOverrides( const HamJet::Protocols::AVX3Protocol::StationOverrides& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Three Axis Control Set Button sources have been updated,
        /// or have been 'Ticked'
        /// NOTE that this INCLUDES Advanced Control Buttons, but EXCLUDES the 'Take Control' Button - that is handled by the base RemoteControlSet
        ///
        /// @attribute Trigger(ThreeAxisButtonInputsUpdated, Function)
        ///
        static void ThreeAxisButtonInputsUpdated( ThreeAxisControlSet& controlSet, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Three Axis Control Set Input sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(ThreeAxisControlInputsUpdated, Function)
        ///
        static void ThreeAxisControlInputsUpdated( ThreeAxisControlSet& controlSet, const SourceEvents& eventFlags );

        // NOTE that there is no 'Updated' Trigger for any Station Override Sources. They are expected to only be read on-demand as-required.

        // Properties
        // -- No 'private' members --

        // Sources
        AVX3PotentialSourceData _controlInputGroupData;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> _surgeInput;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> _swayInput;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> _yawInput;

        AutoSource<HamJet::Types::HJTypes::PercentageShort> _threeAxisGainOverride;

        AVX3PotentialSourceData _buttonInputGroupData;
        ThreeAxisButtonInputs* _pthreeAxisButtonInputs;

        // Model
        // -- Nothing required --
    };

}
// namespace HamJet::Models::SystemModels::AVX3
