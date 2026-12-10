#pragma once

/// A helper class for the System Model dealing with Electrical System Scope mapping
///

#pragma once

// Includes
#include <optional>
#include "HJTypes/Types.h"
#include "HamRTime/Collections/ArrayWrapper.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/Enum.h"


// Types
namespace HamJet::Models::System
{
    /// A structure to hold Electrical System Scope specific information in an array.
    /// Data can only be accessed by electrical system line scope.
    /// Client code should not rely on the order that data is stored in the array,
    /// and there is no guarantee this will not change in the future
    ///
    /// The following configurations are supported currently:
    ///    * Single Electrical System: Vessel
    ///    * Dual Electrical System: Port - Starboard _or_ PO - SO
    ///    * Quad Electrical System: PO - PI - SI - SO
    ///
    /// Port and PortOuter, and Starboard and StarboardOuter, act as aliases for one another
    /// so e.g. myElectricalSystemScopeSpecific[Port] and myElectricalSystemScopeSpecific[PortOuter]
    /// will return the same value.
    ///

    // Non-templated base to allow users to access IsValidScope statically
    class BaseElectricalSystemScopeSpecific
    {
    public:
        static constexpr uint32_t MaximumElectricalSystems = 4;

        static constexpr bool IsValidScope( HamJet::Types::HJTypes::ElectricalSystemScope scope )
        {
            const int32_t index = Index( scope );
            return ( index >= 0 && index < static_cast<int32_t>( MaximumElectricalSystems ) );
        }

        // Returns the index of the requested Electrical System within the physical ordering on the vessel, i.e., from
        // Port (0) -> Starboard (count-1). Returns optional<T>::nullopt_t if an invalid scope was requested.
        static std::optional<uint32_t> PortStarboardIndex( HamJet::Types::HJTypes::ElectricalSystemScope scope,
                                                           uint8_t electricalSystemCount );

    protected:
        static constexpr int32_t Index( HamJet::Types::HJTypes::ElectricalSystemScope scope )
        {
            using HamJet::Types::HJTypes::ElectricalSystemScope;
            int32_t index = -1;

            switch ( scope )
            {
            case ElectricalSystemScope::Vessel:
            case ElectricalSystemScope::Port:
            case ElectricalSystemScope::PortOuter:
                index = 0;
                break;
            case ElectricalSystemScope::Starboard:
            case ElectricalSystemScope::StarboardOuter:
                index = 1;
                break;
            case ElectricalSystemScope::PortInner:
                index = 2;
                break;
            case ElectricalSystemScope::StarboardInner:
                index = 3;
                break;
                // Not currently supported!
            case ElectricalSystemScope::Centre:
            case ElectricalSystemScope::CentrePort:
            case ElectricalSystemScope::CentreStarboard:
            case ElectricalSystemScope::Unknown:
            default:
                // Leave index at -1
                break;
            }
            return index;
        }
    };

    template<typename T>
    class ElectricalSystemScopeSpecific : public BaseElectricalSystemScopeSpecific
    {
    public:

        template<typename... Args>
        explicit ElectricalSystemScopeSpecific( Args&&... args ) :
            _items{ T( static_cast<Args&&>( args )... ),
                    T( static_cast<Args&&>( args )... ),
                    T( static_cast<Args&&>( args )... ),
                    T( static_cast<Args&&>( args )... ) }
        {
        }

        /// Warning: It is the caller's responsibility to check scope validity before using this.
        ///
        T& operator[]( HamJet::Types::HJTypes::ElectricalSystemScope scope )
        {
            _TRACE_ASSERT_( ElectricalSystemScopeSpecific::IsValidScope( scope ) );
            return _items[ElectricalSystemScopeSpecific::Index( scope )];
        }

        /// Warning: It is the caller's responsibility to check scope validity before using this.
        ///
        const T operator[]( HamJet::Types::HJTypes::ElectricalSystemScope scope ) const
        {
            _TRACE_ASSERT_( ElectricalSystemScopeSpecific::IsValidScope( scope ) );
            return _items[ElectricalSystemScopeSpecific::Index( scope )];
        }

        /// Copy Constructor
        ///
        ElectricalSystemScopeSpecific( const ElectricalSystemScopeSpecific& other )
        {
            for ( uint32_t i = 0; i < ElectricalSystemScopeSpecific::MaximumElectricalSystems; i++ )
            {
                _items[i] = other._items[i];
            }
        }

        /// Assignment operator
        ElectricalSystemScopeSpecific& operator=( const ElectricalSystemScopeSpecific& other )
        {
            for ( uint32_t i = 0; i < ElectricalSystemScopeSpecific::MaximumElectricalSystems; i++ )
            {
                _items[i] = other._items[i];
            }
            return *this;
        }

        /// Bitwise AND operator
        ElectricalSystemScopeSpecific<bool> operator& ( const ElectricalSystemScopeSpecific<bool>& other ) const
        {
            ElectricalSystemScopeSpecific<bool> result = *this;
            for ( uint32_t i = 0; i < ElectricalSystemScopeSpecific::MaximumElectricalSystems; i++ )
            {
                result._items[i] &= other._items[i];
            }
            return result;
        }

        /// Bitwise OR operator
        ElectricalSystemScopeSpecific<bool> operator| ( const ElectricalSystemScopeSpecific<bool>& other ) const
        {
            ElectricalSystemScopeSpecific<bool> result = *this;
            for ( uint32_t i = 0; i < ElectricalSystemScopeSpecific::MaximumElectricalSystems; i++ )
            {
                result._items[i] |= other._items[i];
            }
            return result;
        }

        /// Reset all entries to a given value
        ///
        void SetAll( T resetValue )
        {
            for ( auto& item : _items )
            {
                item = resetValue;
            }
        }

        /// Apply a function to every entry
        ///
        using Action = void( T& item );
        void ForAll( Action* paction )
        {
            if ( paction != nullptr )
            {
                for ( auto& item : _items )
                {
                    ( *paction )( item );
                }
            }
        }

        /// Takes a pointer to a predicate function, and returns
        /// true if the predicate is true for any of the entries
        ///
        using Predicate = bool( const T& item );
        bool Any( Predicate* ppredicate )
        {
            if ( ppredicate != nullptr )
            {
                for ( auto& item : _items )
                {
                    if ( ( *ppredicate )( item ) )
                    {
                        return true;
                    }
                }
            }
            return false;
        }

        /// Takes a pointer to a predicate function, and returns
        /// true if the predicate is true for all of the entries
        ///
        bool All( Predicate* ppredicate )
        {
            if ( ppredicate != nullptr )
            {
                for ( auto& item : _items )
                {
                    if ( !( *ppredicate )( item ) )
                    {
                        return false;
                    }
                }
            }
            return true;
        }

        /// C++ range-for loop support:
        const T* begin() const { return &_items[0]; }
        const T* end() const { return &_items[MaximumElectricalSystems]; }
        T* begin() { return &_items[0]; }
        T* end() { return &_items[MaximumElectricalSystems]; }

    private:

        T _items[MaximumElectricalSystems];
    };

}
