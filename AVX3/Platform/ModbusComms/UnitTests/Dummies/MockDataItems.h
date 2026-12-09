#pragma once

#include <vector>
#include <stdint.h>
#include <algorithm>
#include <type_traits>
#include "HJDataUtilities/ByteRepresentation.h"
#include "ModbusComms/DataItem.h"

using namespace HamJet::Comms::Modbus;

// Default to a representative variety and number of items for the Mock System Model:
static constexpr uint32_t DefaultCoilCount = 9;
static constexpr uint32_t DefaultDiscreteInputCount = 2;
static constexpr uint32_t DefaultHoldingRegisterCount = 5;
static constexpr uint32_t DefaultInputRegisterCount = 3;

template<bool IsClient, typename RegisterT>
class MockDataItems
{
public:
    // Only Clients need "Writeable" Data Values for Sinks, as Servers are able to update the values directly (even though they will mostly read rather than update).
    // Note that only Client/Writeable Data Values implement status metadata like LastUpdated, Status, etc.
    // Server Data Values only contain values and place them on a Modbus Table.
    using CoilT = std::conditional_t<IsClient, WriteableDataValue<bool>, ServerDataValue<bool>>;
    using DiscreteInputT = std::conditional_t<IsClient, ClientDataValue<bool>, ServerDataValue<bool>>;
    using HoldingRegisterT = std::conditional_t<IsClient, WriteableDataValue<RegisterT>, ServerDataValue<RegisterT>>;
    using InputRegisterT = std::conditional_t<IsClient, ClientDataValue<RegisterT>, ServerDataValue<RegisterT>>;

    MockDataItems() :
        MockDataItems( DefaultCoilCount,
                       DefaultDiscreteInputCount,
                       DefaultHoldingRegisterCount,
                       DefaultInputRegisterCount )
    {}

    /// Tests that require a different number of items can use this constructor.
    ///
    MockDataItems( uint32_t coilCount, uint32_t discreteInputCount,
                   uint32_t holdingRegistersCount, uint32_t inputRegisterCount ) :
        Coils{ CreateDataItems<CoilT>( PrimaryTable::Coil, coilCount ) },
        DiscreteInputs{ CreateDataItems<DiscreteInputT>( PrimaryTable::DiscreteInput, discreteInputCount ) },
        HoldingRegisters{ CreateDataItems<HoldingRegisterT>( PrimaryTable::HoldingRegister, holdingRegistersCount ) },
        InputRegisters{ CreateDataItems<InputRegisterT>( PrimaryTable::InputRegister, inputRegisterCount ) }
    {}

    /// Tests that require specific addresses (for example to create gaps) can use this constructor
    MockDataItems( std::vector<DataItemAddress> coilAddresses, std::vector<DataItemAddress> discreteInputAddresses,
                   std::vector<DataItemAddress> holdingRegisterAddresses, std::vector<DataItemAddress> inputRegisterAddresses ) :
        Coils{ CreateDataItems<CoilT>( PrimaryTable::Coil, coilAddresses ) },
        DiscreteInputs{ CreateDataItems<DiscreteInputT>( PrimaryTable::DiscreteInput, discreteInputAddresses ) },
        HoldingRegisters{ CreateDataItems<HoldingRegisterT>( PrimaryTable::HoldingRegister, holdingRegisterAddresses ) },
        InputRegisters{ CreateDataItems<InputRegisterT>( PrimaryTable::InputRegister, inputRegisterAddresses ) }
    {}

    /// Tests that require only a single Table with a fixed number of contiguous addresses can use this constructor:
    ///
    MockDataItems( PrimaryTable table, uint16_t count ) :
        Coils{ CreateDataItems<CoilT>( PrimaryTable::Coil, ( table == PrimaryTable::Coil ) ? count : 0 ) },
        DiscreteInputs{ CreateDataItems<DiscreteInputT>( PrimaryTable::DiscreteInput, ( table == PrimaryTable::DiscreteInput ) ? count : 0 ) },
        HoldingRegisters{ CreateDataItems<HoldingRegisterT>( PrimaryTable::HoldingRegister, ( table == PrimaryTable::HoldingRegister ) ? count : 0 ) },
        InputRegisters{ CreateDataItems<InputRegisterT>( PrimaryTable::InputRegister, ( table == PrimaryTable::InputRegister ) ? count : 0 ) }
    {}

    /// An OwnerT is any class that can have DataItems added to it using AddDiscreteDataItem/AddRegisterDataItem.
    /// This includes the ModbusTCPClient and ModbusTCPServer as Units Under Test, but also the MockModbusTCPClient.
    ///
    template<typename OwnerT>
    void AddDataItems( OwnerT& owner )
    {
        for ( auto& coil : Coils )
        {
            owner.AddDataItem( coil );
        }

        for ( auto& input : DiscreteInputs )
        {
            owner.AddDataItem( input );
        }

        for ( auto& holdingRegister : HoldingRegisters )
        {
            owner.AddDataItem( holdingRegister );
        }

        for ( auto& input : InputRegisters )
        {
            owner.AddDataItem( input );
        }
    }

    bool GetCoilValue( DataItemAddress address ) const
    {
        return GetValue( Coils, address );
    }

    bool GetDiscreteInputValue( DataItemAddress address ) const
    {
        return GetValue( DiscreteInputs, address );
    }

    RegisterT GetHoldingRegisterValue( DataItemAddress address ) const
    {
        return GetValue( HoldingRegisters, address );
    }

    RegisterT GetInputRegisterValue( DataItemAddress address ) const
    {
        return GetValue( InputRegisters, address );
    }

    template<PrimaryTable Table>
    auto GetDataItemValue( DataItemAddress address ) const
    {
        return GetValue( DataItems<Table>(), address );
    }

    template<PrimaryTable Table>
    auto GetDataItemLocationValue( DataItemAddress address, uint32_t location ) const
    {
        return GetLocationValue( DataItems<Table>(), address, location );
    }

    void AddDataItem( PrimaryTable table, DataItemAddress address )
    {
        switch ( table )
        {
            case PrimaryTable::Coil:
                Coils.push_back( { table, address } );
                break;
            case PrimaryTable::DiscreteInput:
                DiscreteInputs.push_back( { table, address } );
                break;
            case PrimaryTable::HoldingRegister:
                HoldingRegisters.push_back( { table, address } );
                break;
            case PrimaryTable::InputRegister:
                InputRegisters.push_back( { table, address } );
                break;
            default:
                break;
        }
    }

    void PopulateWithMockData( PrimaryTable table )
    {
        switch ( table )
        {
            case PrimaryTable::Coil:
                for ( auto& coil : Coils )
                {
                    uint16_t mockRegisterValue = ( coil.Address() % 2 ) == 0;
                    coil.SetLocationValue( 0, mockRegisterValue );
                }
                break;
            case PrimaryTable::DiscreteInput:
                for ( auto& input : DiscreteInputs )
                {
                    uint16_t mockRegisterValue = ( input.Address() % 2 ) == 0;
                    input.SetLocationValue( 0, mockRegisterValue );
                }
                break;
            case PrimaryTable::HoldingRegister:
                for ( auto& holdingRegister : HoldingRegisters )
                {
                    const auto mockRegister = MockRegisterDataItemMemory( holdingRegister.Address() );
                    for ( uint32_t i = 0; i < _RegisterLocationCount; i++ )
                    {
                        holdingRegister.SetLocationValue( i, mockRegister.Slice<2>( i * 2 ).Cast<uint16_t>() );
                    }
                }
                break;
            case PrimaryTable::InputRegister:
                for ( auto& input : InputRegisters )
                {
                    const auto mockRegister = MockRegisterDataItemMemory( input.Address() );
                    for ( uint32_t i = 0; i < _RegisterLocationCount; i++ )
                    {
                        input.SetLocationValue( i, mockRegister.Slice<2>( i * 2 ).Cast<uint16_t>() );
                    }
                }
                break;
            default:
                break;
        }
    }

    void PopulateWithZeroes( PrimaryTable table )
    {
        uint16_t zero = {};
        switch ( table )
        {
            case PrimaryTable::Coil:
                for ( auto& coil : Coils )
                {
                    coil.SetLocationValue( 0, zero );
                }
                break;
            case PrimaryTable::DiscreteInput:
                for ( auto& input : DiscreteInputs )
                {
                    input.SetLocationValue( 0, zero );
                }
                break;
            case PrimaryTable::HoldingRegister:
                for ( auto& holdingRegister : HoldingRegisters )
                {
                    for ( uint32_t i = 0; i < _RegisterLocationCount; i++ )
                    {
                        holdingRegister.SetLocationValue( i, zero );
                    }
                }
                break;
            case PrimaryTable::InputRegister:
                for ( auto& input : InputRegisters )
                {
                    for ( uint32_t i = 0; i < _RegisterLocationCount; i++ )
                    {
                        input.SetLocationValue( i, zero );
                    }
                }
                break;
            default:
                break;
        }
    }

    template<typename T>
    static const T* Find( const std::vector<T>& items, DataItemAddress address )
    {
        if ( const auto iter = std::find_if( items.begin(), items.end(),
                                             [address]( const T& item )
                                             {
                                                 return item.Address() == address;
                                             } );
                                             iter != items.end() )
        {
            return &(*iter);
        }
        return nullptr;
    }

    template<typename T>
    static T* Find( std::vector<T>& items, DataItemAddress address )
    {
        if ( auto iter = std::find_if( items.begin(), items.end(),
                                       [address]( const T& item )
                                       {
                                            return item.Address() == address;
                                       } );
                                       iter != items.end() )
        {
            return &( *iter );
        }
        return nullptr;
    }

    // Access the DataItems in the given table.
    // The type is determined by the compile-time table given.
    template<PrimaryTable Table>
    auto& DataItems()
    {
        if constexpr ( Table == PrimaryTable::Coil )
        {
            return Coils;
        }
        else if constexpr ( Table == PrimaryTable::DiscreteInput )
        {
            return DiscreteInputs;
        }
        else if constexpr ( Table == PrimaryTable::HoldingRegister )
        {
            return HoldingRegisters;
        }
        else if constexpr ( Table == PrimaryTable::InputRegister )
        {
            return InputRegisters;
        }
        else
        {
            // Should never be hit, auto can't deduce this so this function won't compile if Table isn't recognised:
            return {};
        }
    }

    template<PrimaryTable Table>
    const auto& DataItems() const
    {
        if constexpr ( Table == PrimaryTable::Coil )
        {
            return Coils;
        }
        else if constexpr ( Table == PrimaryTable::DiscreteInput )
        {
            return DiscreteInputs;
        }
        else if constexpr ( Table == PrimaryTable::HoldingRegister )
        {
            return HoldingRegisters;
        }
        else if constexpr ( Table == PrimaryTable::InputRegister )
        {
            return InputRegisters;
        }
        else
        {
            // Should never be hit, auto can't deduce this so this function won't compile if Table isn't recognised:
            return {};
        }
    }

    std::vector<CoilT> Coils;
    std::vector<DiscreteInputT> DiscreteInputs;
    std::vector<HoldingRegisterT> HoldingRegisters;
    std::vector<InputRegisterT> InputRegisters;

private:
    template<typename T>
    static std::vector<T> CreateDataItems( PrimaryTable table, std::vector<DataItemAddress> addresses )
    {
        std::vector<T> result;
        for ( const auto address : addresses )
        {
            result.push_back( T{ table, address } );
        }
        return result;
    }

    template<typename T>
    static std::vector<T> CreateDataItems( PrimaryTable table, uint32_t count )
    {
        std::vector<T> result;
        for ( uint32_t i = 0; i < count; i++ )
        {
            DataItemAddress address = i * RequiredLocationCount<RegisterT>();
            result.push_back( T{ table, address } );
        }
        return result;
    }

    template<typename T>
    static RegisterT GetValue( const std::vector<T>& items, DataItemAddress address )
    {
        const auto* pitem = Find( items, address );
        return ( pitem != nullptr ) ? pitem->Value() : RegisterT{};
    }

    template<typename T>
    static uint16_t GetLocationValue( const std::vector<T>& items, DataItemAddress address, uint32_t location )
    {
        uint16_t result{};
        const auto* pitem = Find( items, address );
        if ( pitem != nullptr )
        {
            (void)pitem->LocationValue( location, result );
        }
        return result;
    }

    static constexpr auto _RegisterLocationCount = RequiredLocationCount<RegisterT>();
    using RegisterDataItemMemory = HamJet::Data::Utilities::ByteRepresentation<_RegisterLocationCount * sizeof(uint16_t)>;
    // When creating a RegisterDataItemMemory from a RegisterT, we require a type that is at least 16 bits.
    // When the RegisterT is less than 16 bits, the Modbus "Location" is still treated as "owning" 16 bits, it will just be padded with zeros.
    static RegisterDataItemMemory MockRegisterDataItemMemory( DataItemAddress address )
    {
        RegisterDataItemMemory result{};
        if constexpr ( std::is_same_v<RegisterT, bool> )
        {
            result = RegisterDataItemMemory{ static_cast<uint16_t>( ( address % 2 ) == 0 ? 1 : 0 ) };
        }
        else if constexpr ( ( sizeof( RegisterT ) < sizeof( uint16_t ) ) )
        {
            result = RegisterDataItemMemory{ static_cast<uint16_t>( address ) };
        }
        else
        {
            result = RegisterDataItemMemory{ static_cast<RegisterT>( address ) };
        }

        return result.ReverseAs<uint16_t>();
    }
};