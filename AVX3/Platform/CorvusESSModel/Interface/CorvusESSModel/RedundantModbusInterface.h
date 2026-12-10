/// Gen 4 Corvus Energy Storage Systems provide a "backup" PC, which provides a set of secondary
/// Modbus TCP Servers. The same as the primary set, each Server corresponds to a single Battery System Controller,
/// which is responsible for a single Battery String Group.
///
/// We model this by each Battery String Group having a Battery System Controller as well as an optional
/// Backup Battery System Controller.
///
/// The Redundant Modbus Interface handles switching responsibility for each of these Model Items between the
/// primary and secondary Modbus Interfaces.
///

#pragma once
#include "ModbusComms/ModbusTCPClient.h"
#include "ModbusComms/MonitoredModbusInterface.h"
#include "HamRTime/Memory/Heap.h"
#include "HJTypes/Types.h"

#include "CorvusESSModel/BatteryString.h"

namespace HamJet::Models::System::CorvusESS
{
    class RedundantModbusInterface
    {
    public:
        // A Redundant Modbus Interface requires 2x the size that a single Monitored Modbus Interface has (because it has 2 of them)
        static constexpr uint32_t RequiredSizeOfModbusClientHeap = 2 *
            HamJet::Comms::Modbus::MonitoredModbusInterface::RequiredSizeOfModbusClientHeap;

        // Must be default constructible to be owned by a FixedSizeVector
        RedundantModbusInterface() = default;

        RedundantModbusInterface( HamJet::RTE::Memory::Heap& modbusClientHeap,
                                  HamJet::Types::HJTypes::IPv4Address primaryIPAddress, HamJet::Types::HJTypes::InternetPort primaryPort,
                                  HamJet::Types::HJTypes::IPv4Address secondaryIPAddress, HamJet::Types::HJTypes::InternetPort secondaryPort,
                                  uint16_t maximumRequestGap, uint16_t targetCycleTime ) :
            // Corvus always uses holding registers for read-only registers:
            _primary{ modbusClientHeap, primaryIPAddress, primaryPort, maximumRequestGap, targetCycleTime },
            _secondary{ modbusClientHeap, secondaryIPAddress, secondaryPort, maximumRequestGap, targetCycleTime }
        {}

        // Note: this doesn't return the clients to the Heap, but it does destroy them.
        // It is assumed that if this is ever destroyed, the Heap will be totally cleared soon after.
        ~RedundantModbusInterface() = default;

        /// A redundant Modbus Interface is not copyable, because a Monitored Modbus Interface is not copyable.
        /// But it can be moved.
        RedundantModbusInterface( RedundantModbusInterface&& other ) = default;
        RedundantModbusInterface& operator=( RedundantModbusInterface&& other ) = default;

        /// Starting the Polling must be done manually, as it can only be done once the Modbus Interfaces have been
        /// populated with the Data Items from the Model.
        ///
        void StartPollingClients();

        /// Get the currently Active Modbus Interface
        ///
        const HamJet::Comms::Modbus::MonitoredModbusInterface& Active() const
        {
            return Get( _active );
        }

        /// Get the Modbus Interface currently serving as the Backup
        ///
        const HamJet::Comms::Modbus::MonitoredModbusInterface& Backup() const
        {
            return Get( Not( _active ) );
        }

        /// Tick both Modbus Interfaces, updating the Heartbeat from the corresponding String Group registers.
        /// If a Heartbeat expires and there is a functional backup Modbus Interface to use, this will
        /// automatically switch over and re-configure this String Group for the change in Active Interface.
        ///
        void Tick( HamJet::Models::System::CorvusESS::BatteryStringGroup& stringGroup );

        /// Access the Primary Modbus TCP Client directly.
        /// Should only be used when necessary to construct Model Items using the Client.
        /// If possible, prefer using one of the other functions in this interface.
        ///
        HamJet::Comms::Modbus::ModbusTCPClient* PrimaryClient()
        {
            return _primary.Client();
        }

        /// Access the Secondary Modbus TCP Client directly.
        /// Should only be used when necessary to construct Model Items using the Client.
        /// If possible, prefer using one of the other functions in this interface.
        ///
        HamJet::Comms::Modbus::ModbusTCPClient* SecondaryClient()
        {
            return _secondary.Client();
        }

        enum class Status
        {
            OK,
            LostRedundancy,
            LostFunctionality
        };

        /// Check HasCommunicationFault for both Primary and Secondary, and return the aggregate Status
        ///
        Status CommunicationStatus() const;

        /// Check HasConnectionFault for both Primary and Secondary, and return the aggregate Status
        ///
        Status ConnectionStatus() const;

        /// Check HasIntermittentConnection for both Primary and Secondary, and return the aggregate Status
        ///
        Status ConnectionReliabilityStatus() const;

        /// Check IsDysfunctional for both Primary and Secondary, and return the aggregate Status
        ///
        Status BSCStatus() const;

    private:
        // We may have both a Primary and Secondary Client available.
        // One of the Primary or the Secondary will be "Active", and the other will be "Backup".
        enum class Interface : bool
        {
            Primary,
            Secondary
        };

        static Interface Not( Interface interface )
        {
            return ( interface == Interface::Primary ) ? Interface::Secondary : Interface::Primary;
        }

        HamJet::Comms::Modbus::MonitoredModbusInterface& Get( Interface interface )
        {
            return ( interface == Interface::Primary ) ? _primary : _secondary;
        }

        const HamJet::Comms::Modbus::MonitoredModbusInterface& Get( Interface interface ) const
        {
            return ( interface == Interface::Primary ) ? _primary : _secondary;
        }

        void SwitchActiveModbusInterface( HamJet::Models::System::CorvusESS::BatteryStringGroup& stringGroup );

        HamJet::Comms::Modbus::MonitoredModbusInterface _primary;
        HamJet::Comms::Modbus::MonitoredModbusInterface _secondary;
        Interface _active = Interface::Primary;
    };
}
