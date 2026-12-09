/// A Danfoss Control Module
///

#pragma once

#include "HamRTime/Patterns/Visitor.h"
#include "DanfossECSModel/DanfossECSModelDefinitions.h"

namespace HamJet::Models::System::DanfossECS
{
    class ControlModule
    {
    public:
        ControlModule() = default;

        ControlModule( HamJet::Models::System::ModbusSourceBinding manualStatus,
                       HamJet::Models::System::ModbusSourceBinding resetCommand,
                       HamJet::Models::System::ModbusSourceBinding manualCommand,
                       HamJet::Comms::Modbus::ModbusTCPClient& client ) :
            _manualStatus( manualStatus, client ),
            _resetCommand( resetCommand, client ),
            _manualCommand( manualCommand, client )
        {
        }

        // Note - we don't implement IHost to save the cost of the virtual function pointer
        // Objects of this class are expected to be owned by an object that implements IHost
        // and will call Host on this object
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor );

        // Sources:
        ModuleManualStatusFlags ManualStatus() const { return _manualStatus.Value( {} ); }

        // Sinks:
        GenericSink<uint16_t>& ResetCommand() { return _resetCommand; }
        GenericSink<uint16_t>& ManualCommand() { return _manualCommand; }

        // Helper functions
        bool AnyCommandIsFitted() const { return _resetCommand.IsFitted() || _manualCommand.IsFitted(); }

    private:
        // Sources
        FlagsModbusSource<ModuleManualStatusFlags> _manualStatus;

        // Sinks
        WriteableUInt16ModbusSource _resetCommand;
        WriteableUInt16ModbusSource _manualCommand;
    };
}
