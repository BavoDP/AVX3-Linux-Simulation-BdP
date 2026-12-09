/// A template class for a generic defaultable type with protection from invalid setting.
/// T must have a HamJet::Types::IsValid overload for this class to compile
/// The value held will either be "valid" according to its type, or the default value.
///

#pragma once

// Includes
// As this needs the HamJet::Types::IsValid function, the Types.h must be included before the template definition
// Rather than enforcing an include order on users of this class all of the Types can be included here.
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/Span.h"

#include "SystemModelBase/PropulsionLineMap.h"
#include "SystemModelBase/ElectricalSystemScopeSpecific.h"


// Defines & Macros

// Types

namespace AVX3
{
    template<typename T>
    class DataItem
    {
    public:
        DataItem( T defaultValue ) : _DefaultValue( defaultValue ), _value( defaultValue )
        {}

        /// Guaranteed to be Valid, or the DefaultValue (which may or may not be valid)
        ///
        T Value() const { return _value; }

        /// If this is false then the value is guaranteed to be Valid
        ///
        bool IsDefault() const { return _DefaultValue == _value; }

        /// The default value, as set at construction
        ///
        T DefaultValue() const { return _DefaultValue; }

        /// Set the value. If the value is not Valid, the DefaultValue will be used
        ///
        /// @return whether the value provided was valid
        ///
        bool Set( T value )
        {
            return Set( value, HamJet::Types::IsValid( value ) );
        }

        /// Set the value if set is true. Reset to default otherwise.
        ///
        void SetOrDefault( bool set, T setValue )
        {
            if ( set )
            {
                Set( setValue );
            }
            else
            {
                ResetToDefault();
            }
        }

        /// Set the value. If the value is not Valid, the DefaultValue will be used
        /// This takes an isValidFunction pointer so we can avoid adding in unnecessary
        /// include paths for projects that don't need to know this Types.
        ///
        /// @return whether the value provided was valid
        ///
        bool Set( T value, HamJet::RTE::Patterns::Function<bool, T> isValidFunction )
        {
            return Set( value, isValidFunction( value ) );
        }

        bool Set( T value, HamJet::RTE::Patterns::Function<bool, const T&> isValidFunction )
        {
            return Set( value, isValidFunction( value ) );
        }

        /// Reset to the default value
        ///
        void ResetToDefault() { _value = _DefaultValue; }

    private:
        const T _DefaultValue;
        T _value;

        bool Set( T value, bool isValid )
        {
            _value = isValid? value : _DefaultValue;
            return isValid;
        }
    };

    /// A fixed-size set of DataItems. It is expected that all values are always present.
    template<typename T, uint32_t N>
    class DataItems
    {
    public:
        DataItems(T defaultValue) : _DefaultValue(defaultValue)
        {
            ResetToDefault();
        }

        /// The pointer to the full set of values
        ///
        const T* Values() const { return _values; }

        /// Guaranteed to be Valid, or the DefaultValue (which may or may not be valid)
        ///
        T Value( uint32_t instance) const { return instance < N ? _values[instance] : _DefaultValue; }

        /// If this is false then the value is guaranteed to be Valid
        ///
        bool IsDefault( uint32_t instance) const { return instance < N ? _DefaultValue == _values[instance] : true; }

        /// The default value, as set at construction
        ///
        T DefaultValue() const { return _DefaultValue; }

        /// Set the value of one instance. If the value is not Valid, the DefaultValue will be used
        ///
        /// @return whether the value provided was valid
        ///
        bool Set( uint32_t instance, const T& value )
        {
            return Set( instance, value, HamJet::Types::IsValid( value ) );
        }

        /// Set the value of one instance. If the value is not Valid, the DefaultValue will be used
        /// This takes an isValidFunction pointer so we can avoid adding in unnecessary
        /// include paths for projects that don't need to know this Types.
        ///
        /// @return whether the value provided was valid
        ///
        bool Set( uint32_t instance, const T& value, HamJet::RTE::Patterns::Function<bool, T> isValidFunction )
        {
            return Set( instance, value, isValidFunction( value ) );
        }

        bool Set( uint32_t instance, const T& value, HamJet::RTE::Patterns::Function<bool, const T&> isValidFunction )
        {
            return Set( instance, value, isValidFunction(value) );
        }

        /// Reset ALL instances to the default value
        ///
        void ResetToDefault()
        {
            for (auto& value : _values )
            {
                value = _DefaultValue;
            }
        }

        /// Reset specific instance to the default value
        ///
        void ResetToDefault( uint32_t instance )
        {
            if (instance < N)
            {
                _values[instance] = _DefaultValue;
            }
            else
            {
                // Can't do anything
            }
        }

        static constexpr uint32_t Count = N;

    private:
        const T _DefaultValue;
        T _values[N];

        bool Set( uint8_t instance, T value, bool isValid )
        {
            if ( instance < N )
            {
                _values[instance] = isValid? value : _DefaultValue;
            }
            else
            {
                // Can't do anything, invalid
            }

            return ( instance < N ) && isValid;
        }
    };

    /// A dynamic sized set of DataItems, up to the given Capacity.
    /// Not all Items are required to be present, and the default state is empty.
    /// As with other DataItems, all values present are guaranteed to be valid.
    template<typename T, uint32_t Capacity>
    class DataItemVector
    {
    public:
        DataItemVector() :
            _count( 0 )
        {
        }

        /// An iterator pair to the full set of values
        ///
        HamJet::RTE::Collections::Span<const T*> Values() const
        {
            return HamJet::RTE::Collections::Span{ &_values[0], &_values[_count] };
        }

        /// Set the value of the next instance. If the value is not Valid, or this Vector is full, it will be skipped.
        ///
        /// @return whether the value provided was added
        ///
        bool Add( const T& value )
        {
            if ( HamJet::Types::IsValid( value ) &&
                 ( _count < Capacity ) )
            {
                _values[_count++] = value;
                return true;
            }
            return false;
        }

        void Reset()
        {
            _count = 0;
        }

    private:
        uint32_t _count;
        T _values[Capacity];
    };

    template<typename T>
    using PropulsionLineSpecificDataItem = HamJet::Models::System::PropulsionLineSpecific< DataItem<T> >;

    template<typename T>
    using ElectricalSystemSpecificDataItem = HamJet::Models::System::ElectricalSystemScopeSpecific< DataItem<T> >;
}
// namespace AVX3

// Global data

// Functions