/// Tracks access to a function and ensures that the thread is only
/// called by one thread at a time.  Asserts on failure.
///
/// @file   ConcurrentTrap.cpp
/// @date   15/10/2008
///

// Includes
#include "HamRTime/Monitor/ConcurrentTrap.h"
#include "HamRTime/Diagnostics/Debug.h"

namespace HamJet {
namespace RTE {
namespace Monitor
{
    ConcurrentTrap::ConcurrentTrap( uint8_t& flag )
        : _flag( flag )
    {
        _DEBUG_ASSERT_( _flag == 0 );
        _flag = 1;
    }

    ConcurrentTrap::~ConcurrentTrap()
    {
        _DEBUG_ASSERT_( _flag == 1 );
        _flag = 0;
    }
}
}
}
