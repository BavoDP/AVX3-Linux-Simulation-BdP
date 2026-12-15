/// Propulsion-Line Direct Propulsion Controller Interface.
/// Owns Sources for the DP interface, and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit
/// or Combined Control Unit ) and will be bound to its own DPIU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class PropulsionLine;

    /// Propulsion-Line Direct Propulsion Controller Interface.
    /// Owns Sources for the DP interface, and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit
    /// or Combined Control Unit ) and will be bound to its own DPIU.
    ///
    class DirectPropulsionController : public SystemFunction
    {
    public:
        /// Deleted default constructor - a Priority MUST be provided
        DirectPropulsionController() = delete;
        explicit DirectPropulsionController( HamJet::Types::HJTypes::DirectPropulsionControlPriority controlPriority );

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        const HamJet::Types::HJTypes::DirectPropulsionControlPriority ControlPriority;

        // Sources
        const Source<HamJet::Types::HJTypes::Discrete>& Enable() const { return _enableDP; }
        const Source<HamJet::Types::HJTypes::AngleDegreesBipolar>& AzimuthDemand() const { return _azDemand; }
        const Source<HamJet::Types::HJTypes::PercentageUnipolar>& MagnitudeDemand() const { return _magDemand; }

        const Source<bool>& AvailableOutputIsOn() const { return _availableOutputIsOn; }
        const Source<bool>& ReadyOutputIsOn() const { return _readyOutputIsOn; }
        const Source<bool>& AllowedOutputIsOn() const { return _allowedOutputIsOn; }

        // Model
        void SetParent( PropulsionLine& parent ) { _pparent = &( parent ); }
        PropulsionLine* Parent() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Sources by processing DirectPropulsionControlDemand messages
        /// (expected from DPIUExternalInterface Nodes)
        static void Update( const HamJet::Protocols::AVX3Protocol::DirectPropulsionControlDemand& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update the Source timeout(s).
        /// The rate of Demand messages changes depending on whether or not this DPIO is in control of the vessel.
        ///
        void UpdateTimeouts( bool isInControl );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Direct Propulsion Control Demand sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(DirectPropulsionControlDemandUpdated, Function)
        ///
        static void DirectPropulsionControlDemandUpdated( DirectPropulsionController& owner, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Direct Propulsion Control Output State sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(DirectPropulsionControlOutputStateUpdated, Function)
        ///
        static void DirectPropulsionControlOutputStateUpdated( DirectPropulsionController& owner, const SourceEvents& eventFlags );


        // Properties
        // -- No private properties --

        // Sources
        // These Sources are mandatory - no need to Add them...
        AVX3PotentialSourceData _demandGroupData;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> _enableDP;
        GroupedAutoSource<HamJet::Types::HJTypes::AngleDegreesBipolar> _azDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> _magDemand;

        // These sources need to call the mux-aware Update() so that we can make them follow the Node with the Mux
        AutoSource<bool> _availableOutputIsOn;
        AutoSource<bool> _readyOutputIsOn;
        AutoSource<bool> _allowedOutputIsOn;

        // Model
        PropulsionLine* _pparent;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
