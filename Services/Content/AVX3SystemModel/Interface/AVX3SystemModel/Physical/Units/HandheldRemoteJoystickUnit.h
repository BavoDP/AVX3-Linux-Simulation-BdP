/// A Handheld Remote Joystick Unit in the System Model
/// Note that this currently provides NO System Functions in the current Model - it is here purely to allow for Fault tracking, etc.
///

#pragma once

// Includes
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class HandheldRemoteJoystickUnit : public Unit
    {
    public:
        using HRJUConsoleNode = SingleNetworkNode<HandheldRemoteJoystickUnit, HamJet::Types::AVX3Types::AppType::HRJUConsoleNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::HRJUNodesPerUnit;

        HandheldRemoteJoystickUnit() :
            _consoleNodeA( *this, 0 ),
            _consoleNodeB( *this, 1 )
        {}

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::HRJU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override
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
        HRJUConsoleNode& ConsoleNodeA() { return _consoleNodeA; }
        HRJUConsoleNode& ConsoleNodeB() { return _consoleNodeB; }
        // ...and const overloads of the same
        const HRJUConsoleNode& ConsoleNodeA() const { return _consoleNodeA; }
        const HRJUConsoleNode& ConsoleNodeB() const { return _consoleNodeB; }

        // System Functions
        // --- NONE! ---
        void UnbindSystemFunctions() override {}

        // Context
        // --NONE!--

    private:
        HRJUConsoleNode _consoleNodeA;
        HRJUConsoleNode _consoleNodeB;

    };

}
