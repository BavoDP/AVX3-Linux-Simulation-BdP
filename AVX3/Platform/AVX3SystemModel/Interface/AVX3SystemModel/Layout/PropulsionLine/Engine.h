/// Engine.
/// Owns Sources for Engine interface; and is linked to a PropulsionLine -
/// which is bound to a PCU or CCU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/Source.h"
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class PropulsionLine;

    /// Engine.
    /// Owns Sources for Engine interface, and is linked to a PropulsionLine -
    /// which is bound to a PCU.
    ///
    class Engine : public ChildSystemFunction<PropulsionLine>
    {
    public:
        Engine();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of ISource& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None ---

        // Sources
        const Source<bool>& InLocal() const { return _inLocal; }
        // Non-const version for unit test purpose
        Source<bool>& InLocal() { return _inLocal; }
        const Source<HamJet::Types::HJTypes::Discrete>& State() const { return _state; }
        const Source<bool>& StartIsAllowed() const { return _startIsAllowed; }
        const Source<HamJet::Types::HJTypes::RPM>& RPM() const { return _rpm; }

        // Source Updaters - Update Sources by processing incoming messages
        // Non-static: these are called via the owning Propulsion-Line's static Update functions, not by the Application's
        // Source Manager.

        /// Update EngineStatus Sources by processing PropulsionLineStatus messages
        /// (expected from PCUPropulsionLine Nodes)
        void UpdateEngineStatus( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                 uint8_t sourceNetwork, bool pullTrigger );

        /// Update the RPM source by processing PropulsionIndicationFeedback messages
        /// (expected from PCUPropulsionLine Nodes)
        void UpdateEngineSpeed( const HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback& message,
                                uint8_t sourceNetwork, bool pullTrigger );

    private:
        /// Indicates, to any handlers, that the Engine Status sources have been updated,
        /// or have been 'Ticked'.
        ///
        /// @attribute Trigger(EngineStatusUpdated, Function)
        ///
        static void EngineStatusUpdated( Engine& engine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Engine Speed source have been updated,
        /// or have been 'Ticked'.
        ///
        /// @attribute Trigger(EngineSpeedUpdated, Function)
        ///
        static void EngineSpeedUpdated( Engine& engine, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Sources
        AutoSource<bool> _inLocal;
        AutoSource<HamJet::Types::HJTypes::Discrete> _state;
        AutoSource<bool> _startIsAllowed;
        AutoSource<HamJet::Types::HJTypes::RPM> _rpm;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
