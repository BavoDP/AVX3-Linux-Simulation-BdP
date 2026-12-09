/// A first order time stepped filter.
///

// Includes
#include "HamRTime/Utilities/FirstOrderFilter.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE;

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
namespace Utilities
{

    FirstOrderFilter::FirstOrderFilter(float initial) :
        _filteredValue( initial ),
        _maxFilteredValue( initial ),
        _k( 1.0f )
    {
    }

    void FirstOrderFilter::Init(float timeConstant, float sampleTime)
    {
        if ( ( Math::IsFinite( timeConstant ) == false ) ||
             ( Math::IsFinite( sampleTime ) == false ) ||
             ( timeConstant <= sampleTime ) ||
             ( timeConstant == 0.0f ) )
        {
            // PENDING: MLH only really looked at timeConstant == 0 but the above comparison
            // seems correct.  Anything else and k > 1
            _k = 1.0f;
        }
        else
        {
            _k = sampleTime / timeConstant;
        }
    }

    bool FirstOrderFilter::Enabled()
    {
        return ( _k != 1.0f );
    }

    float FirstOrderFilter::Step(float value)
    {
        if ( Math::IsFinite( value ) == false )
        {
            // Ignore this value but return it so that Step(NAN) == NAN
            // but it will recover on the next valid step
            return value;
        }

        _filteredValue = ( 1.0f - _k ) * _filteredValue + _k * value;
        _maxFilteredValue = Math::Max( _filteredValue, _maxFilteredValue );

        return _filteredValue;
    }

    float FirstOrderFilter::StepAngle( float value )
    {
        if ( Math::IsFinite( value ) == false )
        {
            // Ignore this value but return it so that Step(NAN) == NAN
            // but it will recover on the next valid step
            return value;
        }

        // Correct the value to always be the shortest angular distance
        value = _filteredValue + Math::ShortestAngularDistance( _filteredValue, value );
        // This correction can force the filtered value to go beyond the correct range, so wrap it back
        _filteredValue = Math::Wrap( ( 1.0f - _k ) * _filteredValue + _k * value );
        _maxFilteredValue = Math::Max( _filteredValue, _maxFilteredValue );

        return _filteredValue;

    }
}
}
}
