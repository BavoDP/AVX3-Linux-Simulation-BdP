#pragma once

#include <stdint.h>
#include <algorithm>

#include <type_traits>
#include "HamRTime/Collections/List.h"
#include "HamRTime/Collections/Span.h"
#include "HJDataUtilities/Enum.h"

// An Error List is just a normal List, however the items contained have some common properties.
// They have an ID field which is an enumerated ErrorID, and a SubCode which is (a little confusingly) a SubCode Key
// that identifies the context for the given Error.
// This set of templated helper functions consolidates common operations on Error Lists.
namespace AVX3::ErrorList
{
    namespace Internal
    {
        template<typename ErrorListItemT, typename F>
        bool AnyInList( const HamJet::RTE::Collections::List<ErrorListItemT>& errorList, F predicate )
        {
            for ( uint32_t i = 0; i < errorList.Count(); i++ )
            {
                // Item( i ) only returns nullptr if i is outside of the Count(),
                // which we have checked just above ^^^
                const auto* perror = errorList.Item( i );
                if ( predicate( *perror ) )
                {
                    return true;
                }
            }
            return false;
        }

        template<typename ErrorID>
        struct AnyErrorIDMatches
        {
            HamJet::RTE::Collections::Span<ErrorID*> ErrorIDs;

            template<typename ErrorListItemT>
            bool operator()( const ErrorListItemT& error ) const
            {
                return std::any_of( std::begin( ErrorIDs ), std::end( ErrorIDs ),
                                    [&]( const ErrorID& errorID )
                                    {
                                        return error.ID == HamJet::Data::Utilities::Enum::Value( errorID );
                                    } );
            }
        };
    }

    /// Check for Errors in the List, ignoring SubCode entirely
    ///
    template<typename ErrorID, typename ErrorListItemT>
    inline bool CheckForErrors( const HamJet::RTE::Collections::List<ErrorListItemT>& errorList,
                                HamJet::RTE::Collections::Span<ErrorID*> errorIDs )
    {
        static_assert( std::is_same_v<decltype( ErrorListItemT::ID ), std::underlying_type_t<ErrorID>>,
                       "The underlying types of the ErrorID and the ErrorListItem ID must match" );

        return Internal::AnyInList( errorList, Internal::AnyErrorIDMatches<ErrorID>{ errorIDs } );
    }

    /// Check for Errors in the List, with a Predicate that takes a SubCode from the ErrorListItem and returns a bool
    ///
    template<typename ErrorID, typename ErrorListItemT, typename Predicate,
             std::enable_if_t<std::is_invocable_r_v<bool, Predicate, decltype( ErrorListItemT::SubCode )>, bool> = true>
    inline bool CheckForErrors( const HamJet::RTE::Collections::List<ErrorListItemT>& errorList,
                                HamJet::RTE::Collections::Span<ErrorID*> errorIDs,
                                Predicate subCodeMatch )
    {
        static_assert( std::is_same_v<decltype( ErrorListItemT::ID ), std::underlying_type_t<ErrorID>>,
                       "The underlying types of the ErrorID and the ErrorListItem ID must match" );
        return Internal::AnyInList( errorList, [&]( const ErrorListItemT& error )
                                    {
                                        return ( subCodeMatch( error.SubCode ) &&
                                                 ( Internal::AnyErrorIDMatches<ErrorID>{ errorIDs }( error ) ) );
                                    } );
    }

    /// Check for Errors in the List, with a SubCode to compare against directly
    ///
    template<typename ErrorID, typename ErrorListItemT, typename SubCodeT,
             std::enable_if_t<std::is_same_v<decltype( ErrorListItemT::SubCode ), typename SubCodeT::KeyBaseT>, bool> = true>
    inline bool CheckForErrors( const HamJet::RTE::Collections::List<ErrorListItemT>& errorList,
                                HamJet::RTE::Collections::Span<ErrorID*> errorIDs,
                                SubCodeT subCode )
    {
        static_assert( std::is_same_v<decltype( ErrorListItemT::ID ), std::underlying_type_t<ErrorID>>,
                       "The underlying types of the ErrorID and the ErrorListItem ID must match" );
        return Internal::AnyInList( errorList, [&]( const ErrorListItemT& error )
                                    {
                                        return ( ( error.SubCode == subCode.Key() ) &&
                                                 ( Internal::AnyErrorIDMatches<ErrorID>{ errorIDs }( error ) ) );
                                    } );
    }
}
