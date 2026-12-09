/// A data structure for maintaining entries regarding specific Errors, based on the Error ID and SubCode.
/// Supports delaying Errors by a fixed duration, based on a repeated cycle involving a Tick,
/// and then going through the checks to see if an Error is Masked or Present.
/// The reason to delay Masked Errors from being activated immediately is to prevent race conditions where the Mask
/// condition is raised slightly after the Error condition is raised, or heals slightly before the Error condition heals.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Collections/FlatMultiMap.h"

namespace AVX3
{
    namespace Internal
    {
        /// Represents the state and logic for managing Masks and Delays for a single Entry in the set of Masked Errors.
        /// This logic is independent from the template arguments of the MaskedErrors class, so has been split out in a normal, non-templated class.
        struct Entry
        {
            Entry() :
                _tickCount( 0 ),
                _state( State::Empty )
            {}

            /// All Entries should be Ticked each time the MaskedErrors class is Ticked, to advance the logic.
            /// Tick should be called each cycle before the conditions that call (or not) Update are checked.
            ///
            /// delayTicks is expected to be constant, it is only exposed as a parameter here to avoid this class being made a template needlessly.
            ///
            void Tick( uint8_t delayTicks );

            /// Record that the Error has been Masked for this cycle.
            /// If an Active Error is recorded as Masked in a Tick cycle, the delay timer will reset until next time.
            ///
            void RecordIsMasked();

            /// Record that the Error has been seen Active this cycle.
            /// If an Error is not recorded as Active in a Tick cycle, the delay timer will reset until next time.
            ///
            void RecordIsActive();

            /// Errors are Masked until they have been recorded as Active and not Masked for a number
            /// of consecutive Ticks.
            ///
            bool IsMasked( uint8_t delayTicks ) const;

            /// An Entry being Empty means it is neither recorded as Active or Masked, and can be re-used when needed.
            ///
            bool IsEmpty() const;

        private:
            bool IncrementTickCount( uint8_t delayTicks );

            uint8_t _tickCount;
            // We could model the state as two booleans, but that would take 1 byte each.
            // Saving a byte here saves 2 bytes due to the 16-bit alignment of the Error ID and SubCode types.
            // We need quite a lot of these, so using a functionally identical enum instead saves 464B of RAM.
            // Coincidentally, it also saves 1K of code size.
            enum class State : uint8_t
            {
                Empty,
                ActiveAndNotMasked,
                NotActiveAndMasked,
                ActiveAndMasked
            };
            State _state;
        };
    }

    template<typename ErrorIDT, typename SubCodeT, uint8_t DelayTicks, uint32_t MaxCapacity>
    class MaskedErrors
    {
    public:
        // Default is empty
        MaskedErrors() = default;

        void Tick()
        {
            for ( auto& entry : _errors )
            {
                entry.Item2.Entry.Tick( DelayTicks );
            }

            // PENDING: FlatMultiMap/FixedSizedVector doesn't have a Remove function, so we can't clean up any Empty entries.
            // From a sizing point of view, this means we need enough space for every possible entry, not just the maximum possible functional entries.
        }

        /// Record an Error Mask entry, by Error and SubCode.
        /// This should be called even if this Error is also recorded as Active.
        ///
        /// Will re-assert any currently active Mask, and reset the clock for an Error that has also been recorded Active.
        ///
        void RecordMask( const ErrorIDT& errorID, const SubCodeT& subCode )
        {
            if ( auto* pentry = FindOrInsertEntry( errorID, subCode );
                 pentry != nullptr )
            {
                pentry->RecordIsMasked();
            }
        }

        /// Record that an Error is currently Active, by Error and SubCode.
        /// This should be called even if there is also a Mask on this Error.
        ///
        /// If there are no active Masks recorded against this Error since the last Tick,
        /// on the next Tick this Error will become one step closer to being un-masked.
        ///
        void RecordActive( const ErrorIDT& errorID, const SubCodeT& subCode )
        {
            if ( auto* pentry = FindOrInsertEntry( errorID, subCode );
                 pentry != nullptr )
            {
                pentry->RecordIsActive();
            }
        }

        /// An Error that is Masked according to this function should not be reported by the ErrorController as Active,
        /// even if the condition that causes it is present.
        ///
        /// Returns true if a Mask has been recorded against this Error this Tick, or this Error has not been recorded as Active for long enough.
        ///
        /// Once an Error has been recorded as Active and not Masked for a consecutive number of Ticks exceeding the DelayTicks,
        /// this function will return false and the Error should then be reported.
        ///
        /// This function will also return false if the requested Error has not been recorded as Active nor Masked, but that is a
        /// slightly suspicious use case. Callers are expected to call RecordActive and/or RecordMask before checking if an Error is Masked.
        ///
        bool IsMasked( const ErrorIDT& errorID, const SubCodeT& subCode ) const
        {
            const auto* pexisting = FindEntry( _errors.EqualRange( errorID ), subCode );
            return ( pexisting != nullptr ) && pexisting->IsMasked( DelayTicks );
        }

        bool IsEmpty() const
        {
            return _errors.IsEmpty();
        }

        uint32_t Count() const
        {
            return _errors.Count();
        }

        uint32_t Count( const ErrorIDT& errorID ) const
        {
            return _errors.Count( errorID );
        }

        uint32_t Capacity() const
        {
            return _errors.Capacity();
        }

        bool Contains( const ErrorIDT& errorID ) const
        {
            return _errors.Contains( errorID );
        }

    private:
        struct Error
        {
            SubCodeT SubCode;
            Internal::Entry Entry;
        };
        using Errors = HamJet::RTE::Collections::FlatMultiMap<ErrorIDT, Error, MaxCapacity>;

        // Helpers for finding entries:
        struct Match
        {
            SubCodeT SubCode;
            bool operator()( const typename Errors::value_type& iter ) const
            {
                const Error& error = iter.Item2;
                return error.SubCode == SubCode;
            }
        };

        static bool EntryIsEmpty( const typename Errors::value_type& iter )
        {
            const Error& error = iter.Item2;
            return error.Entry.IsEmpty();
        }

        // FindEntry/FindOrInsertEntry all return nullptr if not found, unlike find_if that returns end().
        // Take care to use the correct comparison based on the function being used.
        static Internal::Entry* FindEntry( HamJet::RTE::Collections::Span<typename Errors::iterator> subCodes, const SubCodeT& subCode )
        {
            if ( auto* pexisting = std::find_if( subCodes.begin(), subCodes.end(), Match{ subCode } );
                 pexisting != subCodes.end() )
            {
                return &( pexisting->Item2.Entry );
            }
            return nullptr;
        }

        static const Internal::Entry* FindEntry( HamJet::RTE::Collections::Span<typename Errors::const_iterator> subCodes, const SubCodeT& subCode )
        {
            if ( auto* pexisting = std::find_if( subCodes.begin(), subCodes.end(), Match{ subCode } );
                 pexisting != subCodes.end() )
            {
                return &( pexisting->Item2.Entry );
            }
            return nullptr;
        }

        // Returns nullptr if not found, unlike find_if that returns end().
        // Take care when switching between these functions.
        Internal::Entry* FindOrInsertEntry( const ErrorIDT& errorID, const SubCodeT& subCode )
        {
            // Find an existing or empty Entry, preferring the existing one to ensure uniqueness of Entries.
            // Only if this fails, Insert a new Entry.
            // Scoped so we don't leak the EqualRange iterator to the Insert block - the first thing
            // it does is invalidate this iterator.
            {
                auto subCodes = _errors.EqualRange( errorID );
                // Try to find an existing Entry:
                if ( auto* pexisting = FindEntry( subCodes, subCode );
                     pexisting != nullptr )
                {
                    return pexisting;
                }

                // No existing Entry, try to re-use an empty one to avoid unnecessary shuffling of the errors:
                // We can re-use the same subCodes range above without needing to re-calculate.
                if ( auto* pempty = std::find_if( subCodes.begin(), subCodes.end(), EntryIsEmpty );
                     pempty != subCodes.end() )
                {
                    pempty->Item2 = Error{ subCode, Internal::Entry{} };
                    return &( pempty->Item2.Entry );
                }
            }

            // No existing or empty Entry to re-use. Insert a new entry:
            // Unlike the std::multimap, Insert only returns success or failure,
            // not a pointer to the item that was inserted. So we are forced to do
            // a lookup again.
            if ( _errors.Insert( { errorID, Error{ subCode, Internal::Entry{} } } ) )
            {
                // New EqualRange iterator because the one from above has been invalidated:
                return FindEntry( _errors.EqualRange( errorID ), subCode );
            }

            // Failed to insert a new entry:
            return nullptr;
        }

        Errors _errors;
    };
}
