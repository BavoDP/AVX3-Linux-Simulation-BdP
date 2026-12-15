/// A ControlInputUnit in the System Model
/// Note that this is an abstract class as it doesn't implement Type()
/// It is intended for HelmWheelUnit, HelmJoystickUnit, and DualLeverUnit to inherit from this
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class ControlInputUnit : public Unit
    {
    public:
        using CIUConsoleNode = SingleNetworkNode<ControlInputUnit, HamJet::Types::AVX3Types::AppType::CIUConsoleNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::CIUNodesPerUnit;

        ControlInputUnit() :
            _consoleNodeA( *this, 0 ),
            _consoleNodeB( *this, 1 )
        { }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override
        {
            switch ( (uint8_t)nodeNumber )
            {
            case 0:
                return &_consoleNodeA;
            case 1:
                return &_consoleNodeB;
            }
            return nullptr;
        }

        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override
        {
            switch ( ( uint8_t )nodeNumber )
            {
            case 0:
                return &_consoleNodeA;
            case 1:
                return &_consoleNodeB;
            }
            return nullptr;
        }

        // Nodes
        CIUConsoleNode& ConsoleNodeA() { return _consoleNodeA; }
        CIUConsoleNode& ConsoleNodeB() { return _consoleNodeB; }
        // ...and const overloads of the same
        const CIUConsoleNode& ConsoleNodeA() const { return _consoleNodeA; }
        const CIUConsoleNode& ConsoleNodeB() const { return _consoleNodeB; }


        // Source Owners
        // NONE at this level - inheriting classes provide Source Owners

        // Context
        // MUST be implemented by inheriting classes
        virtual HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const = 0;

    protected:
        // Nodes
        CIUConsoleNode _consoleNodeA;
        CIUConsoleNode _consoleNodeB;

        // Source Owners
        // NONE at this level - inheriting classes provide Source Owners

    };

}
