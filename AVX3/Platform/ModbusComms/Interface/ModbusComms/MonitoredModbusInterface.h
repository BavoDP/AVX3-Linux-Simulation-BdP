/// A Monitored Modbus Interface represents a Modbus TCP Client where the Server
/// implements some sort of Heartbeat Register.
/// If the Heartbeat Register doesn't change its value for a timeout period, the interface
/// will be marked as non-functional.
/// It is the responsibility of the user to Update the Heartbeat with data from the Model,
/// at the correct rate.
///
/// To allow storage in a Fixed Size Vector, despite a ModbusTCPClient being non-copyable, it constructs
/// the client in a Heap passed to it, therefore only holding a reference. Therefore, copying a
/// Monitored Modbus Interface doesn't create two TCP Clients (but it could still be problematic if misused).
/// This is a bit of a workaround for Fixed Size Vector not supporting move semantics.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Utilities/ExpiringCache.h"
#include "HamRTime/Memory/Heap.h"
#include "HJTypes/Types.h"
#include "ModbusComms/ModbusTCPClient.h"
#include "HJDataUtilities/Discretionary.h"

namespace HamJet::Comms::Modbus
{
    struct MonitoredModbusInterface
    {
        // Expect a tick each second. This lines up with implementations we have seen so far.
        static constexpr uint32_t ExpectedTickPeriod = 1000;
        // 3-second timeout
        static constexpr uint32_t ClientHeartbeatTimeout = 3000;
        static constexpr uint32_t ClientHeartbeatTicksUntilExpiry = ClientHeartbeatTimeout / ExpectedTickPeriod;
        using ClientHeartbeatCache = HamJet::RTE::Utilities::ExpiringCache<uint32_t, ClientHeartbeatTicksUntilExpiry>;

        static constexpr uint32_t RequiredSizeOfModbusClientHeap = sizeof( HamJet::Comms::Modbus::ModbusTCPClient );

        /// Default constructed: No Modbus TCP Client fitted.
        /// In this state, the interface is not Dysfunctional, but will never be Functional either.
        ///
        MonitoredModbusInterface() = default;

        /// Construct a Modbus TCP Client in the given client heap, if the IP Address and Port are valid.
        /// If the IP Address or Port are not valid, or the Heap is exhausted,
        /// this will be equivalent to the default constructed state.
        ///
        MonitoredModbusInterface( HamJet::RTE::Memory::Heap& clientHeap,
                                  HamJet::Types::HJTypes::IPv4Address ipAddress,
                                  HamJet::Types::HJTypes::InternetPort port,
                                  uint16_t maximumRequestGap,
                                  uint16_t targetCycleTime );

        // Note: this doesn't return the client to the Heap, but it does destroy them.
        // It is assumed that when this is destroyed, the Heap will be totally cleared soon after.
        ~MonitoredModbusInterface();

        // Not copyable, owns a Modbus TCP Client:
        MonitoredModbusInterface( const MonitoredModbusInterface& other ) = delete;
        MonitoredModbusInterface& operator=( const MonitoredModbusInterface& other ) = delete;

        // Ownership of that TCP Client can be moved, however
        MonitoredModbusInterface( MonitoredModbusInterface&& other );
        MonitoredModbusInterface& operator=( MonitoredModbusInterface&& other );

        /// Start Polling the internal Modbus TCP Client (if fitted)
        ///
        void StartPolling();

        /// Tick the Modbus Interface. Advances the Heartbeat.
        /// Expected to be called at the `ExpectedTickPeriod`, for the correct timeout to occur.
        ///
        void Tick();

        /// Update the Heartbeat with a new value.
        ///
        void UpdateHeartbeatFromValue( uint32_t value );

        /// If the Heartbeat register is not fitted, this prevents the Modbus interface from ever going Dysfunctional.
        /// A fitted interface with no way to track Heartbeats will always be Functional.
        ///
        void SetHeartbeatNotFitted();

        /// Update the Heartbeat with a new, Discretionary value (where the value can be cast to uint32_t)
        ///
        template<typename T>
        void UpdateHeartbeatFromRegister( const HamJet::Data::Utilities::Discretionary<T>& value )
        {
            if ( value.HasValue() )
            {
                UpdateHeartbeatFromValue( value.Value() );
            }
            else if ( value.IsNotFitted() )
            {
                SetHeartbeatNotFitted();
            }
            else
            {
                // Whichever register is fitted, it has no value.
                // Let the client expire
            }
        }

        /// A Modbus Interface is Functional if the Heartbeat has not expired.
        /// Returns nullopt if Not Fitted.
        ///
        std::optional<bool> IsFunctional() const;

        /// A Modbus Interface is Dysfunctional if the Heartbeat has expired.
        /// Returns nullopt if Not Fitted.
        ///
        std::optional<bool> IsDysfunctional() const;

        /// Get whether the client is reporting a Communication Fault.
        /// Has no bearing on whether the Interface is Functional/Dysfunctional, although these two conditions may be co-incident.
        /// Returns nullopt if Not Fitted.
        ///
        std::optional<bool> HasCommunicationFault() const;

        /// Get whether the client is reporting a Connection Fault.
        /// Has no bearing on whether the Interface is Functional/Dysfunctional, although these two conditions may be co-incident.
        /// Returns nullopt if Not Fitted.
        ///
        std::optional<bool> HasConnectionFault() const;

        /// Get whether the client is reporting an Intermittent Connection.
        /// Has no bearing on whether the Interface is Functional/Dysfunctional, although these two conditions may be co-incident.
        /// Returns nullopt if Not Fitted.
        ///
        std::optional<bool> HasIntermittentConnection() const;

        /// Access the internal Modbus TCP Client directly.
        /// Will be nullptr if default constructed, or an invalid IP/Port was given.
        ///
        ModbusTCPClient* Client() { return _pclient; }
        const ModbusTCPClient* Client() const { return _pclient; }

    private:
        ModbusTCPClient* _pclient = nullptr;
        ClientHeartbeatCache _heartbeat;
    };
}

