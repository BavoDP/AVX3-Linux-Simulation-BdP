/// A static, constant map that maps keys to values.
///

#pragma once

// Includes
#include <stdint.h>
#include <string.h>

// Defines

// Types

namespace HamJet::RTE::Collections
{
    /// A special implementation of a string type that provides a '==' operator.
    /// This allows it to be used as the 'Key' type in a Static Map.
    ///
    struct StringKeyType
    {
    public:
        const char* Name;

        constexpr StringKeyType(const char* name) : Name(name) {}

        bool operator==(const StringKeyType& rhs) const
        {
            if (Name == nullptr || rhs.Name == nullptr)
            {
                return Name == rhs.Name;
            }
            return strcmp(Name, rhs.Name) == 0;
        }
    };


    /// A static, constant map that maps keys to values.
    /// Useful when mapping internal values to protocol values.  To use, try:
    ///
    /// @code
    ///  static const StaticMap<int, bool> _map[] =
    ///  {
    ///      { 1, true },
    ///      { 2, false },
    ///      { 4, true }
    ///  };
    ///  ...
    ///    bool v = StaticMap<int, bool>::Find(_map, NUM_ELEMS(_map), 2, true);
    /// @endcode
    ///
    template<typename TKey, typename TValue>
    struct StaticMap
    {
         constexpr StaticMap( TKey key, TValue value ) :
            Key(key),
            Value(value)
        {}

        TKey Key;
        TValue Value;

        /// Find the first value corresponding to the key in the given list of
        /// items.  Returns the fallback value if the item was not found.
        ///
        /// @param pitems    an array of this structure
        /// @param count     the number of items in the array - see
        ///                  NUM_ELEMS()
        /// @param key       the key to search for
        /// @param fallback  the value to return if the key was not found
        ///
        static const TValue& Find(const StaticMap* pitems, uint32_t count, TKey key, const TValue& fallback);

        static const TValue* Find(const StaticMap* pitems, uint32_t count, TKey key, const TValue* pfallback = nullptr);

        /// Find the first key corresponding to the value in the given list of
        /// items.  Returns the fallback key if the item was not found.
        ///
        /// @param pitems    an array of this structure
        /// @param count     the number of items in the array - see
        ///                  NUM_ELEMS()
        /// @param value       the value to search for
        /// @param fallback  the key to return if the value was not found
        ///
        static const TKey& FindKey( const StaticMap* pitems, uint32_t count, TValue value, const TKey& fallback );

        static const TKey* FindKey( const StaticMap* pitems, uint32_t count, TValue value, const TKey* pfallback = nullptr );

        /// Returns true if an item with the given key is in the array of
        /// items.  Useful for checking for missing values before calling
        /// Find().
        ///
        static bool ContainsKey(const StaticMap* pitems, uint32_t count, TKey key);
    };


    // Global data

    // Macros

    // Functions

    template<typename TKey, typename TValue>
    const TValue& StaticMap<TKey, TValue>::Find(const StaticMap* pitems, uint32_t count, TKey key, const TValue& fallback)
    {
        for (uint32_t  i = 0; i < count; i++)
        {
            if (pitems[i].Key == key)
            {
                return pitems[i].Value;
            }
        }

        return fallback;
    }

    template<typename TKey, typename TValue>
    const TValue* StaticMap<TKey, TValue>::Find(const StaticMap* pitems, uint32_t count, TKey key, const TValue* pfallback /*=nullptr*/)
    {
        for (uint32_t  i = 0; i < count; i++)
        {
            if (pitems[i].Key == key)
            {
                return &pitems[i].Value;
            }
        }

        return pfallback;
    }

    template<typename TKey, typename TValue>
    const TKey& StaticMap<TKey, TValue>::FindKey( const StaticMap* pitems, uint32_t count, TValue value, const TKey& fallback )
    {
        for ( uint32_t i = 0; i < count; i++ )
        {
            if ( pitems[i].Value == value )
            {
                return pitems[i].Key;
            }
        }

        return fallback;
    }

    template<typename TKey, typename TValue>
    const TKey* StaticMap<TKey, TValue>::FindKey( const StaticMap* pitems, uint32_t count, TValue value, const TKey* pfallback /*=nullptr*/ )
    {
        for ( uint32_t i = 0; i < count; i++ )
        {
            if ( pitems[i].Value == value )
            {
                return &pitems[i].Key;
            }
        }

        return pfallback;
    }

    template<typename TKey, typename TValue>
    bool StaticMap<TKey, TValue>::ContainsKey(const StaticMap* pitems, uint32_t count, TKey key)
    {
        for (uint32_t  i = 0; i < count; i++)
        {
            if (pitems[i].Key == key)
            {
                return true;
            }
        }

        return false;
    }
}
