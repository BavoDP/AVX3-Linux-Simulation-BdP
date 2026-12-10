#pragma once
#include <stdint.h>

namespace AVX3
{
    /// ErrorData returned by IsPresent functions
    ///
    struct ErrorData
    {
        bool IsActive = false;
        // This is sized to be big enough for any error sub-code currently in use
        // This is larger than it needs to be in many cases, but this struct is only used to
        // pass data and is not stored. Could be optimised by re-ordering the arguments to take
        // advantage of struct packing, or making it a template class on the SubCode type,
        // but either of those would require significant code change for little benefit.
        uint16_t SubCode = 0;
        bool MoreToCheck = false;

        bool operator==( const ErrorData& other ) const
        {
            return ( ( IsActive == other.IsActive ) &&
                     ( SubCode == other.SubCode ) &&
                     ( MoreToCheck == other.MoreToCheck ) );
        }
    };
}

