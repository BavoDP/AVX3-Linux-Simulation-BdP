/// Linux Implementation of helpful platform independant wrappers for C style (char*) strings.
/// Note this is the implementation used by Unit Tests (as they are also GCC)
///
/// @file   LinuxStringHelper.cpp
/// @date   03/07/2017
///

// Includes
#include <cstdio>

#include "HamRTime/Utilities/StringHelper.h"

// Defines & Macros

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

int32_t StringHelper::VFormat( char* pinto, uint32_t count, const char* pformat, va_list args )
{
    return vsnprintf( pinto, count, pformat, args );
}

}
}
}
