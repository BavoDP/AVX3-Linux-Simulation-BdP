/// A helper class for the System Model dealing with propulsion line mapping.
///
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
class PropulsionLineMap
{
public:
    static constexpr uint32_t MaximumPropulsionLines = 6;
    static_assert( MaximumPropulsionLines == 6, "MaximumPropulsionLines changed: Further optimisation available here." );

    // PENDING: This would be improved if code generation or swig...or anything else would force this to be kept aligned with C#.
    // Twin Jets: PO - SO
    // Triple Jets: PO - C - SO
    // Quad Jets: PO - PI - SI - SO
    // Quin Jets: PO - PI- C - SI - SO
    // Hex Jets: PO - PI - PC - SC - SI - SO

    // IMPORTANT: This function MUST be kept aligned to its C# equivalent
    //           (see PropulsionLineMap.cs which should be in the same directory as this file).
    /// Get the Index into an array defined by PropulsionLineLocation from a Location
    ///
    static constexpr int32_t Index( HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        // PENDING: check for illegal jet locations for given configuration
        using HamJet::Types::HJTypes::PropulsionLineLocation;
        if ( location >= PropulsionLineLocation::Count )
        {
            // Unrecognised location. This can happen if the binding doesn't match the Layout, which
            // is a legitimate (but uncommon) use case.
            return -1;
        }

        // This is less explicit than the prior implementation but saves a lot (up to several KB) of code-size
        // while being functionally equivalent.
        const auto value = HamJet::Data::Utilities::Enum::Value( location );
        // We want just the value, unless it is 5 or 6, in which case we subtract 1 as Centre and CentrePort overlap
        return ( location >= PropulsionLineLocation::CentrePort ) ? ( value - 1 ) : value;
    }

    // IMPORTANT: This function MUST be kept aligned to its C# equivalent
    //           (see PropulsionLineMap.cs which should be in the same directory as this file).
    /// Get the Location defined by an Index into an array
    ///
    static constexpr HamJet::Types::HJTypes::PropulsionLineLocation Location( int32_t index, uint32_t numberOfPropulsionLines )
    {
        using HamJet::Types::HJTypes::PropulsionLineLocation;

        // We used to (Debug) Assert on bad arguments - but now we don't so this can be constexpr. The switch will sort it out anyway...

        PropulsionLineLocation location = PropulsionLineLocation::Unknown;
        // The actual correspondence isn't important, but it's done port->starboard.
        switch ( index )
        {
        case 0:
            location = PropulsionLineLocation::PortOuter;
            break;
        case 1:
            location = PropulsionLineLocation::StarboardOuter;
            break;
        case 2:
            location = PropulsionLineLocation::PortInner;
            break;
        case 3:
            location = PropulsionLineLocation::StarboardInner;
            break;
        case 4:
            // This has a centre jet if the number of Propulsion-Lines is odd:
            if ( numberOfPropulsionLines % 2 == 1 )
            {
                location = PropulsionLineLocation::Centre;
            }
            else
            {
                location = PropulsionLineLocation::CentrePort;
            }
            break;
        case 5:
            location = PropulsionLineLocation::CentreStarboard;
            break;
        default:
            location = PropulsionLineLocation::Unknown;
            break;
        }
        return location;
    }

    /// Return true if the propulsion line location is inner
    ///
    static constexpr bool IsInner( HamJet::Types::HJTypes::PropulsionLineLocation location, uint32_t numberOfPropulsionLines )
    {
        using HamJet::Types::HJTypes::PropulsionLineLocation;

        bool isInner = false;
        switch ( location )
        {
        case PropulsionLineLocation::PortOuter:
        case PropulsionLineLocation::StarboardOuter:
            // Outer jet
            break;
        case PropulsionLineLocation::PortInner:
        case PropulsionLineLocation::StarboardInner:
        case PropulsionLineLocation::CentrePort:
        case PropulsionLineLocation::CentreStarboard:
            isInner = true;
            break;
        case PropulsionLineLocation::Centre:
            // Centre jet is not an inner jet in the case of a single jet system.
            isInner = ( numberOfPropulsionLines != 1 );
            break;
        default:
            // Unrecognised location. Treat it as outer jet
            break;
        }
        return isInner;
    }

    /// Get a (possible) value corresponding to a location from a Parameter container with a Propulsion-Line Map
    /// based indexing convention.
    /// Safely returns nullopt on an invalid location.
    template<typename T>
    static std::optional<T> GetFrom( const HamJet::RTE::Collections::ArrayWrapper<T, MaximumPropulsionLines>& container,
                                     HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        if ( HamJet::Types::IsValid( location ) )
        {
            if ( const auto index = Index( location );
                 index < container.Count() )
            {
                return container[index];
            }
        }
        return std::nullopt;
    }

    // Returns a boolean based on a given index, applied to a mapping of P-Line indexes that are relevant to a Propulsion-Line count.
    // For use with accessing arrays of Max-P-Line-Count length (6) that are sparsely populated based on P-Line-Count.
    // Binary 0-6 maps to PO, SO, PI, SI, C/CP, CS
    static bool PropulsionLineIndexIsRelevant( uint32_t numberOfPropulsionLines, uint_fast8_t index );

    // Returns the index of the requested P-Line within the physical ordering of P-Lines fitted on the vessel, i.e, from
    // Port (0) to Starboard (count - 1). Returns optional<T>::nullopt_t if an invalid location was requested from the
    // provided P-Line count (see matrix below).
    //
    // The translation matrix depends on the total number of Propulsion-Lines in the vessel.
    //   NJets 1   2   3   4   5   6
    // Inst.
    //  0      C   PO  PO  PO  PO  PO
    //  1      x   SO  C   PI  PI  PI
    //  2      x   x   SO  SI  C   CP
    //  3      x   x   x   SO  SI  CS
    //  4      x   x   x   x   SO  SI
    //  5      x   x   x   x   x   SO
    static std::optional<uint32_t> PortStarboardIndex( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                       uint8_t propulsionLineCount );
};

/// A structure to hold propulsion line specific information in an array.
/// Data is stored in the order of propulsion line index.
/// Data can only be accessed by propulsion line location.
/// PENDING: Change the existing code to use this structure where propulsion line specific
///          data is stored in an array and accessed by propulsion line index.
///          Hint: search the usages of PropulsionLineMap::Index(...)
///
template<typename T>
class PropulsionLineSpecific
{
public:
    template<typename... Args>
    explicit PropulsionLineSpecific( Args&&... args ):
        _items{ T( static_cast<Args&&>( args )... ),
                T( static_cast<Args&&>( args )... ),
                T( static_cast<Args&&>( args )... ),
                T( static_cast<Args&&>( args )... ),
                T( static_cast<Args&&>( args )... ),
                T( static_cast<Args&&>( args )... ) }
    {
    }

    /// Warning: It is the caller's responsibility to check location validity before using this.
    ///
    T& operator[]( HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        _TRACE_ASSERT_( HamJet::Types::IsValid( location ) );
        return _items[PropulsionLineMap::Index( location )];
    }

    /// Warning: It is the caller's responsibility to check location validity before using this.
    ///
    const T operator[]( HamJet::Types::HJTypes::PropulsionLineLocation location ) const
    {
        _TRACE_ASSERT_( HamJet::Types::IsValid( location ) );
        return _items[PropulsionLineMap::Index( location )];
    }

    /// Copy Constructor
    ///
    PropulsionLineSpecific( const PropulsionLineSpecific& other )
    {
        for ( uint32_t i = 0; i < PropulsionLineMap::MaximumPropulsionLines; i++ )
        {
            _items[i] = other._items[i];
        }
    }

    /// Assignment operator
    PropulsionLineSpecific& operator= ( const PropulsionLineSpecific& other )
    {
        for ( uint32_t i = 0; i < PropulsionLineMap::MaximumPropulsionLines; i++ )
        {
            _items[i] = other._items[i];
        }
        return *this;
    }

    /// Bitwise AND operator
    PropulsionLineSpecific<bool> operator& ( const PropulsionLineSpecific<bool>& other ) const
    {
        PropulsionLineSpecific<bool> result = *this;
        for ( uint32_t i = 0; i < PropulsionLineMap::MaximumPropulsionLines; i++ )
        {
            result._items[i] &= other._items[i];
        }
        return result;
    }

    /// Bitwise OR operator
    PropulsionLineSpecific<bool> operator| ( const PropulsionLineSpecific<bool>& other ) const
    {
        PropulsionLineSpecific<bool> result = *this;
        for ( uint32_t i = 0; i < PropulsionLineMap::MaximumPropulsionLines; i++ )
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
    bool Any( Predicate* ppredicate ) const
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
    bool All( Predicate* ppredicate ) const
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
    const T* end() const { return &_items[PropulsionLineMap::MaximumPropulsionLines]; }
    T* begin() { return &_items[0]; }
    T* end() { return &_items[PropulsionLineMap::MaximumPropulsionLines]; }

private:
    T _items[PropulsionLineMap::MaximumPropulsionLines];
};

}