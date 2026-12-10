/// A singly-redundant source backed by a Modbus DataItem
///

#pragma once

// Includes
#include <optional>
#include <stdint.h>
#include <type_traits>
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/BaseTypes.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Discretionary.h"
#include "HJTypes/Types.h"
#include "ModbusComms/DataItem.h"
#include "ModbusComms/ModbusTCPClient.h"
#include "ModbusComms/ModbusTCPServer.h"
#include "ModbusComms/PrimaryTable.h"
#include "SystemModelBase/SourceStatus.h"
#include "SystemModelBase/IModelItem.h"


// Types
namespace HamJet::Models::System
{
// The Modbus Source Type is from the perspective of the Client-side model.
// The Server-side Model always has full read/write access to all Sources it provides.
// The Type does not change based on which side the Source is on.
enum class ModbusSourceType : uint8_t
{
    // The Client-side has read access only.
    // The Server-side updates these values for the Client(s) to read.
    ReadOnly,
    // The Client-side has read/write access.
    // The Server-side receives the values written to Sinks by the Client(s).
    Sink
    // PENDING: DiscreteReadOnly, DiscreteSink to be added if and when needed
};

struct ModbusSourceBinding
{
    // Default to Address: Invalid, SourceID: None.
    explicit ModbusSourceBinding( bool useHoldingRegistersForReadOnly ) :
        ModbusSourceBinding( useHoldingRegistersForReadOnly,
                             HamJet::Comms::Modbus::InvalidDataItemAddress, 0 )
    {}

    ModbusSourceBinding( bool useHoldingRegistersForReadOnly,
                         HamJet::Comms::Modbus::DataItemAddress address,
                         uint16_t sourceID ) :
        Address( address ),
        SourceID( sourceID ),
        _useHoldingRegistersForReadOnly( useHoldingRegistersForReadOnly )
    {}

    HamJet::Comms::Modbus::PrimaryTable Table( ModbusSourceType type ) const
    {
        switch ( type )
        {
            case ModbusSourceType::ReadOnly:
                return _useHoldingRegistersForReadOnly ?
                    HamJet::Comms::Modbus::PrimaryTable::HoldingRegister :
                    HamJet::Comms::Modbus::PrimaryTable::InputRegister;
            case ModbusSourceType::Sink:
                return HamJet::Comms::Modbus::PrimaryTable::HoldingRegister;
            // No default, we want a compiler warning if we miss handling a new type here
        }

        // But we are forced to default to something, so make it Input Register (Read Only)
        _DEBUG_ASSERT_( false );
        return HamJet::Comms::Modbus::PrimaryTable::InputRegister;
    }

    HamJet::Comms::Modbus::DataItemAddress Address;
    uint16_t SourceID;

private:
    bool _useHoldingRegistersForReadOnly;
};

template<typename LayoutT>
class IBinder
{
public:
    virtual ModbusSourceBinding BindRegister( typename LayoutT::Fields field ) const = 0;
};

namespace Internal
{
    template<ModbusSourceType S>
    constexpr bool IsSource = ( S == ModbusSourceType::ReadOnly );

    template<ModbusSourceType S>
    constexpr bool IsSink = ( S == ModbusSourceType::Sink );

    template<ModbusSourceType S>
    constexpr bool TypeIsValid = IsSource<S> || IsSink<S>;

    template<ModbusSourceType S, typename SourceT, typename SinkT>
    using MapToSourceType = std::conditional_t<IsSource<S>, SourceT, SinkT>;

    inline SourceStatus DataItemStatusToSourceStatus( HamJet::Comms::Modbus::DataItemStatus status )
    {
        SourceStatus sourceStatus = SourceStatus::Error;

        switch ( status )
        {
        case HamJet::Comms::Modbus::DataItemStatus::OK:
        case HamJet::Comms::Modbus::DataItemStatus::WriteInProgress:
        case HamJet::Comms::Modbus::DataItemStatus::WriteNeeded:
            sourceStatus = SourceStatus::OK;
            break;
        case HamJet::Comms::Modbus::DataItemStatus::NeverUpdated:
            sourceStatus = SourceStatus::NeverFunctional;
            break;
        case HamJet::Comms::Modbus::DataItemStatus::Expired:
        case HamJet::Comms::Modbus::DataItemStatus::WriteFailed:
            sourceStatus = SourceStatus::LostFunctionality;
            break;
        case HamJet::Comms::Modbus::DataItemStatus::NotFitted:
            sourceStatus = SourceStatus::Disabled;
            break;
        default:
            break;
        }
        return sourceStatus;
    }
}

template<ModbusSourceType S, typename T>
class ModbusExternalModelItem : public Internal::MapToSourceType<S, GenericSource<T>, GenericSink<T>>
{
    using ModelItem = Internal::MapToSourceType<S, GenericSource<T>, GenericSink<T>>;
public:
    // The Value( T fallback ) implementation from ValuedModelItem (our base) is used in the implementation of this class.
    // Due to two-phase name lookup, it will not be found unless we either introduce a using for it here (telling the compiler
    // to wait until substituting T into our Base to find it) or use this-> for the same effect. Otherwise the compiler assumes
    // that Value( fallback ) does not depend on the type T, and therefore doesn't look in the base class on the first pass, fails to
    // to find it, and then gives up.
    using ValuedModelItem<T>::Value;

    ModbusExternalModelItem( HamJet::Models::System::ModbusSourceBinding binding, HamJet::Comms::Modbus::ModbusTCPClient& client ) :
        ModelItem( static_cast<HamJet::Types::HJTypes::DiagnosticCode>( binding.SourceID ) ),
        _dataItem( binding.Table( S ), binding.Address )
    {
        // Adding the IsFitted check here vs in the client costs about a disproportionate amount of code size. So do it in the client!
        client.AddDataItem( _dataItem );
    }

    // Default constructor. Do not add the source to any client, so it will never be Functional.
    ModbusExternalModelItem() :
        ModelItem( HamJet::Types::HJTypes::DiagnosticCode::None ),
        _dataItem( HamJet::Comms::Modbus::PrimaryTable(), HamJet::Types::HJTypes::HoldingRegisterAddress::NotFitted )
    {}

    void SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client )
    {
        // Adding the IsFitted check here vs in the client costs a disproportionate amount of code size. So do it in the client!
        client.AddDataItem( _dataItem );
    }

    HamJet::Data::Utilities::Discretionary<T> DiscretionaryValue() const
    {
        if ( !this->IsFitted() )
        {
            return HamJet::Data::Utilities::NotFitted;
        }
        const auto value = Value();
        if ( value.has_value() )
        {
            return value.value();
        }
        else
        {
            return HamJet::Data::Utilities::Error;
        }
    }

    void SetEnabled( bool enabled )
    {
        // Not supported yet!
    }

    bool IsFitted() const
    {
        return _dataItem.IsFitted();
    }

    uint16_t DiagnosticValue() const override
    {
        const auto baseValue = HamJet::Data::Utilities::Convert::ToBaseType( Value( HamJet::Types::Default<T>() ) );
        // PENDING: Some Diagnostics may truncate http://hamctl/trac/ticket/9749
        // To quickly check which non-floating point types are in use that may truncate, you can try compiling with:
        // static_assert( ( sizeof( baseValue ) <= sizeof( uint16_t ) ) || ( std::is_floating_point_v<T> ), __FUNCTION__ );
        return static_cast<uint16_t>( baseValue );
    }

    SourceStatus Status() const override { return Internal::DataItemStatusToSourceStatus( _dataItem.Status() ); }

    HamJet::Types::HJTypes::FailureCode Failure() const override { return ToFailureCode( Status() ); }

protected:
    std::optional<T> Value() const override
    {
        if ( !_dataItem.IsFitted() || this->IsDysfunctional() )
        {
            return std::nullopt;
        }
        else
        {
            return static_cast<T>( _dataItem.Value() );
        }
    }

protected:
    using DataValue = Internal::MapToSourceType<S, HamJet::Comms::Modbus::ClientDataValue<T>, HamJet::Comms::Modbus::WriteableDataValue<T>>;
    DataValue _dataItem;
};

/// An external source of information retrieved using Modbus
/// The ModbusExternalSource owns the data item, and is responsible for
/// creating and initialising it and registering it with the client.
////
template<typename T>
using ModbusExternalSource = ModbusExternalModelItem<ModbusSourceType::ReadOnly, T>;

/// An external sink of information that is sunk (?) using Modbus.
/// The WriteableModbusExternalSource owns the data item, and is responsible for
/// creating and initialising it and registering it with the client.
///
template<typename T>
class ModbusExternalSink : public ModbusExternalModelItem<ModbusSourceType::Sink, T>
{
    using Base = ModbusExternalModelItem<ModbusSourceType::Sink, T>;

public:
    // The Value( T fallback ) implementation from ValuedModelItem (our base) is used in the implementation of this class.
    // Due to two-phase name lookup, it will not be found unless we either introduce a using for it here (telling the compiler
    // to wait until substituting T into our Base to find it) or use this-> for the same effect. Otherwise the compiler assumes
    // that Value( fallback ) does not depend on the type T, and therefore doesn't look in the base class on the first pass, fails to
    // to find it, and then gives up.
    using ValuedModelItem<T>::Value;

    ModbusExternalSink( HamJet::Models::System::ModbusSourceBinding binding, HamJet::Comms::Modbus::ModbusTCPClient& client ) :
        Base( binding, client ),
        _pclient(&client)
    {
    }

    // Default constructor. Do not add the source to any client, so it will never be Functional.
    ModbusExternalSink() = default;

    void SetClient( HamJet::Comms::Modbus::ModbusTCPClient& client )
    {
        // Does not remove the DataItem from the existing client. It could, but Sources can't.
        // Instead SetClient depends on any clients being cleared out before this.
        _pclient = &client;
        Base::SetClient( client );
    }

    void Write( T value ) override
    {
        if ( this->_dataItem.Write( value ) )
        {
            // Have to call this AFTER writing the data item
            // No need for a nullptr check here, if _dataItem.IsFitted we KNOW
            // we were constructed via a constructor that required a valid client reference.
            _pclient->SetWriteNeeded( this->_dataItem.Table() );
        }
    }

    bool WriteHasBeenApplied() const override { return this->_dataItem.IsFitted() && !this->_dataItem.WriteNeeded(); }

    void ClearWriteStatus() override
    {
        this->_dataItem.ClearWriteStatus();
    }

private:
    HamJet::Comms::Modbus::ModbusTCPClient* _pclient = nullptr;
};

template<typename T>
using NumericModbusSource = HamJet::Models::System::ModbusExternalSource<T>;

template<typename T>
using EnumModbusSource = HamJet::Models::System::ModbusExternalSource<T>;

using UInt16ModbusSource = HamJet::Models::System::ModbusExternalSource<uint16_t>;

using Int16ModbusSource = HamJet::Models::System::ModbusExternalSource<int16_t>;

using RealModbusSource = HamJet::Models::System::ModbusExternalSource<float>;

template<typename FlagsT>
using FlagsModbusSource = HamJet::Models::System::ModbusExternalSource<FlagsT>;

template<typename T>
using WriteableNumericModbusSource = HamJet::Models::System::ModbusExternalSink<T>;

template<typename T>
using WriteableEnumModbusSource = HamJet::Models::System::ModbusExternalSink<T>;

using WriteableUInt16ModbusSource = HamJet::Models::System::ModbusExternalSink<uint16_t>;

template<typename FlagsT>
using WriteableFlagsModbusSource = HamJet::Models::System::ModbusExternalSink<FlagsT>;

/// A Server-side Modbus Model Item (Source or Sink) is a thin wrapper around the underlying Modbus Data Value.
/// Just like the Client-side, only value-oriented operations are exposed to the users of the Model, not the full Data Value/Data Item interface.
///
template<ModbusSourceType S, typename T>
class ServerModbusModelItem
{
public:
    ServerModbusModelItem( HamJet::Models::System::ModbusSourceBinding binding, HamJet::Comms::Modbus::ModbusTCPServer& server ) :
        _data( binding.Table( S ), binding.Address)
    {
        server.AddDataItem( _data );
    }

    // A copy (or move) of a ModbusExternalSink won't be added to the client, but would provide
    // an interface that looks like it will work, so prevent it.
    ServerModbusModelItem( const ServerModbusModelItem& ) = delete;
    ServerModbusModelItem( ServerModbusModelItem&& ) = delete;

    bool IsFitted() const { return _data.IsFitted(); }

    /// Get the value of this Source/Sink.
    /// Not Fitted Sources/Sinks still store the Set values, but they are not available to Clients over Modbus.
    ///
    T Value() const
    {
        return _data.Value();
    }

    /// Set the value of this Source.
    /// Not Fitted Sources still store the Set values, but they are not available to Clients over Modbus.
    ///
    void Set( T value ) requires Internal::IsSource<S>
    {
        _data.Set( value );
    }

    /// Reset the value of this Sink.
    /// Not Fitted Sinks still store the Set values, but they are not available to Clients over Modbus.
    /// The functionality is identical, but the name is different to reflect the fact that this operations
    /// should be rare and deliberate, while Source Sets should be common and routine.
    ///
    void Reset( T value ) requires Internal::IsSink<S>
    {
        _data.Set( value );
    }

private:
    HamJet::Comms::Modbus::ServerDataValue<T> _data;
};

template<typename T>
using ServerModbusSource = ServerModbusModelItem<ModbusSourceType::ReadOnly, T>;

template<typename T>
using ServerModbusSink = ServerModbusModelItem<ModbusSourceType::Sink, T>;

}
