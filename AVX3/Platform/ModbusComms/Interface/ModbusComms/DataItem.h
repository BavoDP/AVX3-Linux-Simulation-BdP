/// Data items for use in Modbus transactions. A data item corresponds to one
/// item as defined by the protocol specification - this may be a single coil
/// or register, or multiple registers corresponding to e.g. a uint32 or a
/// float.
///

#pragma once

#include <stdint.h>
#include <type_traits>
#include "HamRTime/Collections/Flags.h"
#include "HamRTime/Collections/SinglyLinkedList.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/ByteRepresentation.h"
#include "HJDataUtilities/BaseTypes.h"
#include "HJDataUtilities/Convert.h"
#include "ModbusComms/PrimaryTable.h"
#include "HJDataUtilities/Utilities.h"


namespace HamJet {
namespace Comms {
namespace Modbus
{

using DataItemAddress = uint16_t;
constexpr DataItemAddress InvalidDataItemAddress = UINT16_MAX;

// Gaps in the Modbus Server are filled with these values:
// Discrete tables are filled with 0 (inactive)
constexpr bool DiscreteGapFiller = 0b0;

// Register values are filled with 1's (NotFitted/SNA)
template<typename T>
constexpr T RegisterGapFiller = std::numeric_limits<T>::max();

enum class DataItemStatus : uint8_t
{
    OK,
    NeverUpdated,
    Expired,
    WriteNeeded,
    WriteInProgress,
    WriteFailed,
    NotFitted
};

template<typename T>
constexpr uint16_t RequiredLocationCount()
{
    // Each "Location" is a uint16_t, so the number of required locations is the size of the type
    // divided by the size of uint16_t, rounded up.
    return ( sizeof( T ) + 1 ) / sizeof( uint16_t );
}

namespace Internal
{
    // Return the Address if the table supports the type T, or InvalidDataItemAddress if not.
    template<typename T>
    DataItemAddress AddressIfTableSupports( PrimaryTable table, DataItemAddress address )
    {
        // DiscreteInputs and Coils can only support T=bool:
        if constexpr ( !std::is_same_v<T, bool> )
        {
            if ( ( table == PrimaryTable::DiscreteInput ) ||
                 ( table == PrimaryTable::Coil ) )
            {
                return InvalidDataItemAddress;
            }
        }
        // All OK:
        return address;
    }

    // Return the Address if the table supports write access for the type T, or InvalidDataItemAddress if not.
    template<typename T>
    DataItemAddress AddressIfTableIsWriteableAndSupports( PrimaryTable table, DataItemAddress address )
    {
        // DiscreteInputs and InputRegisters are not Writeable:
        if ( ( table == PrimaryTable::DiscreteInput ) ||
             ( table == PrimaryTable::InputRegister ) )
        {
            return InvalidDataItemAddress;
        }
        // Otherwise, support is based on the type:
        return AddressIfTableSupports<T>( table, address );
    }
}

/// A Modbus data item. Data items have an address, and span one or more
/// addressable locations (either a bit or a register)
///
class DataItem : public HamJet::RTE::Collections::SinglyLinkedListNode
{
public:

    /// Expiry time for data items, in ticks
    ///
    static constexpr uint32_t ExpiryTime = 3000;

    /// Constructor
    ///
    DataItem( PrimaryTable table, DataItemAddress address );

    /// This should be checked before accessing the Value or modifying the status.
    /// If not Fitted, and assuming inheriting classes do their job of not setting the status, the Status will always be NeverUpdated.
    ///
    bool IsFitted() const { return _address != InvalidDataItemAddress; }

    /// Address
    ///
    DataItemAddress Address() const { return _address; }

    /// Primary Table
    ///
    PrimaryTable Table() const { return _table; }

    /// How many addressable locations does this DataItem span?
    ///
    virtual uint16_t LocationCount() const = 0;

    /// Get the register/discrete value for the DataItem at the given index
    /// For most DataItems this would be called with index = 0, but some DataItems
    /// span more than one register, in which case index indexes the location
    /// to access.
    /// This is intended for use by the ModbusClient / ModbusServer. For application
    /// access to the data values use the "Value" methods on the concrete implementations.
    ///
    /// @param index   Index of the register/discrete to read, relative to the address of the DataItem
    /// @param value   Reference to be set to the read value. Note that value has host endianness
    ///
    /// @return        true if index is valid for this DataItem, false otherwise
    ///
    virtual bool LocationValue( uint32_t index, uint16_t& value ) const = 0;

    /// Set the register/discrete value for the DataItem at the given index
    /// For most DataItems this would be called with index = 0, but some DataItems
    /// span more than one register, in which case index indexes the location
    /// to access.
    /// This is intended for use by the ModbusClient / ModbusServer. For application
    /// access to the data values use the "Write" methods on the concrete implementations.
    ///
    /// @param index   Index of the register/discrete to set, relative to the address of the DataItem
    /// @param value   The value to be set. Note that value has host endianness
    ///
    /// Has no effect if the index is invalid for this DataItem, if the Data Item is NotFitted, or
    /// if the value is dropped to avoid overwriting the value for a pending Write.
    ///
    virtual void SetLocationValue( uint32_t index, uint16_t value ) = 0;

    /// SinglyLinkledList implementation
    ///
    DataItem* Next() { return static_cast<DataItem*>( pNext ); }

protected:
    // DataItem is virtual and implements SinglyLinkedListNode,
    // so each instance starts with a 4-byte vtable pointer and a 4-byte linked-list pointer.
    // This forces this class, and any derived class, to have at least 4-byte alignment.
    //
    // The common functionality required for both Server and Client DataItems only needs PrimaryTable and Address, which are 1 and 2 bytes.
    // Together with the two pointers, that gives 11 bytes, rounded up to 12 bytes because of 4-byte alignment.
    // The final byte is unused tail padding.
    //
    // The functionality required for Client DataItems additionally needs 1 byte worth of status flags, and a 4-byte timestamp, for 5 bytes in total.
    // This functionality is not required on the Server side, so is split out into a separate ClientDataItem class to save memory and complexity.
    // Because of the 4-byte alignment, splitting that normally would round up to 8 bytes, adding 3 bytes of tail padding.
    // On compilers that do not reuse base-class tail padding, such as MSVC, this results in 4 bytes total of padding.
    //
    // However, the ideal size of a ClientDataItem is exactly 16 bytes: 8 bytes for pointers, 3 for table/address, and 5 for timestamp/flags.
    // Adding 4 extra bytes of padding for the Client would cost about 6 KB in total, which would be a significant regression.
    //
    // Therefore, the status flags are intentionally located in the base DataItem, even though only ClientDataItem uses them.
    // They fit in DataItem's otherwise-unused padding byte, so they cost nothing extra on the Server.
    // This keeps ClientDataItem at 16 bytes, regardless of the compiler.
    enum class StatusFlagID
    {
        // This flag is set when the Data Item has been updated at least once since construction.
        // Updates happen on successful Reads or Writes to the Server.
        // Data Items that have never been updated do not Expire.
        EverUpdated,
        // Set once on construction and used to sanity check when the "Write" Status flags are set.
        // This is used to guarantee that non-writeable DataItems are only setting the Updated flag.
        // Writeable but NotFitted Data Items also do not set this flag, so it is sufficient to check only
        // this flag before setting the other Write flags.
        IsWriteable,
        // WriteNeeded is set when a Writeable DataItem has been written to by the application, but the Request has not yet been sent to the Server.
        // WriteNeeded is cleared and WriteInProgress is set when the Request has been sent to the Server, but the Response has not yet been received.
        // If either are set, the value of the DataItem should be considered "Pending".
        // If both are set it means there is a Request in flight, and in the meantime the application has written to the value again.
        WriteNeeded,
        WriteInProgress,
        // WriteFailed is set when a Write has failed, only cleared when WriteSucceeded or ClearWriteStatusFlags is called.
        // While a Write has failed, either WriteNeeded or WriteInProgress will always be set, so that the Client will retry.
        // Be aware that WriteFailed is retained even if a new Write is triggered, so this flag may not always refer to the most recent write attempt.
        WriteFailed
    };

    HamJet::RTE::Collections::Flags8<StatusFlagID> _status;

private:
    PrimaryTable _table;
    DataItemAddress _address;
};


/// A Modbus data item for a Client.
/// Client Data Items extend the basic functionality by tracking whether
/// the item has been updated, and how long ago, as synchronisation with the
/// external server is not guaranteed. They also allow for tracking the status
/// of write operations (when the table supports it), which the Client uses to
/// schedule write requests and handle the responses correctly.
///
/// Servers do not need this tracking, so splitting this functionality off
/// simplifies the interface and saves storing 4 bytes for the timestamp unnecessarily.
///
class ClientDataItem : public DataItem
{
public:
    ClientDataItem( PrimaryTable table, DataItemAddress address ) :
        DataItem( table, address ),
        _lastUpdated( 0 )
    {}

    /// Does this item have local modifications that need to be written?
    /// If NotFitted, the Status will be NeverUpdated, so this will return false without needing an extra check.
    ///
    bool WriteNeeded() const { return _status.Contains( StatusFlagID::WriteNeeded ); }

    /// Is a write in progress?
    /// If NotFitted, the Status will be NeverUpdated, so this will return false without needing an extra check.
    ///
    bool WriteInProgress() const { return _status.Contains( StatusFlagID::WriteInProgress ); }

    /// Call when a write has been started
    ///
    void WriteStarted();

    /// Call when a write has succeeded
    ///
    void WriteSucceeded();

    /// Call when a write has failed
    ///
    void WriteFailed();

    /// Tick Count when the item was last updated
    ///
    uint32_t LastUpdated() const { return _lastUpdated; }

    /// Is the item functional? The item is considered Functional if it's value is
    /// usable by the application, so either OK (= updated recently) or
    /// Write Needed / In Progress (= application has set the value)
    /// PENDING - Should "WriteFailed" also be considered OK? The value cans till be assumed good
    /// as the application wrote it last.
    ///
    bool IsFunctional() const;

    /// Get the item status
    ///
    DataItemStatus Status() const;

    ClientDataItem* Next() { return static_cast<ClientDataItem*>( pNext ); }

protected:
    void SetIsWriteableIfFitted();

    void SetWriteNeeded() { _status.Add( StatusFlagID::WriteNeeded ); }

    void ConfirmUpdated();

    bool IgnoreUpdates() const;

    void ClearWriteStatusFlags();

private:
    bool IsExpired() const;

    uint32_t _lastUpdated;
};

/// A Data Value is a Data Item that holds a specific value of type T.
/// It implements the DataItem interface to the "Locations" that the value
/// spans, as well as providing access to the typed value for higher-level usage.
/// It can inherit from either a plain DataItem, or a ClientDataItem, based
/// on the role it needs to perform.
///
template<typename DataItemT, typename T>
class DataValue : public DataItemT
{
public:
    using DataType = T;

    DataValue( PrimaryTable table, DataItemAddress address ) :
        DataItemT( table, Internal::AddressIfTableSupports<BaseType>( table, address ) )
    {
    }

    /// T must be constructible from the BaseType, but T does not need to be castable to the BaseType.
    /// This is to avoid narrowing conversion warnings and allowing control over the construction of the DataType.
    /// Note that NotFitted DataItems still have a Value, but that value has no Location on the Modbus Server/Client.
    /// It is therefore not possible to get, update, or write to the value at a Location.
    /// It is up to higher-level wrappers to create the desired value access interface for NotFitted DataValues.
    ///
    T Value() const { return T{ _value }; }

    uint16_t LocationCount() const override { return _LocationCount; }

    bool LocationValue( uint32_t index, uint16_t& value ) const override
    {
        if ( index >= LocationCount() || !this->IsFitted() )
        {
            return false;
        }

        // Note: Boolean Data Values may be put into Discrete or Register Tables, so the uint16_t& we have here may represent
        // either a single Discrete bit, or a full Register.
        // On accessing the value here (for creating a Request/Response), the value provided will be set to exactly 0 or 1.
        //
        // Assume Little Endian, i.e. location[0] contains less significant bytes than location[1]
        // PENDING: This is what Corvus do, but I'm not sure if it is a standard. May need to make this a parameter or template option.
        // This should work with all sorts of T, both integers and floating points.
        // PENDING: This matched what Corvus said in the manual, but not what they actually did.
        // We chose not to re-order and instead lived with the issue for the Heartbeat for now.
        // Select the relevant word from the full Byte Representation based on the index.
        // Reverse the index rather than reversing the bytes back and forth, to avoid unnecessary copies.
        // GCC requires "template" here because the type of ByteRepresentation is dependent on the type of _value,
        // so the compiler needs explicit confirmation that it is a template to be able to call a member function.
        value = HamJet::Data::Utilities::ByteRepresentation( _value ).
            template GetOrDefault<uint16_t>( ( _LocationCount - 1 ) - index );

        return true;
    }

    void SetLocationValue( uint32_t index, uint16_t value ) override
    {
        if ( index >= LocationCount() || !this->IsFitted() )
        {
            return;
        }

        if constexpr ( std::is_same_v<DataItemT, ClientDataItem> )
        {
            if ( this->IgnoreUpdates() )
            {
                return;
            }
            // Only update the metadata when the last location has been updated.
            // SetLocationValue is called in a loop by DataItemUtilities, so we don't need to update the metadata for every location.
            // Clients never make partial requests (from the point of view of their Data Model) so the loop always covers off all locations.
            //
            // PENDING: If a Client uses multiple smaller Data Items for the same span of addresses as a larger Data Item on the Server,
            // it is possible that the Server's DataItem would be partially updated (or not) over multiple Requests.
            // It is not yet clear how the Server application needs to respond to this: We expect that Servers will not care about
            // _lastUpdated or _status, but only plan to change this after we have designed the Server-side System Model.
            // We may need to implement something to prevent a Server application from accessing invalid partially-updated values,
            // require the Server to reject partial updates to multi-location Data Items, or avoid using multi-location Data Items on the Server-side.
            // Whatever we end up supporting, we may still choose to avoid multi-location Data Items when defining our own Models to avoid potential problems.
            if ( index == ( _LocationCount - 1 ) )
            {
                this->ConfirmUpdated();
            }
        }

        SetLocationValueImpl( index, value );
    }

protected:
    using BaseType = HamJet::Data::Utilities::BaseType<DataType>::type;
    BaseType _value = HamJet::Data::Utilities::Convert::ToBaseType( HamJet::Types::Default<DataType>() );

private:
    static constexpr uint16_t _LocationCount = RequiredLocationCount<BaseType>();
    static const bool _Trace = false;
    // Specialised implementations for SetLocationValue:
    // These do not check IsFitted or index bounds, as those are checked by the common caller.

    /// Simple, fast path for single location (register or discrete) items, which are the most common.
    void SetLocationValueImpl( uint32_t index, uint16_t value )
        requires ( _LocationCount == 1 )
    {
        // Boolean Data Values may be put into Discrete or Register Tables, so the uint16_t we have here may represent
        // either a single Discrete bit, or a full Register.
        // On Setting the value from a Modbus Request/Response, the underlying value will be set true if any bits in the given uint16_t are set, false otherwise.
        _value = static_cast<BaseType>( value );
        if constexpr ( _Trace )
        {
            HamJet::RTE::Diagnostics::Debug::WriteLineIf( ( index == ( _LocationCount - 1 ) ),
                                                          "Update register %u = %lu", (uint32_t)this->Address(), _value );
        }
        return;
    }

    /// 32 bit, single precision float
    /// PENDING: Verify that this doesn't need a re-ordering
    /// There is no specification of byte or word ordering in the IEEE 754 floating point specification.
    /// We can depend on all of our implementations being little-endian (touch wood...),
    /// but we may need to handle different ordering schemes when interfacing with different products.
    /// If this ends up being the case, using Reorder here and exposing the order into a set of Parameters may be a solution.
    ///
    void SetLocationValueImpl( uint32_t index, uint16_t value )
        requires ( _LocationCount == 2 ) && std::is_floating_point_v<BaseType>
    {
        // Multi-Location Data Items require us to read the existing value, and then explicitly modify the 16 bits at the required index.
        auto bytes = HamJet::Data::Utilities::ByteRepresentation( _value );
        // GCC requires "template" here because the type of bytes is dependent on the type of _value,
        // so the compiler needs explicit confirmation that it is a template to be able to call a member function.
        const bool set = bytes.template TrySet<uint16_t>( index, value );
        // Set should be infallible assuming we've already checked the index bounds.
        _DEBUG_ASSERT_( set );
        _value = bytes.template Cast<BaseType>();
        if constexpr ( _Trace )
        {
            HamJet::RTE::Diagnostics::Debug::WriteLineIf( ( index == ( _LocationCount - 1 ) ),
                                                          "Update register %u = %f", (uint32_t)this->Address(), _value );
        }
    }

    /// All non-floating point multi-location items require re-ordering from BigEndian on Modbus to the Little Endian host values.
    /// Assume Big Endian, i.e. index 0 is the most significant 16 bits
    /// We are a little-endian host so reverse the order of the 16 bit words (but not the byte order of each word).
    ///
    void SetLocationValueImpl( uint32_t index, uint16_t value )
        requires ( _LocationCount > 1 ) && ( !std::is_floating_point_v<BaseType> )
    {
        // Multi-Location Data Items require us to read the existing value, and then explicitly modify the 16 bits at the required index.
        auto bytes = HamJet::Data::Utilities::ByteRepresentation( _value );
        // GCC requires "template" here because the type of bytes is dependent on the type of _value,
        // so the compiler needs explicit confirmation that it is a template to be able to call a member function.
        // Reverse the index rather than reversing the bytes back and forth, to avoid unnecessary copies.
        const bool set = bytes.template TrySet<uint16_t>( ( _LocationCount - 1 - index ), value );
        // Set should be infallible assuming we've already checked the index bounds.
        _DEBUG_ASSERT_( set );
        _value = bytes.template Cast<BaseType>();
        if constexpr ( _Trace )
        {
            HamJet::RTE::Diagnostics::Debug::WriteLineIf( ( index == ( _LocationCount - 1 ) ),
                                                          "Update register %u = %lu", (uint32_t)this->Address(), _value );
        }
    }
};

template<typename T>
using ClientDataValue = DataValue<ClientDataItem, T>;

// Only Clients need to worry about "Writeable" Data Values, so they can schedule Writes to the Server.
template<typename T>
class WriteableDataValue: public ClientDataValue<T>
{
public:
    WriteableDataValue( PrimaryTable table, DataItemAddress address ) :
        ClientDataValue<T>( table, Internal::AddressIfTableIsWriteableAndSupports<T>( table, address ) )
    {
        this->SetIsWriteableIfFitted();
    }

    bool Write( T value )
    {
        if ( !this->IsFitted() )
        {
            return false;
        }
        this->_value = HamJet::Data::Utilities::Convert::ToBaseType( value );
        this->SetWriteNeeded();
        return true;
    }

    void ClearWriteStatus()
    {
        this->ClearWriteStatusFlags();
    }
};

/// Servers only use the basic DataItems, because they only contain pure values,
/// with no associated status and write scheduling metadata.
/// A Server's Data Value is always OK, because it owns the value.
///
/// Instead of performing writes, Servers directly Set any Data Value in terms of T.
///
template<typename T>
class ServerDataValue : public DataValue<DataItem, T>
{
public:
    using DataValue<DataItem, T>::DataValue;

    /// Not Fitted Model Items still store the Set values,
    /// but they will never be provided to any Clients over Modbus.
    ///
    void Set( T value )
    {
        this->_value = HamJet::Data::Utilities::Convert::ToBaseType( value );
    }
};

}
}
}
