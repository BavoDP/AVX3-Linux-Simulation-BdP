/// An XCIU in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/AssociatedAlarmAckOrSilenceHMI.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ExternalHybridControlInterface.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "SystemModelBase/PropulsionLineMap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class ExternalControlInterfaceUnit : public Unit
    {
    public:
        using XCIUControlInterfaceNode = DualNetworkNode<ExternalControlInterfaceUnit, HamJet::Types::AVX3Types::AppType::XCIUControlInterfaceNode>;
        using XCIUBusGuardianNode = SingleNetworkNode<ExternalControlInterfaceUnit, HamJet::Types::AVX3Types::AppType::XCIUBusGuardianNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::XCIUNodesPerUnit;

        ExternalControlInterfaceUnit() :
            _busGuardianNodeA( *this, 0 ),
            _busGuardianNodeB( *this, 1 ),
            _controlNode( *this, 2 ),
            _poperatorHMI( nullptr ),
            _pthreeAxisControlSet( nullptr ),
            _ptargetedControlSet( nullptr ),
            _pnavigationControlSet( nullptr ),
            _pstandardControlSet( nullptr ),
            _pstandardControlSetReverseInput( nullptr ),
            _pexternalHybridControlInterfaces( nullptr ),
            _passociatedAlarmAckOrSilenceController( nullptr ),
            _pcontrolStation( nullptr )
        {}

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::XCIU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        XCIUBusGuardianNode& BusGuardianNodeA() { return _busGuardianNodeA; }
        XCIUBusGuardianNode& BusGuardianNodeB() { return _busGuardianNodeB; }
        XCIUControlInterfaceNode& ControlInterfaceNode() { return _controlNode; }
        // ...and const overloads of the same
        const XCIUBusGuardianNode& BusGuardianNodeA() const { return _busGuardianNodeA; }
        const XCIUBusGuardianNode& BusGuardianNodeB() const { return _busGuardianNodeB; }
        const XCIUControlInterfaceNode& ControlInterfaceNode() const { return _controlNode; }

        // System Functions
        void BindSourceOwner( AVX3::OperatorHMI& operatorHMI )
        {
            _poperatorHMI = &( operatorHMI );
            operatorHMI.Bind( this );
        }
        AVX3::OperatorHMI* OperatorHMI() const override { return _poperatorHMI; }

        void BindSourceOwner( AVX3::ThreeAxisControlSet& controlSet )
        {
            _pthreeAxisControlSet = &( controlSet );
            controlSet.Bind( this );
        }
        AVX3::ThreeAxisControlSet* ThreeAxisControlSet() const override { return _pthreeAxisControlSet; }

        void BindSourceOwner( AVX3::TargetedControlSet& controlSet )
        {
            _ptargetedControlSet = &( controlSet );
            controlSet.Bind( this );
        }
        AVX3::TargetedControlSet* TargetedControlSet() const override { return _ptargetedControlSet; }

        void BindSourceOwner( AVX3::NavigationControlSet& controlSet )
        {
            _pnavigationControlSet = &( controlSet );
            controlSet.Bind( this );
        }
        AVX3::NavigationControlSet* NavigationControlSet() const override { return _pnavigationControlSet; }

        void BindSourceOwner( AVX3::StandardControlSet& controlSet )
        {
            _pstandardControlSet = &( controlSet );
            controlSet.Bind( this );
        }
        AVX3::StandardControlSet* StandardControlSet() const override { return _pstandardControlSet; }

        void BindReverseSourceOwner( AVX3::DualInput& reverseInput )
        {
            if ( reverseInput.Configuration() == DualInput::UnitConfiguration::Reverse )
            {
                _pstandardControlSetReverseInput = &( reverseInput );
                reverseInput.Bind( this );
            }
        }
        AVX3::DualInput* DualInput() const override { return _pstandardControlSetReverseInput; }

        void BindThrottleSourceOwner( AVX3::DualInput& throttleInput )
        {
            if ( throttleInput.Configuration() == DualInput::UnitConfiguration::Throttle )
            {
                // We can't bind this Unit to the Dual Input as we can only be bound to ONE of those.
                // But we can still bind the Dual Input to this Unit just in case anyone ever asks... (no-one currently does - I checked)...
                throttleInput.Bind( this );
            }
        }
        // There is no virtual 'Getter' for the Throttle Input - use `StandardControlSet::GetDualInput( DualInput::UnitConfiguration::Throttle )`

        void BindSourceOwner( AVX3::ExternalHybridControlInterface& systemFunction, HamJet::Types::HJTypes::PropulsionLineLocation location );
        AVX3::ExternalHybridControlInterface* ExternalHybridControlInterface( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;

        void BindAssociatedHMI( AVX3::OperatorHMI& associatedHMI )
        {
            _associatedOperatorHMIs.Add( associatedHMI );
            associatedHMI.Bind( this );
        }
        AVX3::OperatorHMI* AssociatedHMI( HamJet::Types::HJTypes::AreaIndex area,
                                          HamJet::Types::HJTypes::ControlStationIndex controlStation,
                                          HamJet::Types::HJTypes::OperatingPositionIndex operatingPosition ) const override;

        void BindSourceOwner( AVX3::AssociatedAlarmAckOrSilenceHMI& alarmAckOrSilenceController )
        {
            _passociatedAlarmAckOrSilenceController = &( alarmAckOrSilenceController );
            alarmAckOrSilenceController.Bind( this );
        }
        AVX3::AssociatedAlarmAckOrSilenceHMI* AssociatedAlarmAckOrSilenceHMI() const override { return _passociatedAlarmAckOrSilenceController; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _poperatorHMI = nullptr;
            _pthreeAxisControlSet = nullptr;
            _ptargetedControlSet = nullptr;
            _pnavigationControlSet = nullptr;
            _pstandardControlSet = nullptr;
            _pstandardControlSetReverseInput = nullptr;
            _pexternalHybridControlInterfaces.SetAll( nullptr );
            _associatedOperatorHMIs.Clear();
            _passociatedAlarmAckOrSilenceController = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const { return _pcontrolStation; }
        void SetControlStation( HamJet::Models::SystemModels::AVX3::ControlStation& controlStation ) { _pcontrolStation = &( controlStation ); }

    private:
        // Nodes
        XCIUBusGuardianNode _busGuardianNodeA;
        XCIUBusGuardianNode _busGuardianNodeB;
        XCIUControlInterfaceNode _controlNode;

        // Source Owners
        AVX3::OperatorHMI* _poperatorHMI;
        AVX3::ThreeAxisControlSet* _pthreeAxisControlSet;
        AVX3::TargetedControlSet* _ptargetedControlSet;
        AVX3::NavigationControlSet* _pnavigationControlSet;
        AVX3::StandardControlSet* _pstandardControlSet;
        AVX3::DualInput* _pstandardControlSetReverseInput;

        HamJet::Models::System::PropulsionLineSpecific<AVX3::ExternalHybridControlInterface*> _pexternalHybridControlInterfaces;

        // "Associated" Operator HMIs - these are BOUND to XCIUs, but LINKED to Control Stations
        HamJet::RTE::Collections::ReferenceVector<AVX3::OperatorHMI, SystemConstraints::MaximumControlStations> _associatedOperatorHMIs;

        AVX3::AssociatedAlarmAckOrSilenceHMI* _passociatedAlarmAckOrSilenceController;

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* _pcontrolStation;

    };

}
