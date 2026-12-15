/// A template class that makes it easy to create and destroy objects that implement
/// a common interface, without requiring any dynamic memory allocation.
///

#pragma once

// Includes
#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Diagnostics/Trace.h"
#include <new>
#include <type_traits>

// Types

// PENDING: This may belong better in HamJet::RTE::Patterns, but it requires MaximumSizeOf from HJDataUtilities.
namespace HamJet {
namespace Data {
namespace Utilities
{
    /// BaseT is the Base Type that all Ts must inherit from.
    /// Ts is the set of possible types that this Builder can build.
    ///
    template<typename BaseT, typename... Ts>
    class Builder
    {
        // Since Builder may delete built objects via a base class reference,
        // the Ts built by the Builder must have a virtual destructor, or be trivially destructable,
        // or BaseT and all of the Ts are the same type.
        static_assert( std::has_virtual_destructor_v<BaseT> ||
                       std::conjunction_v<std::is_trivially_destructible<Ts>...> ||
                       std::conjunction_v<std::is_same<BaseT, Ts>...> );
    public:
        /// Create a Builder with no existing object
        ///
        Builder() : _pobject( nullptr )
        {
        }

        /// Be sure to clean up if destroyed
        ///
        ~Builder()
        {
            Destroy();
        }

        /// Get the Builder to make an object of the given type.
        /// Only supports the default constructor.
        ///
        /// T must be in the list of Ts, and it will fail to compile if it is not.
        ///
        template<typename T>
        void Make()
        {
            static_assert( std::disjunction<std::is_same<T, Ts>...>::value );
            Destroy();
            _pobject = new ( _storage ) T;
        }

        /// Construct an object in-place, using a non-default constructor.
        /// All args are forwarded as if this function was the constructor.
        ///
        template<typename T, typename... Args>
        void Emplace( Args&&... args )
        {
            static_assert( std::disjunction<std::is_same<T, Ts>...>::value );
            Destroy();
            _pobject = new ( _storage ) T( std::forward<Args>(args)... );
        }

        /// Check whether the Builder has built something that can be used.
        ///
        bool Exists() const
        {
            return ( _pobject != nullptr );
        }

        /// Get a reference to the Builder's currently built object.
        /// If you don't check whether it exists first you get what you deserve.
        ///
        BaseT& Get()
        {
            _TRACE_ASSERT_( _pobject != nullptr );
            return *_pobject;
        }

        /// Get a const reference to the Builder's currently built object.
        /// If you don't check whether it exists first you get what you deserve.
        ///
        const BaseT& Get() const
        {
            _TRACE_ASSERT_( _pobject != nullptr );
            return *_pobject;
        }

        /// Destroy the Builder's currently built object.
        ///
        void Destroy()
        {
            if ( _pobject != nullptr )
            {
                _pobject->~BaseT();
            }
            _pobject = nullptr;
        }

    private:
        uint8_t _storage[MaximumSizeOf<Ts...>()];
        BaseT* _pobject;
    };

    template <typename T>
    using SingleBuilder = Builder<T, T>;
}
}
}
