/// A matrix is a rectangular array of numbers or other mathematical objects
/// for which operations such as addition and multiplication are defined.
///
/// This depends on CwMtx, and the goal is to abstract this away.
/// For this reason this header should only be included in .cpp files to
/// avoid polluting the rest of the code with CwMtx.
///
/// PENDING: This namespace is only in HJThrustModels as this is the lowest level library
/// that needs it, and the only other use is Advanced Controls in the ACU, which uses HJThrustModels.
/// There may be a better place to put this in future.
///
/// @file   Matrices.h
/// @date   12/04/2018
///

/// Slightly different header guard to error on multiple includes, as this should only be included once
/// per Translation Unit (otherwise it's definitely polluting the rest of the code).
/// Won't catch them all but it will catch some.
#ifdef __MATRICES_H__
#error "This file should only be included from .cpp files!"
#else
#define __MATRICES_H__

// Includes
#include "HamRTime/Math/Math.h"

#include "stat_matrix.h"
#include "stat_smatrix.h"
#include "stat_vector.h"
#include "stat_svector.h"

// Types
namespace HamJet {
namespace Models {
namespace Control
{
    typedef CwMtx::CWTSVector<2, float> Vector2;
    typedef CwMtx::CWTSSpaceVector<float> Vector3;
    typedef CwMtx::CWTSVector<4, float> Vector4;

    typedef CwMtx::CWTSSpaceVector<double> DoubleVector3;

    typedef CwMtx::CWTSMatrix<2, 1, float> Matrix21;
    typedef CwMtx::CWTSMatrix<2, 3, float> Matrix23;
    typedef CwMtx::CWTSSquareMatrix<3, float> Matrix33;
    typedef CwMtx::CWTSMatrix<4, 3, float> Matrix43;

    /// Convert from a traditional setup into a marine X-ahead / Y-to-
    /// starboard / Z-down orientation.
    /// The returned matrix will be a rotation matrix.
    ///
    Matrix33 ToDirectionCosineMatrix( Vector3 rollPitchYaw );

    /// Convert from a traditional setup into a marine X-ahead / Y-to-
    /// starboard / Z-down orientation, then take the inverse.
    ///
    Matrix33 ToInverseDirectionCosineMatrix( Vector3 rollPitchYaw );

    /// This is the Hadamard Product obtained by multiplying the elements of two vectors one by one.
    /// This is NOT the cross product, the dot product, or any other form of vector/matrix multiplication!
    /// This is therefore very, very different to left = ( left * right)
    /// MATLAB expresses this as left = ( left .* right )
    ///
    template <uint32_t R, class T>
    void MultiplyElements( CwMtx::CWTSVector<R, T>& left, const CwMtx::CWTSVector<R, T>& right )
    {
        for ( uint_fast8_t i = 0; i < R; i++ )
        {
            left[i] *= right[i];
        }
    }

    /// Check whether the elements of a vector of floats are all finite.
    /// Not called IsFinite as a finite vector refers to the number of rows being finite!
    ///
    template <uint32_t R, class T>
    bool ElementsAreFinite( const CwMtx::CWTSVector<R, T>& vector )
    {
        bool isFinite = true;

        for ( uint_fast8_t i = 0; ( i < R ) && ( isFinite ); i++ )
        {
            isFinite = HamJet::RTE::Math::IsFinite( vector[i] );
        }

        return isFinite;
    }

    /// Subtract a vector of floats from a vector of doubles, returning a vector of doubles.
    /// Should be used when the result still needs high precision, but the error is small.
    /// Supports any two vector classes as long as they have the same dimensions.
    ///
    template <uint32_t R>
    CwMtx::CWTSVector<R, double> Subtract( const CwMtx::CWTSVector<R, double>& first, const CwMtx::CWTSVector<R, float>& second )
    {
        CwMtx::CWTSVector<R, double> result;
        for ( uint_fast8_t i = 0; ( i < R ); i++ )
        {
            result[i] = first[i] - second[i];
        }
        return result;
    }

    /// Subtract two vectors of doubles, returning a vector of floats.
    /// Should be used when there are two high-precision numbers with small difference.
    /// Supports any two vector classes as long as they have the same dimensions.
    ///
    template <uint32_t R>
    CwMtx::CWTSVector<R, float> Subtract( const CwMtx::CWTSVector<R, double>& first, const CwMtx::CWTSVector<R, double>& second )
    {
        CwMtx::CWTSVector<R, float> result;
        for ( uint_fast8_t i = 0; ( i < R ); i++ )
        {
            result[i] = static_cast<float>( first[i] - second[i] );
        }
        return result;
    }

} // namespace Control
} // namespace Models
} // namespace HamJet

#endif // __MATRICES_H__
