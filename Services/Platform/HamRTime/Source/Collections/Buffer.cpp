///
/// A base implementation for buffer objects.
///
/// @file   Buffer.cpp
/// @date   11/09/2015
///

// Includes
#include "HamRTime/Collections/Buffer.h"

#include "HamRTime/Threading/AutoLock.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Threading;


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
namespace Collections
{
    /// Create a new buffer.
    ///
    Buffer::Buffer()
        : _referenceCount(0), _preclaimer(nullptr)
    { }

    /// Register the owner's claim on a Buffer.
    ///
    void Buffer::InitialClaim(ReclaimFunctor* preclaimer)
    {
        _DEBUG_ASSERT_(_referenceCount == 0 && _preclaimer == nullptr);
        //WLF:-CSR-:Review...
        AutoLock lock;

        _preclaimer = preclaimer;
        _referenceCount++;
    }

    /// Register a user's claim on a buffer.
    ///
    void Buffer::RegisterClaim()
    {
        AutoLock lock;

        _referenceCount++;
    }

    /// Release a user's claim on a buffer.
    ///
    bool Buffer::ReleaseClaim()
    {
        AutoLock lock;

        if (_referenceCount > 0)
        {
            _referenceCount--;
        }
        if (_referenceCount == 0 && _preclaimer != nullptr)
        {
            (*_preclaimer)(*this);
            _preclaimer = nullptr;
        }
        return ( _referenceCount == 0 );
    }

}
}
}
