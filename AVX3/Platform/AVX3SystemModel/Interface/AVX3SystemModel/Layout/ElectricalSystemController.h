/// Electrical System Control.
/// Owns Sources for an Electrical System Controller; and is linked to EITHER a Remote Controller OR a Propulsion-Line.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"
#include "HJNetworkComms/NetworkPort.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class SystemModel;
    class RemoteController;
    class PropulsionLine;

    struct ElectricalSystemDemandSources
    {
        explicit ElectricalSystemDemandSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> ShoreChargingInletLockIsAllowed;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> BatteryDischargeIsAllowed;
        GroupedAutoSource<HamJet::Types::AVX3Types::GensetContributionStrategy> GensetContribution;
    };

    struct ElectricalSystemOperationSources
    {
        explicit ElectricalSystemOperationSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::AVX3Types::ElectricalSystemOperation> Operation;
        GroupedAutoSource<HamJet::Types::HJTypes::ElectricalSystemComponent> Component;
        GroupedAutoSource<HamJet::Types::HJTypes::ElectricalSystemScope> Scope;
        GroupedAutoSource<HamJet::Types::HJTypes::InstanceLonger> Instance;
        GroupedAutoSource<HamJet::Types::HJTypes::SystemInstance> SystemInstance;
        GroupedAutoSource<HamJet::Types::HJTypes::SubSystemInstance> SubSystemInstance;
    };

    /// Electrical System Control.
    /// Owns Sources for an Electrical System Controller; and is linked to EITHER a Remote Controller OR a Propulsion-Line.
    ///
    class ElectricalSystemController : public ISystemFunction
    {
    public:
        ElectricalSystemController();

        /// @see ISystemFunction::BoundUnit()
        const Unit* BoundUnit() const override;

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        // Properties
        // -- None --

        // Sources
        const Source<bool>& ShoreChargingInletLockIsAllowed() const;
        const Source<HamJet::Types::HJTypes::Discrete>& BatteryDischargeIsAllowed() const;
        const Source<HamJet::Types::AVX3Types::GensetContributionStrategy>& GensetContributionDemand() const;

        // Operation Demands come as pulses of identification data and an Operation to perform:
        const Source<HamJet::Types::AVX3Types::ElectricalSystemOperation>& Operation() const;
        const Source<HamJet::Types::HJTypes::ElectricalSystemComponent>& OperationComponent() const;
        const Source<HamJet::Types::HJTypes::ElectricalSystemScope>& OperationScope() const;
        const Source<HamJet::Types::HJTypes::InstanceLonger>& OperationInstance() const;
        const Source<HamJet::Types::HJTypes::SystemInstance>& OperationSystemInstance() const;
        const Source<HamJet::Types::HJTypes::SubSystemInstance>& OperationSubSystemInstance() const;

        // Model
        // One or the other:
        void SetParent( RemoteController& parent )
        {
            _pparentRemoteController = &( parent );
            _pparentPropulsionLine = nullptr;
        }

        void SetParent( PropulsionLine& parent )
        {
            _pparentPropulsionLine = &( parent );
            _pparentRemoteController = nullptr;
        }

        RemoteController* ParentRemoteController() const { return _pparentRemoteController; }
        PropulsionLine* ParentPropulsionLine() const { return _pparentPropulsionLine; }

        // Linked Source Owners
        // -- None --

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Electrical System Demand related Sources by processing RemoteElectricalSystemDemand messages
        /// (expected from Vessel Control OR Propulsion Control Nodes)
        static void UpdateElectricalSystemDemandSources( const HamJet::Protocols::AVX3Protocol::RemoteElectricalSystemDemand& message,
                                                         AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update Electrical System Operation related Sources by processing ElectricalSystemOperation messages
        /// (expected from Vessel Control OR Propulsion Control Nodes)
        static void UpdateElectricalSystemOperationSources( const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation& message,
                                                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Electrical System Demand sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(ElectricalSystemDemandUpdated, Function)
        ///
        static void ElectricalSystemDemandUpdated( ElectricalSystemController& electricalSystemController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Electrical System Operation sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(ElectricalSystemOperationUpdated, Function)
        ///
        static void ElectricalSystemOperationUpdated( ElectricalSystemController& electricalSystemController, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _electricalSystemDemandGroupData;
        ElectricalSystemDemandSources _electricalSystemDemandSources;

        AVX3PotentialSourceData _electricalSystemOperationGroupData;
        ElectricalSystemOperationSources _electricalSystemOperationSources;

        // Model
        RemoteController* _pparentRemoteController;
        PropulsionLine* _pparentPropulsionLine;

        // Linked Source Owners
        // -- None --
    };
}

