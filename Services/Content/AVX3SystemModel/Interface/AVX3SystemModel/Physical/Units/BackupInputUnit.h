/// A BackupInputUnit in the System Model
///
/// @file BackupInputUnit.h
/// @date 16/06/2016
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/BackupControlSet.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class BackupInputUnit : public Unit
    {
    public:
        // Although only really on one Network, selected CAN messages from this Node will
        // be forwarded onto both System Networks - Hence 'DualNetworkNode'.
        using BIUConsoleNode = DualNetworkNode<BackupInputUnit, HamJet::Types::AVX3Types::AppType::BIUConsoleNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::BIUNodesPerUnit;

        BackupInputUnit() :
            _consoleNode( *this, 0 ),
            _pbackupControlSet( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::BIU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        BIUConsoleNode& ConsoleNode() { return _consoleNode; }
        // ...and const overloads of the same
        const BIUConsoleNode& ConsoleNode() const { return _consoleNode; }

        // Source Owners
        void BindSourceOwner( AVX3::BackupControlSet& backupControlSet )
        {
            _pbackupControlSet = &(backupControlSet);
            backupControlSet.Bind( this );
        }
        AVX3::BackupControlSet* BackupControlSet() const override { return _pbackupControlSet; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pbackupControlSet = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const;
        HamJet::Types::HJTypes::PropulsionLineLocation Location() const;

    private:
        // Nodes
        BIUConsoleNode _consoleNode;

        // Source Owners
        AVX3::BackupControlSet* _pbackupControlSet;

    };

}
