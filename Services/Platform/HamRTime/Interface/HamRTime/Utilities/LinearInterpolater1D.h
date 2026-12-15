/// LinearInterpolater1D
/// Represents a line graph in a piecewise linear fashion, and provides methods
/// to determine the Y value, given an X value. If you need to be able to also
/// determine X given Y, use LinearInterpolater2D
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Collections/Array.h"
#include "HamRTime/Utilities/Point2D.h"

namespace HamJet::RTE::Utilities
{
    namespace Internal
    {
        // To avoid repeating the same code for handling X and Y lookups this function is used throughout the implementation.
        // One of these functions must be provided.
        using SelectValueFromPoint = float( const Point2D& );
        static float SelectXValue( const Point2D& point ) { return point.X; }
        static float SelectYValue( const Point2D& point ) { return point.Y; }

        // This is in an Internal namespace rather than as a protected nested class to avoid code-size bloat.
        // This does not depend on any template parameters of the interpolater.
        struct PointPair
        {
            const Point2D& First;
            const Point2D& Second;

            float Interpolate( float from, SelectValueFromPoint& selectFrom, SelectValueFromPoint selectTo ) const
            {
                // Cache the selectFrom values to avoid repeated calls, but not the selectTo values as these will
                // only ever be obtained once each, depending on the branch.
                const float firstFrom = selectFrom( First );
                const float secondFrom = selectFrom( Second );

                // "from" is not guaranteed to be inside this PointPair, so we need to clamp for that case.
                // There's also no need to interpolate if it's exactly equal to one of the Point's "from" values as well.
                if ( ( from <= firstFrom ) && ( from <= secondFrom ) )
                {
                    // Clip at the low limit of the pair
                    return ( firstFrom <= secondFrom ) ? selectTo( First ) : selectTo( Second );
                }
                else if ( ( from >= firstFrom ) && ( from >= secondFrom ) )
                {
                    // Clip at the high limit of the pair
                    return ( firstFrom >= secondFrom ) ? selectTo( First ) : selectTo( Second );
                }
                else if ( const float span = secondFrom - firstFrom;
                          span == 0 )
                {
                    // This should never happen due to the strict monotonicity requirement,
                    // however if it does don't crash on dividing by zero...
                    return selectTo( First );
                }
                else
                {
                    // Perform a linear interpolation across this pair
                    return selectTo( First ) + ( from - firstFrom ) * ( selectTo( Second ) - selectTo( First ) ) / span;
                }
            }

            bool IsStrictlyDifferent( SelectValueFromPoint& select ) const
            {
                return select( First ) != select( Second );
            }

            bool IsInTheSameDirection( const PointPair& other, SelectValueFromPoint& select )
            {
                const bool isIncreasing = select( First ) < select( Second );
                const bool otherIsIncreasing = select( other.First ) < select( other.Second );
                return ( isIncreasing == otherIsIncreasing );
            }
        };
    }

    template <uint8_t Capacity>
    class LinearInterpolater1D
    {
    public:
        /// Default constructor, which leaves the interpolater uninitialised.
        /// Call Init() or one of the other constructors before using other methods on this class
        ///
        LinearInterpolater1D() = default;
        ~LinearInterpolater1D() = default;

        /// A proper constructor, for when you know what you want.
        /// Does not check for monotonicity, but as the data is probably hard-coded
        /// rather than from somewhere unreliable like Parameters or the real world
        /// this shouldn't be a problem.
        /// PENDING: Can be made constexpr with at least C++14
        ///
        explicit LinearInterpolater1D( const Point2D( &points )[Capacity] ) :
            _points( points ),
            _npoints( Capacity )
        {}

        /// A proper constructor, for when you know what you want, with a transformer.
        /// PENDING: Can be made constexpr with at least C++14
        ///
        LinearInterpolater1D( const Point2D( &points )[Capacity],
                              HamJet::RTE::Collections::Array<Point2D>::Transform* ptransform ) :
            _points( points, ptransform ),
            _npoints( Capacity )
        {}

        /// Initialise by copying lookup table from another LinearInterpolater1D instance
        ///
        /// @param  rhs         the LinearInterpolater1D instance to copy
        /// @return ErrorNo     ErrorIllegal if rhs is not initialised.
        ///
        ErrorNo Init( const LinearInterpolater1D& rhs )
        {
            if ( !rhs.IsInitialised() )
            {
                return ErrorIllegal;
            }

            return Init( rhs._points.begin(), rhs._npoints );
        }


        /// Initialise from an array of XY points
        ///
        /// @param points[]     the array of XY points to copy
        /// @param npoints      the number of point in an array
        /// @return ErrorNo     ErrorIllegal if there are less than 2 elements
        ///
        ErrorNo Init( const Point2D points[], uint8_t npoints )
        {
            // Should have something of merit in it.
            // NOTE: Previously required at least 2.
            if ( npoints < 1 )
            {
                Reset();
                return ErrorNo::ErrorIllegal;
            }

            // Should fit!
            if ( Capacity < npoints )
            {
                Reset();
                return ErrorNo::ErrorIllegal;
            }

            _npoints = npoints;
            for ( uint32_t i = 0; i < _npoints; i++ )
            {
                _points[i] = points[i];
            }

            if ( !AxisIsStrictlyMonotonic( Internal::SelectXValue ) )
            {
                Reset();
                return ErrorNo::ErrorIllegal;
            }

            return ErrorNo::ErrorOK;
        }

        bool IsInitialised() const
        {
            return ( _npoints > 0 );
        }

        uint32_t Count() const
        {
            return _npoints;
        }

        void Reset()
        {
            _npoints = 0;
        }

        /// Change the y value of a point
        ///
        ErrorNo SetPointY( uint8_t index, float y )
        {
            if ( !IsInitialised() || index >= _npoints )
            {
                return ErrorNo::ErrorInvalid;
            }
            _points[index].Y = y;
            // No checks needed - LinearInterpolator1D has no requirements on monotocity of y values
            return ErrorNo::ErrorOK;
        }

        /// Lookup a Y value, given an X value
        ///
        /// The Lookup function does linear interpolation between bounding points in the lookup table
        /// Points outside of the table range are clipped to the first or last table entries.
        ///
        /// In the case only one {X, Y} point was specified, this is instead treated as a step:
        /// x values before X will result in y values of 0, and including and after X will result in Y.
        ///
        /// The default behaviour of treating it like a fixed value would have also been a valid choice,
        /// however this way means that both a fixed value and a step function can both be represented by
        /// a single point (a fixed value is just a step function at X=Minimum).
        /// This can be used to save bytes in Node Records, and simplifies specifying the simplest curves.
        /// The choice of a step up at x=X, from y=0 to y=Y, is arbitary: it would have been equally valid to
        /// define it as a step down from y=Y to y=0 instead. However, as Y is usually increasing in X for
        /// the sorts of things we're usually modelling, stepping up seemed the more useful definition.
        ///
        /// @param valueX   the value to lookup on the X axis of the lookup table
        ///
        /// @param valueY   on return, the Y axis value that results from projecting the specified
        ///                 valueX onto the polyline represented by the lookup table
        ///
        /// @return         ErrorNotInitialised or ErrorOK
        ///
        ErrorNo YFromX( float valueX, float& valueY ) const
        {
            if ( !IsInitialised() )
            {
                return ErrorNotInitialised;
            }
            // Special case for _npoints = 1. If we attempt to find the WindowBoundingValue,
            // we will get a window with two identical points.
            // Interpolating that Window will give us a fixed value, which is not how we've defined
            // single point lookups to work. Instead, a single point lookup represents a step from
            // 0 to Y at that point.
            if ( _npoints == 1 )
            {
                valueY = ( valueX < _points[0].X ) ? 0.0f : _points[0].Y;
                return ErrorOK;
            }

            // From X, to Y:
            const auto window = WindowBoundingValue( valueX, Internal::SelectXValue );
            valueY = window.Interpolate( valueX, Internal::SelectXValue, Internal::SelectYValue );
            return ErrorOK;
        }

        ErrorNo FindMaximumYPoint( Point2D& max ) const
        {
            if ( !IsInitialised() || _npoints == 0 )
            {
                return ErrorNotInitialised;
            }

            max = Point2D { _points[0].X, _points[0].Y };
            for ( uint32_t i = 1; i < _npoints; i++ )
            {
                if ( _points[i].Y > max.Y )
                {
                    max.Y = _points[i].Y;
                    max.X = _points[i].X;
                }
            }
            return ErrorOK;
        }

        const Point2D& operator[] ( uint8_t index ) const
        {
            if ( !IsInitialised() )
            {
                // You get what you deserve...
                return _points[0];
            }
            if ( index < _npoints )
            {
                return _points[index];
            }
            return _points[_npoints - 1];
        }

    protected:
        // This does not modify the lookup in any way, everything must have already been set at this point
        bool AxisIsStrictlyMonotonic( Internal::SelectValueFromPoint& select ) const
        {
            const auto entireTable = EntireTable();

            for ( uint_fast8_t i = 0; i < WindowCount(); i++ )
            {
                auto window = Window( i );
                // X Axis must be strictly monotonic (ie each Window must be increasing or decreasing in the same way as the entire table),
                // and no two points can have the same X values:
                if ( !window.IsInTheSameDirection( entireTable, select ) ||
                     !window.IsStrictlyDifferent( select ) )
                {
                    return false;
                }
            }

            // All checks out...
            return true;
        }

        // This will return a PointPair that bounds the given value in the given axis,
        // or the entire span of the table if the value is not bound by any window.
        // Should never be called when not Initialised
        Internal::PointPair WindowBoundingValue( float value, Internal::SelectValueFromPoint& select ) const
        {
            // search through the table for values that bound valueX
            // this is just a linear search for now, but could be changed to binary search if _npoints becomes large in any use cases
            for ( uint_fast8_t i = 0; i < WindowCount(); i++ )
            {
                const auto window = Window( i );
                // On a number line, is the value bounded by this window (no matter whether the First is lower or higher than the Second)?
                if ( ( ( value >= select( window.First ) ) && ( value <= select( window.Second ) ) ) ||
                     ( ( value <= select( window.First ) ) && ( value >= select( window.Second ) ) ) )
                {
                    return window;
                }
                // else: Keep looking
            }

            // Couldn't find any window that bounds the value, return a window covering the entire table instead.
            // The PointPair Interpolate will then just clamp to one end of the whole table, which is exactly what we want.
            return EntireTable();
        }

    private:
        // Should never be called when not Initialised, but will return a pair of the first point in this case
        Internal::PointPair EntireTable() const
        {
            return IsInitialised() ? Internal::PointPair{ _points[0], _points[_npoints - 1] } : Internal::PointPair{ _points[0], _points[0] };
        }

        // Should never be called when not Initialised, but will return 0 in this case
        uint32_t WindowCount() const { return IsInitialised() ? ( _npoints - 1 ) : 0; }

        // Unsafe: Does not repeat the check for WindowCount and will read out of bounds if given a bad index.
        // This is kept private and only used inside for (uint32_t i=0; i<WindowCount(); i++) loops.
        Internal::PointPair Window( uint_fast8_t index ) const
        {
            return { _points[index], _points[index + 1] };
        }

        LinearInterpolater1D( const LinearInterpolater1D& rhs ) = delete;
        LinearInterpolater1D( const LinearInterpolater1D&& rhs ) = delete;
        LinearInterpolater1D& operator=( const LinearInterpolater1D& rhs ) = delete;
        LinearInterpolater1D& operator=( const LinearInterpolater1D&& rhs ) = delete;

        HamJet::RTE::Collections::FixedSizeArray<Point2D, Capacity> _points;
        // number of elements in _points. _npoints will be <= Capacity
        // _npoints == 0 represents uninitialised class
        uint32_t _npoints = 0;
    };

}
