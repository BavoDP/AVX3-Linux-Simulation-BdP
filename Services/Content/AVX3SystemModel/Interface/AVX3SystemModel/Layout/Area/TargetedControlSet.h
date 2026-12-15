/// A "Targeted" Control Set in the System Model.
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
/// Owns individual Sources for Steering / Reverse / Throttle inputs for each individual Propulsion-Line; and is bound to a XCIU.
///
/// NOTE that only the first added ( '0'th ) Item controls the Take Control Button.
/// This is to avoid any synchronisation problems when handling button states in multiple messages.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Layout/Area/RemoteControlSet.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Collections/Vector.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;

    using LocationTargetedSignalBipolarSource = Source<HamJet::Types::HJTypes::SignalBipolar, HamJet::Types::HJTypes::PropulsionLineLocation>;
    using LocationTargetedSignalBipolarAutoSource = LocationTargetedAutoSource<HamJet::Types::HJTypes::ButtonState>;

    /// Collection of a full set of Targeted Control-Set InputSources
    /// Grouped together so they can be added as a group
    struct TargetedControlSetInputs
    {
    public:
        TargetedControlSetInputs( AVX3PotentialSourceData& commonData, HamJet::Types::HJTypes::PropulsionLineLocation target );

        const HamJet::Types::HJTypes::PropulsionLineLocation Target;

        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> Steering;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> Reverse;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> Throttle;
    };


    /// A "Targeted" Control Set in the System Model.
    /// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
    /// Owns individual Sources for Steering / Reverse / Throttle inputs for each individual Propulsion-Line; and is bound to a XCIU.
    ///
    /// NOTE that only the first added ( '0'th ) Item controls the Take Control Button.
    /// This is to avoid any synchronisation problems when handling button states in multiple messages.
    ///
    class TargetedControlSet : public RemoteControlSet
    {
    public:
        TargetedControlSet();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        HamJet::Types::HJTypes::ControlSetType Type() const override { return HamJet::Types::HJTypes::ControlSetType::Targeted; }

        /// @see RemoteControlSet::UpdateSourceExpiryTimes
        ///
        void UpdateSourceExpiryTimes( bool inControl ) override;

        // Sources
        // These Source functions MAY return 'nullptr' if 'location' is invalid OR for a non-existent Propulsion-Line
        Source<HamJet::Types::HJTypes::SignalBipolar>* SteeringInput( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::SignalBipolar>* SteeringInput( uint_fast8_t instance );
        Source<HamJet::Types::HJTypes::SignalBipolar>* ReverseInput( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::SignalBipolar>* ThrottleInput( HamJet::Types::HJTypes::PropulsionLineLocation location );
        TargetedControlSetInputs* Input( HamJet::Types::HJTypes::PropulsionLineLocation location );

        // NOTE that TargetedControlSet does NOT provide HasFunctionalThrottleInput() like other Control Set types.
        // It is only used by RemoteActionMonitor::DynamicThrottleShutdownIsPresent() for alignment Screen when in Throttle Shutdown - so is
        // pointless for External Control Sets.
        // HOWEVER, this may change if we ever have some kind of 'physical' TargetedControlSet...

        void AddTargetedControlInputs( HamJet::RTE::Memory::Heap& sourceHeap, HamJet::Types::HJTypes::PropulsionLineLocation target );
        static const uint32_t SizeOfTargetedControlInputSources = sizeof( TargetedControlSetInputs );

        using TargetedInputsVector = HamJet::RTE::Collections::ReferenceVector<TargetedControlSetInputs, SystemConstraints::MaximumPropulsionLines>;
        TargetedInputsVector& Inputs() { return _inputs; }
        const TargetedInputsVector& Inputs() const { return _inputs; }


        // Model
        void SetParentOperatingPosition( OperatingPosition& parent );

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update ControlInput-related Sources by processing ControlInput messages
        /// (expected from XCIUControlInterface Nodes)
        static void UpdateControlInputSources( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that ONE SET of the Targeted Control Set S/R/T sources has been updated, or has been 'Ticked'.
        ///
        /// @attribute Trigger(TargetedControlInputsUpdated, Function)
        static void TargetedControlInputsUpdated( TargetedControlSet& controlSet, const SourceEvents& eventFlags );


        // Properties
        // -- No 'private' members --

        // Sources
        AVX3PotentialSourceData _inputGroupData[SystemConstraints::MaximumPropulsionLines];

        TargetedInputsVector _inputs;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
