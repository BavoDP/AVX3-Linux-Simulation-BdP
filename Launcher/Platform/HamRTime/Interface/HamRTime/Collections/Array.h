/// A polymorphic Array interface with a Fixed Size template implementation.
/// This allows classes to be written to handle arbitrary sizes of arrays
/// without making the entire class a template, by allowing the user to
/// be responsible for constructing the Array however it likes.
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Diagnostics/Trace.h"

// Defines

// Types

namespace HamJet::RTE::Collections
{
    /// A size agnostic Array interface
    ///
    template <typename T>
    class Array
    {
    public:
        /// A type definition of a function that returns a modified T given an original T
        ///
        using Transform = T( const T& );

        /// Get the Capacity of the Array
        ///
        virtual uint32_t Capacity() const = 0;

        /// Get a modifiable reference to an item in the Array
        /// Will TRACE_ASSERT if an attempt is made to read
        /// outside the Capacity.
        ///
        virtual T& Item( uint32_t i ) = 0;

        /// Get a const reference to an item in the Array
        /// Will TRACE_ASSERT if an attempt is made to read
        /// outside the Capacity.
        ///
        virtual const T& Item( uint32_t i ) const = 0;

        /// C++ range-for loop support:
        virtual T* begin() = 0;
        virtual T* end() = 0;
        virtual const T* begin() const = 0;
        virtual const T* end() const = 0;
        virtual const T* cbegin() const = 0;
        virtual const T* cend() const = 0;
    };

    /// A Fixed Size implementation of the Array interface.
    /// DEPRECATED! Do not use for new development - use std::array instead.
    ///
    /// Attempts to provide an interface similar to a C array.
    ///
    template <typename T, uint32_t _Capacity>
    class FixedSizeArray : public Array<T>
    {
    public:
        /// Default constructor: All items in the array are all default constructed
        ///
        constexpr FixedSizeArray() = default;

        /// Copy Constructor
        ///
        constexpr FixedSizeArray( const FixedSizeArray& other )
        {
            for ( uint32_t i = 0; i < _Capacity; i++ )
            {
                _items[i] = other._items[i];
            }
        }

        /// Assignment operator
        constexpr FixedSizeArray& operator= ( const FixedSizeArray& other )
        {
            for ( uint32_t i = 0; i < _Capacity; i++ )
            {
                _items[i] = other._items[i];
            }
            return *this;
        }

        /// C-style array constructor.
        /// Copies from the given array.
        /// Note that the array may be temporary.
        /// FixedSizeArray arr({1, 2, 3}); will work.
        ///
        constexpr FixedSizeArray( const T( &items )[_Capacity] )
        {
            for ( uint32_t i = 0; i < _Capacity; i++ )
            {
                _items[i] = items[i];
            }
        }

        /// C-style array constructor with transformer.
        /// Copies from the given array, applying the given transformation to each element.
        /// Note that the array may be a temporary.
        /// FixedSizeArray arr({1, 2, 3}, [](const uint32_t& x)->uint32_t {return x*2;});
        /// will result in the Array being constructed with { 2, 4, 6 }.
        /// PENDING: Cannot be constexpr until Trace is constexpr (C++20)
        ///
        FixedSizeArray( const T( &items )[_Capacity],
                                  typename Array<T>::Transform* ptransform )
        {
            _TRACE_ASSERT_( ptransform != nullptr );
            for ( uint32_t i = 0; i < _Capacity; i++ )
            {
                _items[i] = ptransform( items[i] );
            }
        }

        /// Parameter Pack constructor.
        /// Uses a neat trick to allow usage with initialiser lists
        /// Note that the type must not be a narrowing conversion.
        /// ie with T=uint32_t,
        /// FixedSizeArray arr{1, 2, 3}; won't work, but {1u, 2u, 3u} will.
        ///
        template <typename... U>
        constexpr explicit FixedSizeArray( U... items ) : _items{ items... }
        {
            // This defensive assert was discussed at HLD 22/2/2023. If you have a need for partial initialisation of an array,
            // (which was allowed by the previous behaviour) then bring it up at HLDM!
            static_assert( sizeof...( U ) == _Capacity,
                            "Expected exactly _Capacity arguments when instantiating FixedSizeArray" );
        }

        /// Will TRACE_ASSERT if an attempt is made to read
        /// outside the Capacity.
        /// PENDING: Cannot be constexpr until Trace is constexpr (C++20)
        T& operator[] ( uint32_t i )
        {
            _TRACE_ASSERT_( i < _Capacity );
            return _items[i];
        }

        /// Will TRACE_ASSERT if an attempt is made to read
        /// outside the Capacity.
        /// PENDING: Cannot be constexpr until Trace is constexpr (C++20)
        const T& operator[] ( uint32_t i ) const
        {
            _TRACE_ASSERT_( i < _Capacity );
            return _items[i];
        }

        /// @see Array::Capacity
        ///
        uint32_t Capacity() const override
        {
            return _Capacity;
        }

        /// @see Array::Item
        ///
        T& Item( uint32_t i ) override
        {
            // Equivalent to operator []
            return (*this)[i];
        }

        /// @see Array::Item (const overload)
        ///
        const T& Item( uint32_t i ) const override
        {
            // Equivalent to operator []
            return ( *this )[i];
        }

        /// C++ range-for loop support:

        /// @see Array::begin()
        ///
        T* begin() override
        {
            return &( _items[0] );
        }

        /// @see Array::end()
        ///
        T* end() override
        {
            return &( _items[_Capacity] );
        }

        /// @see Array::begin()
        ///
        const T* begin() const override
        {
            return &( _items[0] );
        }

        /// @see Array::end()
        ///
        const T* end() const override
        {
            return &( _items[_Capacity] );
        }

        /// @see Array::cbegin()
        ///
        const T* cbegin() const override
        {
            return &( _items[0] );
        }

        /// @see Array::cend()
        ///
        const T* cend() const override
        {
            return &( _items[_Capacity] );
        }

        /// Fill with a single value.
        /// Replaces the explicit initial value constructor due to a clash with the Parameter Pack constructor when _Capacity=1.
        ///
        void Fill( T value )
        {
            for ( uint32_t i = 0; i < _Capacity; i++ )
            {
                _items[i] = value;
            }
        }

    protected:
        /// Undefined behaviour if i is outside capacity. Up to the caller to check.
        /// This is the trade-off to make this constexpr, as TRACE_ASSERT cannot be used
        /// in a constexpr function (until C++20).
        ///
        constexpr T& ItemUnchecked( uint32_t i )
        {
            return _items[i];
        }

        /// Undefined behaviour if i is outside capacity. Up to the caller to check.
        /// This is the trade-off to make this constexpr, as TRACE_ASSERT cannot be used
        /// in a constexpr function (until C++20).
        ///
        constexpr const T& ItemUnchecked( uint32_t i ) const
        {
            return _items[i];
        }

    private:
        // Must always be default initialised, if not otherwise initialised in the member initialiser list,
        // for constructors to be constexpr.
        T _items[_Capacity] = {};
    };

}
