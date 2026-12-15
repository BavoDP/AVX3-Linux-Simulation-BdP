/// Define Quaternion type and operators
///
/// @file   Quaternion.h
/// @date   18/07/18
///

#ifndef __QUATERNION_H__
#define __QUATERNION_H__

// Includes

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Math
{
    /// The four Rotational Axes as specified by the Unit Quaternion
    /// Also known as a Versor
    /// All values in the unit quaternion are scalar (-1.0 to +1.0)
    ///
    struct Quaternion
    {
    public:
        float Qw;
        float Qx;
        float Qy;
        float Qz;
        
        /// Returns the inverse (adjoint) quaternion
        ///
        Quaternion Inverse() const;

        bool operator==( const Quaternion& q2 ) const;

        /// Multiplication operator
        /// Defined as a friend so that we can specify both q1 and q2 as arguments
        ///
        friend Quaternion operator*( const Quaternion& q1, const Quaternion& q2 );

        /// Check for equality with an allowed tolerance
        ///
        static bool Equals( const Quaternion& q1, const Quaternion& q2, float tolerance );
    };
} // namespace Math
} // namespace RTE
} // namespace HamJet

// Global data

// Macros

// Functions

#endif // __QUATERNION_H__
