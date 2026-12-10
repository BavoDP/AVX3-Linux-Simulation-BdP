/// Infrastructure for Modbus based System Models, to help define and manage the two Roles (Client and Server)
/// that a Modbus Model may be required to implement.
///

#pragma once

#include <stdint.h>
#include <type_traits>
#include "HamRTime/Patterns/Visitor.h"
#include "HJDataUtilities/Discretionary.h"
#include "IModelItem.h"
#include "ModbusComms/ModbusTCPClient.h"
#include "ModbusComms/ModbusTCPServer.h"
#include "SystemModelBase/ModbusSource.h"

namespace HamJet::Models::System
{
    enum class ModbusRole : bool
    {
        Client = false,
        Server = true
    };

    template<ModbusRole R>
    constexpr bool IsClient = ( R == ModbusRole::Client );

    template<ModbusRole R>
    constexpr bool IsServer = ( R == ModbusRole::Server );

    // Enums are a bit tricky as technically they can be created by a cast.
    // We can use this constraint for the low-level helper types and it should protect the upper-level too.
    template<ModbusRole R>
    constexpr bool RoleIsValid = IsClient<R> || IsServer<R>;

    /// A helper type to select between Client and Server types based on the Role.
    template<ModbusRole R, typename ClientT, typename ServerT> requires RoleIsValid<R>
    using MapToRole = std::conditional_t<IsClient<R>, ClientT, ServerT>;

    template<ModbusRole R>
    using Provider = MapToRole<R, HamJet::Comms::Modbus::ModbusTCPClient, HamJet::Comms::Modbus::ModbusTCPServer>;

    // Modbus Sources can be exposed as public fields, this is a wrapper that only shows what's required for the role.
    // This avoids needing manual implementation of Source accessors, and conditioning the overload set on Role and const-qualifiers.
    template<ModbusRole R, typename T>
    class ModbusSource
    {
    public:
        ModbusSource( HamJet::Models::System::ModbusSourceBinding binding, Provider<R>& provider ) :
            _source( binding, provider )
        {}

        // We expose this publicly so it can be accessed, not re-assigned!
        ModbusSource operator=( const ModbusSource& ) = delete;
        ModbusSource operator=( ModbusSource&& ) = delete;

        // These shouldn't be accidentally copied or moved either:
        ModbusSource( const ModbusSource& ) = delete;
        ModbusSource( ModbusSource&& ) = delete;

        // We don't prevent the application from taking and holding a reference or pointer to these,
        // but that can be done anyway with the usual GenericSource<T>& pattern,
        // and we haven't experienced this sort of issue in practice.

        // Clients access sources as Discretionary<T>:
        HamJet::Data::Utilities::Discretionary<T> operator()() const requires IsClient<R> { return _source.DiscretionaryValue(); }

        // Servers get access to the Source directly:
        const ServerModbusSource<T>& operator()() const requires IsServer<R> { return _source; }
        // Servers also get mutable access:
        ServerModbusSource<T>& operator()() requires IsServer<R> { return _source; }

        // Clients can also Host Visitors of IModelItem& for their Sources:
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) requires IsClient<R>
        {
            return visitor.Visit( _source );
        }

    private:
        // The actual Source is chosen from the available implementations:
        MapToRole<R, ModbusExternalSource<T>, ServerModbusSource<T>> _source;
    };

    // Modbus Sinks can be exposed as public fields, this is a wrapper that only shows what's required for the role.
    // This avoids needing manual implementation of Sink accessors, and conditioning the overload set on Role and const-qualifiers.
    template<ModbusRole R, typename T>
    class ModbusSink
    {
    public:
        ModbusSink( HamJet::Models::System::ModbusSourceBinding binding, Provider<R>& provider ) :
            _sink( binding, provider )
        {}

        // We expose this publicly so it can be accessed, not re-assigned!
        ModbusSink operator=( const ModbusSink& ) = delete;
        ModbusSink operator=( ModbusSink&& ) = delete;

        // These shouldn't be accidentally copied or moved either:
        ModbusSink( const ModbusSink& ) = delete;
        ModbusSink( ModbusSink&& ) = delete;

        // We don't prevent the application from taking and holding a reference or pointer to these,
        // but that can be done anyway with the usual GenericSource<T>& pattern,
        // and we haven't experienced this sort of issue in practice.

        // Both Clients and Servers have const and mutable value/object access,
        // Clients access via GenericSink<T>&:
        GenericSink<T>& operator()() requires IsClient<R> { return _sink; }
        const GenericSink<T>& operator()() const requires IsClient<R> { return _sink; }

        // Servers access the Sink type directly:
        const ServerModbusSink<T>& operator()() const requires IsServer<R> { return _sink; }
        ServerModbusSink<T>& operator()() requires IsServer<R> { return _sink; }

        // Clients can also Host Visitors of IModelItem& for their Sinks:
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) requires IsClient<R>
        {
            return visitor.Visit( _sink );
        }

    private:
        // The actual Source is chosen from the available implementations:
        MapToRole<R, ModbusExternalSink<T>, ServerModbusSink<T>> _sink;
    };

    // Binders are used to construct the Sources and Sinks of a Model, based on Binding data.
    // Servers only need something that implements the "normal" IBinder interface:
    template<typename T>
    using IServerBinder = IBinder<T>;

    // Clients additionally need to be able to access the GlobalIndex of the Model Item they are binding.
    // This could be provided separately, however doing it this way streamlines generic code,
    // as a reference to the correct type of Binder can be passed through generic constructors,
    // rather than requiring separate custom constructors to deal with this detail.
    template<typename T>
    class IClientBinder : public IBinder<T>
    {
    public:
        /// The Global Index provided by the Binder and consumed by the Model Items is usually some more specific type.
        /// For example, Electrical System Models may use an External Electrical System Function Index from HJTypes.
        /// As this layer is intended to be generic for any Modbus Model, the type here is just a plain uint16_t.
        /// This matches the type of the Global Index in the similarly generic Indexed System Function.
        ///
        virtual uint16_t GlobalIndex() const = 0;
    };

    template<ModbusRole R, typename T>
    using IModbusBinder = MapToRole<R, IClientBinder<T>, IServerBinder<T>>;

    // Modbus Models require templated Host functions as the types of visitor can differ.
    // Because of this, and because it's not actually necessary, Modbus Models don't inherit and implement
    // IHost interfaces: we never actually use them by interface anyway.
    template<typename T, typename CollectionT>
    static void HostInAll( CollectionT& owners,
                           HamJet::RTE::Patterns::IVisitor<T&>& visitor,
                           bool& keepHosting )
    {
        // Host in all in the List of Hosts
        for ( uint_fast8_t i = 0; ( i < owners.Count() ) && keepHosting; i++ )
        {
            keepHosting = owners.Item( i ).Host( visitor );
        }
    }

}
