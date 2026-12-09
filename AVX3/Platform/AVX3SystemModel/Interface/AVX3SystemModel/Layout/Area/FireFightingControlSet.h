/// A Fire-Fighting (JETfighter) Control Set in the System Model.
/// Owns Sources for JETfighter control; and is bound to a FFCU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class ControlStation;


    /// A Fire-Fighting (JETfighter) Control Set in the System Model.
    /// Owns Sources for JETfighter control; and is bound to a FFCU.
    class FireFightingControlSet : public SystemFunction
    {
    public:
        FireFightingControlSet();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        const Source<HamJet::Types::HJTypes::ButtonState>& OnOffInput() const { return _onOff; }
        const Source<HamJet::Types::HJTypes::ButtonState>& ThrottleIdleInput() const { return _throttleIdle; }
        const Source<HamJet::Types::HJTypes::SignalBipolar>& ThrottleInput() const { return _throttle; }

        // Model
        void SetTargetPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation target ) { _target = target; }
        HamJet::Types::HJTypes::PropulsionLineLocation TargetPropulsionLine() const { return _target; }
        void SetParentControlStation( ControlStation& parent );
        ControlStation* ParentControlStation() const { return _pparent; }

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Sources by processing SecondaryControlInput messages
        ///
        static void Update( const HamJet::Protocols::AVX3Protocol::SecondaryControlInput& message,
                            const AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update the timeout on FiFiInput sources.
        /// The rate of SecondaryControlInput message can change.
        ///
        void UpdateFiFiInputSourcesTimeout( bool fifiControlSetIsActive );

    private:
        // Triggers

        /// @attribute Trigger(FiFiButtonInputUpdated, Function)
        ///
        static void FiFiButtonInputUpdated( FireFightingControlSet& fifiControlSet, const SourceEvents& eventFlags );

        /// @attribute Trigger(FiFiThrottleInputUpdated, Function)
        ///
        static void FiFiThrottleInputUpdated( FireFightingControlSet& fifiControlSet, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Model
        HamJet::Types::HJTypes::PropulsionLineLocation _target;
        ControlStation* _pparent;

        // Sources
        AVX3PotentialSourceData _fifiInputGroupData;
        // ALL Sources are MANDATORY!
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _onOff;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> _throttleIdle;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> _throttle;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
