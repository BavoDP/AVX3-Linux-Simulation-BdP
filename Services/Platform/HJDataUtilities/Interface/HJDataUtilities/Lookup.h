/// A type-safe lookup. Built on-top of LinearInterpolaters, with the goal
/// of being easier and safer to use (no need to remember which value is X or Y).
///

#pragma once

#include <stdint.h>
#include <type_traits>
#include "HamRTime/Utilities/LinearInterpolater2D.h"
#include "HamRTime/Collections/Span.h"
#include "Convert.h"

namespace HamJet::Data::Utilities
{
    // Do not use this namespace directly, useful Lookup implementations are provided below
    namespace Internal
    {
        // Get interpolated values of ToT from values of FromT, with a table of the given capacity
        template<typename FromT, typename ToT, uint32_t Capacity, typename InterpolaterT>
        class Lookup
        {
        public:
            struct Point
            {
                FromT X;
                ToT Y;
            };

            using Table = Point[Capacity];
            // Transform from an arbitrary value to a Lookup Point
            template<typename T>
            using Transform = Point( const T& );

            static constexpr auto TableCapacity = Capacity;

            // Default constructor leaves the LinearInterpolater empty. All calls to Get will return ToT::Error.
            Lookup() = default;

            // Fixed size constructor
            explicit Lookup( const Table& points ) :
                Lookup( HamJet::RTE::Collections::Span{ &points[0], &points[Capacity] } )
            {}

            // Arbitrary size constructor
            template<uint32_t N>
            explicit Lookup( const Point (&points)[N] ) :
                Lookup( HamJet::RTE::Collections::Span{ &points[0], &points[N] } )
            {
                static_assert( N <= Capacity,
                               "Point array is too large for the Lookup. Do you need the dynamic size constructor instead?" );
            }

            // Dynamic size constructor.
            // Prefer the Fixed or Arbitrary size constructor over this one where possible, as the count will be statically checked.
            Lookup( const Point* ppoints, uint32_t count ) :
                Lookup( HamJet::RTE::Collections::Span{ &ppoints[0], &ppoints[count] } )
            {}


            /// Generic Span constructor
            /// Note that this is a Span of Ts, rather than just a Span of Points.
            /// This will of course work with Points, but also allows usage of any arbitrary struct that is structurally equivalent to a Point.
            /// IE, any struct that has two fields, the first of type FromT and the second of type ToT.
            template<typename T>
            Lookup( HamJet::RTE::Collections::Span<const T*> points ) :
                _data()
            {
                uint32_t count = 0;

                HamJet::RTE::Utilities::Point2D floatingPoints[Capacity]{};
                for ( const auto& point : points )
                {
                    // Use a structured binding to extract the arbitrary point data without needing to name the fields
                    const auto& [x, y] = point;

                    static_assert( std::is_same_v< typename std::decay_t<decltype( x )>, FromT> );
                    static_assert( std::is_same_v< typename std::decay_t<decltype( y )>, ToT> );

                    // Some interpolaters can actually handle ToFloat converting OOR to NaN, and then allow interpolation except
                    // where NaN is involved. To ensure visibility of this failure mode (rather than
                    // a surprising failure during actual operation), and to ensure consistent behaviour, check here.
                    if ( !HamJet::Types::IsInRange( x ) ||
                         !HamJet::Types::IsInRange( y ) )
                    {
                        // break out of this constructor before initialising the interpolater, leaving it in a default state
                        return;
                    }
                    else if ( count >= Capacity )
                    {
                        // Truncate here. Ideally the possibility of hitting this should be statically checked by the calling code.
                        break;
                    }
                    else
                    {
                        floatingPoints[count++] =
                        {
                            Convert::ToFloat( x ),
                            Convert::ToFloat( y )
                        };
                    }
                }

                _data.Init( floatingPoints, count );
            }

            // Copy constructor
            Lookup( const Lookup& other )
            {
                // The call to Reset is necessary because if other._data is uninitialised
                // the call to Init will take no action
                _data.Reset();
                _data.Init( other._data );
            }

            // Copy assignment operator
            Lookup& operator=( const Lookup& other )
            {
                // The call to Reset is necessary because if other._data is uninitialised
                // the call to Init will take no action
                _data.Reset();
                _data.Init( other._data );
                return *this;
            }

            bool IsValid() const { return _data.IsInitialised(); }

            /// Two Lookups are equal only if they are both valid and contain exactly the same points.
            bool operator==( const Lookup& other ) const
            {
                if ( !IsValid() || !other.IsValid() )
                {
                    return false;
                }

                const uint32_t count = _data.Count();
                if ( count != other._data.Count() )
                {
                    return false;
                }

                for ( uint32_t i = 0; i < count; i++ )
                {
                    const auto& point = _data[static_cast<uint8_t>( i )];
                    const auto& otherPoint = other._data[static_cast<uint8_t>( i )];
                    if ( ( point.X != otherPoint.X ) || ( point.Y != otherPoint.Y ) )
                    {
                        return false;
                    }
                }

                return true;
            }

            bool operator!=( const Lookup& other ) const { return !( *this == other ); }

            // Returns ToT::Error in case of failure.
            ToT Get( FromT value ) const
            {
                if ( !HamJet::Types::IsInRange( value ) )
                {
                    return ToT::Error;
                }

                float y = NAN;
                if ( ErrorNo result = _data.YFromX( Convert::ToFloat( value ), y );
                     result != ErrorNo::ErrorOK )
                {
                    return ToT::Error;
                }

                return Convert::FloatTo<ToT>( y );
            }

            // Returns FromT::Error in case of failure.
            FromT GetInverse( ToT value ) const
            {
                if ( !HamJet::Types::IsInRange( value ) )
                {
                    return FromT::Error;
                }

                float x = NAN;
                if ( ErrorNo result = _data.XFromY( Convert::ToFloat( value ), x );
                     result != ErrorNo::ErrorOK )
                {
                    return FromT::Error;
                }

                return Convert::FloatTo<FromT>( x );
            }

            ErrorNo SetToPoint( uint8_t index, ToT y )
            {
                return _data.SetPointY( index, Convert::ToFloat( y ) );
            }

            /// If you are just going to convert the result to a float anyway, using this function may allow for a higher precision
            /// and avoid unnecessary conversions.
            /// Still pretty type-safe as it still requires the correct FromT.
            /// Returns NAN in case of failure.
            ///
            float GetAsFloat( FromT value ) const
            {
                float y = NAN;
                if ( HamJet::Types::IsInRange( value ) )
                {
                    // Assume the interpolater doesn't set y on failure
                    ( void )_data.YFromX( Convert::ToFloat( value ), y );
                }
                return y;
            }

        protected:
            InterpolaterT _data;
        };
    }

    // Get interpolated values of ToT from values of FromT, with a table of the given capacity
    template<typename FromT, typename ToT, uint32_t Capacity>
    using OneWayLookup = Internal::Lookup<FromT, ToT, Capacity, HamJet::RTE::Utilities::LinearInterpolater1D<Capacity>>;

    // Get interpolated values of ToT from values of FromT, with a table of the given capacity,
    // Or values of FromT from ToT using an inverse lookup.
    template<typename FromT, typename ToT, uint32_t Capacity>
    class BidirectionalLookup : public Internal::Lookup<FromT, ToT, Capacity, HamJet::RTE::Utilities::LinearInterpolater2D<Capacity>>
    {
    public:
        // Base class alias because it's long and used more than once
        using Base = Internal::Lookup<FromT, ToT, Capacity, HamJet::RTE::Utilities::LinearInterpolater2D<Capacity>>;

        // Inherit all constructors from the base:
        using Base::Lookup;

        /// If a Lookup is thought of as a kind of transfer function, then inverting the function
        /// means treating the Output as the Input and getting the Input as the Output.
        /// This is what we're doing here and is the extra feature enabled by a bidirectional lookup.
        /// Returns FromT::Error in case of failure.
        ///
        FromT InvertedGet( ToT value ) const
        {
            if ( !HamJet::Types::IsInRange( value ) )
            {
                return FromT::Error;
            }

            float x = NAN;
            if ( ErrorNo result = Base::_data.XFromY( Convert::ToFloat( value ), x );
                 result != ErrorNo::ErrorOK )
            {
                return FromT::Error;
            }

            return Convert::FloatTo<FromT>( x );
        }

        /// If you are just going to convert the result to a float anyway, using this function may allow for a higher precision
        /// and avoid unnecessary conversions.
        /// Still pretty type-safe as it still requires the correct FromT.
        /// Returns NAN in case of failure.
        ///
        float InvertedGetAsFloat( ToT value ) const
        {
            float x = NAN;
            if ( HamJet::Types::IsInRange( value ) )
            {
                // Assume the interpolater doesn't set y on failure
                ( void )Base::_data.XFromY( Convert::ToFloat( value ), x );
            }
            return x;
        }
    };
}

