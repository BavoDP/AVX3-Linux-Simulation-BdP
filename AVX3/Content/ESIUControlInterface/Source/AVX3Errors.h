/// Functions used internally to the Code-Gen AVX3ErrorCheckers implementation.
///

#pragma once

#include "Cyclers.h"
#include "ElectricalSystemFaultCache.h"
#include "AVX3SystemTracking/NodeTracker.h"

namespace AVX3::AVX3Errors
{
    namespace Internal
    {
        inline AVX3::ElectricalSystemFaultCache Cache;
    }

    // Must be populated at the start of each cycle:
    static void Init()
    {
        Internal::Cache = AVX3::ElectricalSystemFaultCache{ HamJet::SystemAccess::AVX3::NodeTracker::Nodes() };
    }

    // This is here just so code-gen can treat these Errors identically to the others:
    struct Cycler
    {
        AVX3::ElectricalSystemSubCode ErrorSubCode() const
        {
            return Internal::Cache.LocalSubCode();
        }

        bool Next() { return false; }
    };

    inline const AVX3::ElectricalSystemFaultCache* Find( const Cycler& cycler )
    {
        // Ignore the cycler totally for AVX3
        return &Internal::Cache;
    }

    inline const AVX3::ElectricalSystemFaultCache* Find( const ElectricalSystemCycler& cycler )
    {
        // Ignore the cycler totally for AVX3
        return &Internal::Cache;
    }

    inline bool ContainsAny( const AVX3::ElectricalSystemFaultCache& cache, ESIUControlInterfaceFaultFlags flags )
    {
        return cache.IsPresent( flags );
    }

    inline bool ContainsAny( const AVX3::ElectricalSystemFaultCache& cache, ESIUBusGuardianFaultFlags flags )
    {
        return cache.IsPresent( flags );
    }
}
