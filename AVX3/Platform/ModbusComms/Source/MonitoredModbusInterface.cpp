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

#include "ModbusComms/MonitoredModbusInterface.h"

using namespace HamJet::Comms::Modbus;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using HamJet::RTE::Memory::Heap;
using HamJet::Comms::Internet::TCPSocket;

MonitoredModbusInterface::MonitoredModbusInterface( Heap& clientHeap,
                                                    IPv4Address ipAddress,
                                                    InternetPort port,
                                                    uint16_t maximumRequestGap,
                                                    uint16_t targetCycleTime ) :
    _pclient{},
    _heartbeat{}
{
    _pclient = ModbusTCPClient::BuildModbusTCPClient( clientHeap,
                                                      ipAddress,
                                                      port,
                                                      maximumRequestGap,
                                                      targetCycleTime );
    _heartbeat.Set( 0 );
}

// Note: this doesn't return the client to the Heap, but it does destroy them.
// It is assumed that when this is destroyed, the Heap will be totally cleared soon after.
MonitoredModbusInterface::~MonitoredModbusInterface()
{
    if ( _pclient != nullptr )
    {
        _pclient->~ModbusTCPClient();
        _pclient = nullptr;
    }
}

MonitoredModbusInterface::MonitoredModbusInterface( MonitoredModbusInterface&& other ) :
    _pclient( other._pclient ),
    _heartbeat( other._heartbeat )
{
    other._pclient = nullptr;
    other._heartbeat.Reset();
}

MonitoredModbusInterface& MonitoredModbusInterface::operator=( MonitoredModbusInterface&& other )
{
    // If we're replacing our client, we need to properly deconstruct the old one
    if ( _pclient != nullptr )
    {
        _pclient->~ModbusTCPClient();
    }
    _pclient = other._pclient;
    _heartbeat = other._heartbeat;

    other._pclient = nullptr;
    other._heartbeat.Reset();
    return *this;
}

void MonitoredModbusInterface::StartPolling()
{
    if ( _pclient != nullptr )
    {
        _pclient->StartPolling();
    }
}

void MonitoredModbusInterface::Tick()
{
    _heartbeat.Tick();
}

void MonitoredModbusInterface::UpdateHeartbeatFromValue( uint32_t value )
{
    // An ExpiringCache treats an update to the same value as resetting the counter,
    // but if the value hasn't changed we want to treat that as getting a step closer to expiry.
    if ( value != _heartbeat.Value() )
    {
        _heartbeat.Set( value );
    }
}

void MonitoredModbusInterface::SetHeartbeatNotFitted()
{
    // No heartbeat register fitted. Update the client with a value of 0 to stop the timer expiring.
    _heartbeat.Set( 0 );
}

std::optional<bool> MonitoredModbusInterface::IsFunctional() const
{
    return ( _pclient != nullptr ) ? _heartbeat.IsFunctional() : std::optional<bool>{};
}

std::optional<bool> MonitoredModbusInterface::IsDysfunctional() const
{
    return ( _pclient != nullptr ) ? !_heartbeat.IsFunctional() : std::optional<bool>{};
}

std::optional<bool> MonitoredModbusInterface::HasCommunicationFault() const
{
    return ( _pclient != nullptr ) ? _pclient->HasCommunicationFault() : std::optional<bool>{};
}

std::optional<bool> MonitoredModbusInterface::HasConnectionFault() const
{
    return ( _pclient != nullptr ) ? _pclient->HasConnectionFault() : std::optional<bool>{};
}

std::optional<bool> MonitoredModbusInterface::HasIntermittentConnection() const
{
    return ( _pclient != nullptr ) ? _pclient->HasIntermittentConnection() : std::optional<bool>{};
}
