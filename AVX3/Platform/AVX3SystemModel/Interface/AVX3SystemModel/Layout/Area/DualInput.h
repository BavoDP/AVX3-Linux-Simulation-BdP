/// A Dual-Input in the System Model - Part of a Standard Control Set.
/// Owns Sources for inputs for two Input Targets (e.g. Port and Starboard); and is bound to a DLU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class StandardControlSet;

    using InputTargetedSignalBipolarSource = Source<HamJet::Types::HJTypes::SignalBipolar, HamJet::Types::HJTypes::InputTarget>;
    using InputTargetedSignalBipolarAutoSource = InputTargetedAutoSource<HamJet::Types::HJTypes::SignalBipolar>;

    /// A Dual-Input in the System Model - Part of a Standard Control Set.
    /// Owns Sources for inputs for two Input Targets (e.g. Port and Starboard); and is bound to a DLU.
    ///
    class DualInput : public SystemFunction
    {
    public:

        enum class UnitConfiguration : uint8_t
        {
            Reverse,
            Throttle,
            Combined,
            Mixed,
            Invalid
        };

        DualInput( StandardControlSet& parent, UnitConfiguration config );

        /// Add a new parent StandardControlSet.
        /// Will not add and will silently fail if this would go over the allowed number of MaximumSharedDualInputParents.
        /// It will not TRACE_ASSERT as it is expected that this will be due to bad binding data, in which case it is better
        /// to allow a rebinding than force a bootloop.
        ///
        void AddSecondaryParent( StandardControlSet& parent );

        /// DO NOT USE - just here to satisfy the interface.
        /// Use Tick( SourceEvents eventFlags ) instead...
        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of ISource& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        /// Alternative Tick() that allows the Parent caller to get the resulting SourceStatus.
        /// It is then up to the caller to call the appropriate Trigger function...
        ///
        void Tick( SourceEvents& eventFlags );


        // Properties
        UnitConfiguration Configuration() const { return _configuration; }

        /// Whenever a RemoteControlSet becomes in-control (or not) the rates at which messages are sent change,
        /// and therefore the required Expiry times for the sources need to be updated.
        ///
        void SetSourceExpiryTimes( uint16_t timeout, uint16_t overtime );

        // Sources
        // These Sources are MANDATORY! BUT this function MAY return 'nullptr' if 'instance' is invalid!
        InputTargetedSignalBipolarSource* Input( uint32_t instance );
        HamJet::Types::HJTypes::ControlSurface InputSurface( uint32_t instance ) const;
        void AssignInput( uint32_t instance,
                          HamJet::Types::HJTypes::InputTarget target,
                          HamJet::Types::HJTypes::ControlSurface surface );

        static const uint32_t MaxInputs = 2;

        // Model
        const StandardControlSet* Parent( uint32_t index ) const;
        // While a Dual Input may belong to multiple StandardControlSets within the same Operating Position,
        // it will only ever have one Primary Parent.
        const StandardControlSet& PrimaryParent() const;
        uint32_t ParentCount() const { return _parentCount; }

        /// Get whether any of its Parent StandardControlSets is the one that's In Control
        ///
        bool AnyParentIsInControl() const;

        /// Get a pointer to the In Control Parent.
        StandardControlSet* InControlParent();

        // Message Handlers
        /// Update ControlInput-related Sources by processing ControlInput messages
        /// (expected from CIUConsole Nodes [HWU, HJU, HTU, and DLU])
        /// NOTE: This is actually called by the parent StandardControlSet::UpdateControlInputSources() function
        void UpdateControlInputSources( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                                        uint8_t sourceNetwork, SourceEvents& eventFlags );

    private:
        struct InputSource
        {
            explicit InputSource( UnitConfiguration config )
                : Source( GetDiagnosticCode( config ) ) {}

            InputTargetedSignalBipolarAutoSource Source;
            HamJet::Types::HJTypes::ControlSurface Controlsurface;

            HamJet::Types::AVX3Types::DiagnosticCode GetDiagnosticCode( UnitConfiguration config ) const;
        };

        // Triggers
        // -- None - Parent StandardControlSet class is responsible for calling these --

        // Properties
        UnitConfiguration _configuration;

        // Sources
        // These Sources are MANDATORY!
        InputSource _input[MaxInputs];

        // Model
        // A DualInput belongs to a StandardControlSet, and may also be shared with any number of the other StandardControlSets in the same
        // OperatingPosition
        uint8_t _parentCount;
        StandardControlSet* _parents[SystemConstraints::MaximumSharedDualInputParents];

    };
}