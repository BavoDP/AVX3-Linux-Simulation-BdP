/// LocalDemandController.
/// Owns Sources for Local Demand Control; and is linked to a PropulsionLine (which is bound to a
/// PCU) BUT is bound to its own LCU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class PropulsionLine;


    /// LocalDemandController
    /// Owns Sources for Local Demand Control, and is linked to a PropulsionLine (which is bound to a
    /// PCU) BUT is bound to its own LCU.
    ///
    class LocalDemandController : public SystemFunction
    {
    public:
        LocalDemandController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        /// Whenever a LocalDemandController starts or stops being in control (when the PropulsionLine Mode is Local)
        /// the rates at which messages are sent change, and therefore the required Expiry times for
        /// the sources need to be updated...
        ///
        void SetIsInControl( bool inControl );

        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them
        Source<HamJet::Types::HJTypes::IncDec>& LocalSteeringIncDecDemand() { return _localSteeringIncDecDemand; }
        Source<HamJet::Types::HJTypes::IncDec>& LocalReverseIncDecDemand() { return _localReverseIncDecDemand; }
        Source<HamJet::Types::HJTypes::IncDec>& LocalThrottleIncDecDemand() { return _localThrottleIncDecDemand; }
        Source<HamJet::Types::HJTypes::Discrete>& LocalThrottleIncrementDemand() { return _localThrottleIncrementDemand; }
        Source<HamJet::Types::HJTypes::Discrete>& LocalThrottleDecrementDemand() { return _localThrottleDecrementDemand; }
        Source<HamJet::Types::HJTypes::GearboxState>& LocalGearboxDemand() { return _localGearboxDemand; }

        Source<bool>& RequestingLocal() { return _requestingLocal; }

        // Model
        void SetParent( PropulsionLine& parent ) { _pparent = &(parent); }
        PropulsionLine* Parent() const { return _pparent; }

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update LocalPropulsionDemand Sources by processing LocalPropulsionDemand messages
        /// (expected from LCULocalControl Nodes)
        static void UpdateLocalPropulsionDemand( const HamJet::Protocols::AVX3Protocol::LocalPropulsionDemand& message,
                                                 AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Local Propulsion Demand sources has been updated,
        /// or has been 'Ticked'.
        ///
        /// @attribute Trigger(LocalPropulsionDemandUpdated, Function)
        ///
        static void LocalPropulsionDemandUpdated( LocalDemandController& localDemandController, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _localPropulsionDemandGroupData;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> _localSteeringIncDecDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> _localReverseIncDecDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> _localThrottleIncDecDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> _localThrottleIncrementDemand;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> _localThrottleDecrementDemand;
        GroupedAutoSource<bool> _requestingLocal;
        GroupedAutoSource<HamJet::Types::HJTypes::GearboxState> _localGearboxDemand;

        // Model
        PropulsionLine* _pparent;

    };

}
