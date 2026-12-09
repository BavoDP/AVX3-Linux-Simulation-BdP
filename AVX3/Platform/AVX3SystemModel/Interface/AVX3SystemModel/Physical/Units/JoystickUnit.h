/// A generic Joystick Unit in the System Model
/// Note that this is an abstract class as it doesn't implement Type()
/// It is intended for xJU based units to inherit from this
///

#pragma once

// Includes
#include "AVX3SystemModel/Physical/Units/Unit.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class JoystickUnit : public Unit
    {
    public:
        using xJUConsoleNode = SingleNetworkNode<JoystickUnit, HamJet::Types::AVX3Types::AppType::xJUConsoleNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::SJUNodesPerUnit;

        JoystickUnit() :
            _consoleNodeA( *this, 0 ),
            _consoleNodeB( *this, 1 )
        {}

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
        xJUConsoleNode& ConsoleNodeA() { return _consoleNodeA; }
        xJUConsoleNode& ConsoleNodeB() { return _consoleNodeB; }
        // ...and const overloads of the same
        const xJUConsoleNode& ConsoleNodeA() const { return _consoleNodeA; }
        const xJUConsoleNode& ConsoleNodeB() const { return _consoleNodeB; }

        // Context
        virtual HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const = 0;

    private:
        xJUConsoleNode _consoleNodeA;
        xJUConsoleNode _consoleNodeB;
    };

}
