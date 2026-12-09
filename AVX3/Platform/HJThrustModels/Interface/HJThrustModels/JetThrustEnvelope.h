/// Jet Thrust Envelope
///
/// @file JetThrustEnvelope.h
/// @date 6/3/2018
///

#pragma once

// Includes
#include "HamRTime/Math/Math.h"

namespace HamJet {
namespace Models {
namespace Control
{

// Defines & Macros

// Types

    // Class that represents the Thrust capabilities for one jet
    class JetThrustEnvelope
    {


    public:

        JetThrustEnvelope()
        {
            Reset();
        }

        JetThrustEnvelope( float xAheadMax, float xAsternMax, float yMax )
        {
            Set( xAheadMax, xAsternMax, yMax );
        }

        // The maximum jet thrust achievable in any direction.
        float Max() const { return HamJet::RTE::Math::Max( _xAheadMax, _xAsternMax, _yMax ); }

        // The maximum jet thrust achievable in the ahead direction, xMax
        // This is the maximum thrust achievable for _all_ steering settings (with bucket up)
        // (Full Dead-Ahead Thrust will be greater)
        // in Newtons
        float XAheadMax() const { return _xAheadMax; }
        float XAheadMaxInverse() const { return _xAheadMaxInverse; }

        // The maximum jet thrust in the astern direction (-ve x direction)
        // This is the maximum thrust achievable for _all_ steering settings (with bucket fully down)
        // (Full Dead-Astern Thrust will be greater)
        // This is a positive value
        // in Newtons
        float XAsternMax() const { return _xAsternMax; }
        float XAsternMaxInverse() const { return _xAsternMaxInverse; }

        float XMax( const bool aheadNotAstern ) const { return aheadNotAstern ? XAheadMax() : XAsternMax(); }
        float XMaxInverse( const bool aheadNotAstern ) const { return aheadNotAstern ? XAheadMaxInverse() : XAsternMaxInverse(); }

        // The maximum jet thrust in the port/stbd direction. Although in reality, this is
        // asymmetrical due to deadrise, under this model it is considered symmetrical, and
        // this value is the largest thrust achieveable in both port and starboard directions
        // in Newtons
        float YMax() const { return _yMax; }
        float YMaxInverse() const { return _yMaxInverse; }

        void Set( float xAheadMax, float xAsternMax, float yMax )
        {
            if ( ( xAheadMax != 0.0f ) &&
                 ( xAsternMax != 0.0f ) &&
                 ( yMax != 0.0f ) )
            {
                _xAheadMax = xAheadMax;
                _xAsternMax = xAsternMax;
                _yMax = yMax;

                _xAheadMaxInverse = 1.0f / _xAheadMax;
                _xAsternMaxInverse = 1.0f / _xAsternMax;
                _yMaxInverse = 1.0f / _yMax;
            }
            else
            {
                Reset();
            }
        }

        bool IsFinite() const
        {
            return HamJet::RTE::Math::IsFinite( _xAheadMax ) &&
                   HamJet::RTE::Math::IsFinite( _xAsternMax ) &&
                   HamJet::RTE::Math::IsFinite( _yMax ) &&
                   HamJet::RTE::Math::IsFinite( _xAheadMaxInverse ) &&
                   HamJet::RTE::Math::IsFinite( _xAsternMaxInverse ) &&
                   HamJet::RTE::Math::IsFinite( _yMaxInverse );
        }

        void Reset()
        {
            Set( NAN, NAN, NAN );
        }

    private:

        float _xAheadMax;
        float _xAsternMax;
        float _yMax;

        // Hold onto the inverse of the thrust envelope to reduce
        // computational time at the expense of memory.
        float _xAheadMaxInverse;
        float _xAsternMaxInverse;
        float _yMaxInverse;
    };

// Global data

// Functions

}
}
}
// namespace Control
// namespace Models
// namespace HamJet
