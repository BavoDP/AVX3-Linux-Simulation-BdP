/// Define Quaternion type and operators
///
/// @file   Quaternion.cpp
/// @date   18/07/18
///

// Includes
#include "HamRTime/Math/Quaternion.h"
#include "HamRTime/Math/Arithmetic.h"


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Math
{
    bool Quaternion::operator==( const Quaternion & q2 ) const
    {
        return ( this->Qw == q2.Qw ) && ( this->Qx == q2.Qx ) && ( this->Qy == q2.Qy ) && ( this->Qz == q2.Qz );
    }

    Quaternion Quaternion::Inverse() const
    {
        // Inverting a quaternion is just a case of multiplying the
        // imaginary (qx, qy, qz) components by -1 and dividing by the magnitude squared.
        float magnitudeSquared = Qw*Qw + Qx*Qx + Qy*Qy + Qz*Qz;
        return Quaternion{ Qw/magnitudeSquared, -1.0f * Qx/magnitudeSquared, -1.0f * Qy/magnitudeSquared, -1.0f * Qz/magnitudeSquared };
    }

    Quaternion operator*( const Quaternion& q1, const Quaternion& q2 )
    {
        Quaternion qr;
        qr.Qw  = q1.Qw*q2.Qw - q1.Qx*q2.Qx - q1.Qy*q2.Qy - q1.Qz*q2.Qz;
        qr.Qx  = q1.Qw*q2.Qx + q1.Qx*q2.Qw + q1.Qy*q2.Qz - q1.Qz*q2.Qy;
        qr.Qy  = q1.Qw*q2.Qy - q1.Qx*q2.Qz + q1.Qy*q2.Qw + q1.Qz*q2.Qx;
        qr.Qz  = q1.Qw*q2.Qz + q1.Qx*q2.Qy - q1.Qy*q2.Qx + q1.Qz*q2.Qw;
        return qr;
    }

    bool Quaternion::Equals( const Quaternion& q1, const Quaternion& q2, float tolerance )
    {
        return ( Math::Equals( q1.Qx, q2.Qx, tolerance ) &&
                 Math::Equals( q1.Qy, q2.Qy, tolerance ) &&
                 Math::Equals( q1.Qy, q2.Qy, tolerance ) &&
                 Math::Equals( q1.Qy, q2.Qy, tolerance ) );
    }

} // namespace Math
} // namespace RTE
} // namespace HamJet
