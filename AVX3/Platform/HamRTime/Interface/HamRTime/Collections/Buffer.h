/// This provides a base for "Buffer" objects - which are really "Reference-Counted Resource"
/// objects.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Patterns/Functor.h"


// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{
    /// A base struct for "Buffer" objects - which are really "Reference-Counted Resource"
    /// objects.
    ///
    struct Buffer
    {
        /// The function type that Buffers call on 'Release'. This is how they get back home
        /// to their owner (the parent Pool).
        // PENDING - Ideally this should be changed to a "using" alias as per the
        //           Coding Standard, however SWIG < 3.0.11 doesn't support type
        //           aliasing but we are using SWIG 3.0.8
        typedef HamJet::RTE::Patterns::IFunctor1<void, Buffer&> ReclaimFunctor;

        /// Create a new Reference-Counted Buffer.
        ///
        Buffer();

        /// Register the owner's claim on a Reference-Counted Buffer.
        /// Call this once on the initial claim from the Pool.
        ///
        void InitialClaim(ReclaimFunctor* preclaimer);

        /// Register a user's claim on a Reference-Counted Buffer.
        ///
        void RegisterClaim();

        /// Release a user's claim on a Reference-Counted Buffer.
        /// If this is the last user, the Buffer will call its 'Reclaim' function to return to
        /// its owner, and return true.
        /// If there is still a remaining user, it will return false.
        /// 'Virtual' so it can be overridden by inheriting classes.
        ///
        virtual bool ReleaseClaim();

        /// Read the current number of 'claims' on a Reference-Counted Buffer.
        /// This includes the initial owner's claim AND all extra user's claims.
        ///
        uint32_t ReferenceCount() { return _referenceCount; }

    private:
        uint32_t _referenceCount;
        ReclaimFunctor* _preclaimer;
    };


    // Global data

    // Macros

    // Functions

}
}
}
