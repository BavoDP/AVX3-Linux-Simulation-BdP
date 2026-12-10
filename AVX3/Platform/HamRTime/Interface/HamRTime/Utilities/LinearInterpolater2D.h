/// LinearInterpolater2D
/// Represents a line graph in a piecewise linear fashion, and provides methods
/// to determine the Y value, given an X value, or to determine the X value,
/// given the Y.
/// Note that this is actually what many other mathematical
/// libraries would call a 1D interpolater, e.g. it describes z = f(x) rather
/// than z = f(x, y) - it's "2D" because it is reversible
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Collections/Array.h"
#include "HamRTime/Utilities/LinearInterpolater1D.h"

namespace HamJet::RTE::Utilities
{

    template <uint8_t Capacity>
    class LinearInterpolater2D : public LinearInterpolater1D<Capacity>
    {
    public:
        /// Default constructor, which leaves the interpolater uninitialised.
        /// Call Init() or one of the other constructors before using other methods on this class
        ///
        LinearInterpolater2D() = default;
        ~LinearInterpolater2D() = default;

        /// A proper constructor, for when you know what you want.
        /// Does not check for monotonicity, but as the data is probably hard-coded
        /// rather than from somewhere unreliable like Parameters or the real world
        /// this shouldn't be a problem.
        /// PENDING: Can be made constexpr with at least C++14
        ///
        explicit LinearInterpolater2D( const Point2D( &points )[Capacity] ) :
            LinearInterpolater1D<Capacity>( points )
        {}

        /// A proper constructor, for when you know what you want, with a transformer.
        /// Does not check for monotonicity, but as the data is probably hard-coded
        /// rather than from somewhere unreliable like Parameters or the real world
        /// this shouldn't be a problem.
        /// PENDING: Can be made constexpr with at least C++14
        ///
        LinearInterpolater2D( const Point2D( &points )[Capacity],
                              HamJet::RTE::Collections::Array<Point2D>::Transform* ptransform ) :
            LinearInterpolater1D<Capacity>( points, ptransform )
        {}

        /// Initialise by copying lookup table from another LinearInterpolater2D instance
        ///
        /// @param  rhs         the LinearInterpolater2D instance to copy
        /// @return ErrorNo     ErrorIllegal if rhs is not initialised.
        ///
        ErrorNo Init( const LinearInterpolater2D& rhs )
        {
            ErrorNo result = LinearInterpolater1D<Capacity>::Init( rhs );
            return result;
        }

        /// Initialise from an array of XY points
        ///
        /// @param points[]     the array of XY points to copy
        /// @param npoints      the number of point in an array
        /// @return ErrorNo     ErrorIllegal if the X axis is not Monotonically increasing,
        ///                                  or, the Y axis is not either Monotonically increasing or decreasing,
        ///                                  or, there are less than 2 elements
        ///
        ErrorNo Init( const Point2D points[], uint8_t npoints )
        {
            ErrorNo status = LinearInterpolater1D<Capacity>::Init( points, npoints );
            if ( status == ErrorOK )
            {
                if ( ( npoints < 2 ) ||
                     !this->AxisIsStrictlyMonotonic( Internal::SelectYValue ) )
                {
                    this->Reset();
                    status = ErrorNo::ErrorIllegal;
                }
            }

            return status;
        }


        /// Lookup an X value, given a Y value
        ///
        /// The Lookup function does linear interpolation between bounding points in the lookup table
        /// Points outside of the table range are clipped to the first or last table entries
        ///
        /// @param valueY   the value to lookup on the Y axis of the lookup table
        ///
        /// @param valueX   on return, the X axis value that results from projecting the specified valueY
        ///                 onto the polyline represented by the lookup table
        ///
        /// @return         ErrorNotInitialised or ErrorOK
        ///
        ErrorNo XFromY( float valueY, float& valueX ) const
        {
            if ( !this->IsInitialised() )
            {
                return ErrorNotInitialised;
            }

            // From Y, to X
            const auto window = this->WindowBoundingValue( valueY, Internal::SelectYValue );
            valueX = window.Interpolate( valueY, Internal::SelectYValue, Internal::SelectXValue );

            return ErrorOK;
        }

        ErrorNo SetPointY( uint8_t index, float y )
        {
            ErrorNo status = LinearInterpolater1D<Capacity>::SetPointY( index, y );
            if ( status == ErrorOK )
            {
                if ( !this->AxisIsStrictlyMonotonic( Internal::SelectYValue ) )
                {
                    this->Reset();
                    status = ErrorNo::ErrorIllegal;
                }
            }

            return status;
        }


    private:
        LinearInterpolater2D( const LinearInterpolater2D& rhs ) = delete;
        LinearInterpolater2D( const LinearInterpolater2D&& rhs ) = delete;
        LinearInterpolater2D& operator=( const LinearInterpolater2D& rhs ) = delete;
        LinearInterpolater2D& operator=( const LinearInterpolater2D&& rhs ) = delete;
    };

}
