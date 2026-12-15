/// A boolean lookup that represents a map from FromT to bool.
/// Inspired by Lookup but a lot simpler as there is no need to do any interpolation.
///
/// The points passed at construction time represent whether the result at that X is true or false,
/// and are considered to remain valid in increasing X until another point is encountered - in other words, the
/// result at a given X is defined by whether the last point in X was true or false - except for the very
/// first point, which represents the state at all X values before it as well, due to the clamping behaviour
/// The set of points the BooleanLookup is initialised with must be monotonic and increasing in X.
/// The returned value clamps to the first/last point for out-of-range values of X.
///
/// For example, given a set of points:
/// {
///     { 1, true },
///     { 10, false },
///     { 20, true }
///     { 50, false }
/// }
///
/// Get will return:
///  - true for X < 10 (including < 1)
///  - false for 10 <= X < 20
///  - true for 20 <= X < 50
///  - false for X >= 50 (up to the maximum of FromT)
///  - std::nullopt if FromT is not in range for the type, or if the lookup is not correctly initialised
///
/// There is no requirement that subsequent points have different Y values
///

#pragma once

#include <stdint.h>
#include <type_traits>
#include "HamRTime/Collections/Span.h"
#include "HamRTime/Diagnostics/Debug.h"

namespace HamJet::Data::Utilities
{
    template<typename FromT, uint32_t Capacity>
    class BooleanLookup
    {
    public:
        struct Point
        {
            FromT X;
            bool Y;
        };

        using Table = Point[Capacity];

        static constexpr auto TableCapacity = Capacity;

        // Default constructor leaves the LinearInterpolater empty. All calls to Get will return ToT::Error.
        BooleanLookup() : _isValid{ false }, _nPoints{ 0 } {}

        // Fixed size constructor
        explicit BooleanLookup( const Table& points ) :
            BooleanLookup( HamJet::RTE::Collections::Span{ &points[0], &points[Capacity] } )
        {}

        // Arbitrary size constructor
        template<uint32_t N>
        explicit BooleanLookup( const Point (&points)[N] ) :
            BooleanLookup( HamJet::RTE::Collections::Span{ &points[0], &points[N] } )
        {
            static_assert( N <= Capacity,
                           "Point array is too large for the BooleanLookup. Do you need the dynamic size constructor instead?" );
        }

        // Dynamic size constructor.
        // Prefer the Fixed or Arbitrary size constructor over this one where possible, as the count will be statically checked.
        // Passing a count greater than Capacity will result in truncation.
        BooleanLookup( const Point* ppoints, uint32_t count ) :
            BooleanLookup( HamJet::RTE::Collections::Span{ &ppoints[0], &ppoints[count] } )
        {}


        /// Generic Span constructor
        /// Note that this is a Span of Ts, rather than just a Span of Points.
        /// This will of course work with Points, but also allows usage of any arbitrary struct that is structurally equivalent to a Point.
        /// IE, any struct that has two fields, the first of type FromT and the second of type ToT.
        /// Passing a Span with more elements than Capacity will result in truncation.
        template<typename T>
        BooleanLookup( HamJet::RTE::Collections::Span<const T*> points ) :
            _isValid( false ),
            _nPoints( 0 ),
            _points()
        {
            for ( const auto& point : points )
            {
                // Use a structured binding to extract the arbitrary point data without needing to name the fields
                const auto& [x, y] = point;

                static_assert( std::is_same_v< typename std::decay_t<decltype( x )>, FromT> );
                static_assert( std::is_same_v< typename std::decay_t<decltype( y )>, bool> );

                if ( !HamJet::Types::IsInRange( x ) )
                {
                    // break out and set _nPoints = 0, forcing an invalid state
                    _nPoints = 0;
                    break;
                }
                else if ( _nPoints >= Capacity )
                {
                    // Truncate here. Ideally the possibility of hitting this should be statically checked by the calling code.
                    break;
                }
                else
                {
                    _points.X[_nPoints] = x;
                    _points.Y[_nPoints] = y;
                    _nPoints++;
                }
            }

            // One point is valid - we'll just return the same value for all inputs
            _isValid = ( _nPoints > 0 );
        }

        // Copy constructor
        BooleanLookup( const BooleanLookup& other ) = default;

        // Copy assignment operator
        BooleanLookup& operator=( const BooleanLookup& other ) = default;

        bool IsValid() const { return _isValid; }

        // Returns std::nullopt is FromT is not in-range or the lookup is not properly initialised.
        // If value is out of the range of the lookup will clamp to the first or last value.
        std::optional<bool> Get( FromT value ) const
        {
            if ( !HamJet::Types::IsInRange( value ) ||
                 !IsValid() )
            {
                // Invalid request or not initialised
                return {};
            }
            if ( value < _points.X[0] )
            {
                // Out-of-range low: clamp to the first point
                return _points.Y[0];
            }
            if ( value >= _points.X[_nPoints - 1] )
            {
                // Out-of-range high: clamp to the last point
                return _points.Y[_nPoints - 1];
            }
            for ( uint32_t i = 0; i < _nPoints - 1; ++i )
            {
                // We know X is in-range - find the point immediately preceding or equal to X
                if ( value >= _points.X[i] && value < _points.X[i + 1] )
                {
                    return _points.Y[i];
                }
            }
            // Should have returned by now!
            _DEBUG_ASSERT_( false );
            return {};
        }

    private:
        bool _isValid;
        uint32_t _nPoints;

        // Storing the points internally like this rather than as Table[Capacity] is more efficient
        // due to alignment and can save significant memory for certain FromT types.
        struct InternalTable
        {
            FromT X[Capacity];
            bool Y[Capacity];
        } _points;
    };
}

