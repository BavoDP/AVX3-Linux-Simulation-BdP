/// A simple change filter that filters out noise within the tolerance.

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Math/Arithmetic.h"

// Defines

// Types

namespace HamJet::RTE::Utilities
{
template<typename T>
class ChangeFilter
{
public:
    ChangeFilter() = delete;

    ChangeFilter( T initialValue, T changeThreshold ) :
        _filteredValue( initialValue ),
        _ChangeThreshold( changeThreshold )
    {
    }

    /// User defined conversion operator
    ///
    operator T () const
    {
        return _filteredValue;
    }

    /// User defined assignment operator
    ///
    void operator = ( const T& setValue ) {
        _filteredValue = setValue;
    }

    /// Update the value
    ///
    void Update( T newValue )
    {
        if ( !HamJet::RTE::Math::EqualsExclusive( newValue, _filteredValue, _ChangeThreshold ) )
        {
            _filteredValue = newValue;
        }
    }

private:
    T _filteredValue;
    const T _ChangeThreshold;
};
}