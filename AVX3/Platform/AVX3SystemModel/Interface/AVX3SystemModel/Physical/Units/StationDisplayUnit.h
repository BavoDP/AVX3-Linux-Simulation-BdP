/// An SDU in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/EngineerHMI.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/DisplayController.h"
#include "AVX3SystemModel/Layout/NotificationIndicator.h"
#include "AVX3SystemModel/Layout/Autopilot.h"
#include "AVX3SystemModel/Layout/VesselIOExpander.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/SupportInterface.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class StationDisplayUnit : public Unit
    {
    public:
        using SDUAPINode = DualNetworkNode<StationDisplayUnit, HamJet::Types::AVX3Types::AppType::SDUAPINode>;
        using SDUDisplayNode = DualNetworkNode<StationDisplayUnit, HamJet::Types::AVX3Types::AppType::SDUDisplayNode>;
        using SDUConsoleNode = SingleNetworkNode<StationDisplayUnit, HamJet::Types::AVX3Types::AppType::SDUConsoleNode>;
        using SDUSupportNode = SupportNode<StationDisplayUnit, HamJet::Types::AVX3Types::AppType::RemoteSupportNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::SDUNodesPerUnit;

        StationDisplayUnit() :
            _consoleNodeA( *this, 0 ),
            _consoleNodeB( *this, 1 ),
            _displayNode( *this, 2 ),
            _apiNode( *this, 3 ),
            _supportNode( *this, 4 ),
            _pdisplayController( nullptr ),
            _poperatorHMI( nullptr ),
            _pengineerHMI( nullptr ),
            _pautopilot( nullptr ),
            _pioExpander( nullptr ),
            _psupportInterface( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::SDU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber );
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const;

        // Nodes
        SDUConsoleNode& ConsoleNodeA() { return _consoleNodeA; }
        SDUConsoleNode& ConsoleNodeB() { return _consoleNodeB; }
        SDUAPINode& APINode() { return _apiNode; }
        SDUDisplayNode& DisplayNode() { return _displayNode; }
        SDUSupportNode& RemoteSupportNode() { return _supportNode; }
        // ...and const overloads of the same
        const SDUConsoleNode& ConsoleNodeA() const { return _consoleNodeA; }
        const SDUConsoleNode& ConsoleNodeB() const { return _consoleNodeB; }
        const SDUAPINode& APINode() const { return _apiNode; }
        const SDUDisplayNode& DisplayNode() const { return _displayNode; }
        const SDUSupportNode& RemoteSupportNode() const { return _supportNode; }

        // Source Owners
        void BindSourceOwner( AVX3::DisplayController& displayController )
        {
            _pdisplayController = &(displayController);
            displayController.Bind( this );
        }
        AVX3::DisplayController* DisplayController() const override { return _pdisplayController; }

        void BindSourceOwner( AVX3::NotificationIndicator& notificationIndicator )
        {
            _pnotificationIndicator = &( notificationIndicator );
            notificationIndicator.Bind( this );
        }
        AVX3::NotificationIndicator* NotificationIndicator() const override { return _pnotificationIndicator; }

        void BindSourceOwner( AVX3::OperatorHMI& operatorHMI )
        {
            _poperatorHMI = &(operatorHMI);
            operatorHMI.Bind( this );
        }
        AVX3::OperatorHMI* OperatorHMI() const override { return _poperatorHMI; }

        void BindSourceOwner( AVX3::EngineerHMI& engineerHMI )
        {
            _pengineerHMI = &( engineerHMI );
            engineerHMI.Bind( this );
        }
        AVX3::EngineerHMI* EngineerHMI() const override { return _pengineerHMI; }

        void BindSourceOwner( AVX3::Autopilot& autopilot )
        {
            _pautopilot = &(autopilot);
            autopilot.Bind( this );
        }
        AVX3::Autopilot* Autopilot() const override { return _pautopilot; }

        void BindSourceOwner( AVX3::VesselIOExpander& ioExpander )
        {
            _pioExpander = &( ioExpander );
            ioExpander.Bind( this );
        }
        AVX3::VesselIOExpander* VesselIOExpander() const override { return _pioExpander; }

        void BindSourceOwner( AVX3::SupportInterface& supportInterface )
        {
            _psupportInterface = &(supportInterface);
            supportInterface.Bind( this );
        }
        AVX3::SupportInterface* SupportInterface() const override { return _psupportInterface; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pnotificationIndicator = nullptr;
            _poperatorHMI = nullptr;
            _pengineerHMI = nullptr;
            _pautopilot = nullptr;
            _pioExpander = nullptr;
            _psupportInterface = nullptr;
        }

        void UnbindLocalFunctions() override
        {
            // Make sure we properly divorce any existing Local Functions so we're free to bind again...
            _pdisplayController = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const;

    private:
        // Nodes
        SDUConsoleNode _consoleNodeA;
        SDUConsoleNode _consoleNodeB;
        SDUDisplayNode _displayNode;
        SDUAPINode _apiNode;
        SDUSupportNode _supportNode;

        // Source Owners
        AVX3::DisplayController* _pdisplayController;
        AVX3::NotificationIndicator* _pnotificationIndicator;
        AVX3::OperatorHMI* _poperatorHMI;
        AVX3::EngineerHMI* _pengineerHMI;
        AVX3::Autopilot* _pautopilot;
        AVX3::VesselIOExpander* _pioExpander;
        AVX3::SupportInterface* _psupportInterface;

    };

}
