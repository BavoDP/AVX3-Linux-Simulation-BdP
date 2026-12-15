/// Some helpful methods for working with Sources
/// The item passed as GetSource should take the type of items returned by Iterable and return a reference to a Source
///
/// Example usage:
///      const auto& PropulsionLineModeSource( const PropulsionLine& pline ) { return pline.Mode(); }
//       ...
///      const auto mode = FirstFunctionalValue<PropulsionLineMode>( systemModel.PropulsionLines(), PropulsionLineModeSource, PropulsionLineMode::NotFitted );
///
///
#pragma once

#include "HJTypes/Types.h"

namespace HamJet::Models::System
{
    template<typename T, typename Iterable, typename GetSource>
    T FirstFunctionalValue( Iterable items, GetSource getSource, T fallback )
    {
        for ( const auto& item : items )
        {
            // This is *never* nullptr: it's only ever populated with references.
            const auto& source = getSource( item );
            if ( !source.IsDysfunctional() )
            {
                return source.Value( fallback );
            }
        }

        return fallback;
    }

    template<typename T, typename Iterable, typename GetSource>
    bool AnyValueEquals( Iterable items, GetSource getSource, T value )
    {
        return std::any_of( items.begin(), items.end(), [&]( auto& item )
                            {
                                return getSource( item ).Equals( value );
                            } );
    }

    template<typename Iterable, typename GetSource>
    bool AnySourceDysfunctional( Iterable items, GetSource getSource )
    {
        return std::any_of( items.begin(), items.end(), [&]( auto& item )
                            {
                                return getSource( item ).IsDysfunctional();
                            } );
    }

    template<typename T, typename Iterable, typename GetSource>
    T BitwiseUnionOfFlags( Iterable items, GetSource getSource )
    {
        T result{};
        for ( const auto& item : items )
        {
            // This is *never* nullptr: it's only ever populated with references.
            const auto& source = getSource( item );
            if ( !source.IsDysfunctional() )
            {
                result |= source.Value( {} );
            }
        }
        return result;
    }
}
