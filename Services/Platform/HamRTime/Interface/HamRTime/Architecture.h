/// Architecture
///
/// Contains a define for byte order (big or little endian) which needs to be a define
/// so that the NetworkToHostOrder methods can be conditionally defined.
/// Contains a definition of HamJet::RTE::Architecture::alignment which does not need to be a define.
/// Be sure to remember to include a copy of this file in any file that uses the ARCHITECTURE_ defines.
/// Remember, if this file isn't included static_assert(ARCHITECTURE_BYTE_ORDER == BYTE_ORDER_LITTLE_ENDIAN) will fail (as it should)
/// but if ARCHITECTURE_BYTE_ORDER == BYTE_ORDER_LITTLE_ENDIAN will pass!!! Please write your checks with this in mind.
///
/// @file   Architecture.h
/// @date   09/12/2015
///

#ifndef __ARCHITECTURE_H__
#define __ARCHITECTURE_H__

#include <stdint.h>

#define BYTE_ORDER_LITTLE_ENDIAN        3412
#define BYTE_ORDER_BIG_ENDIAN           1234

namespace HamJet {
namespace RTE {
namespace Architecture
{

#define HAVE_ARCHITECTURE 0
// Check known architectures

#if defined ARCHITECTURE_X86
    static_assert(HAVE_ARCHITECTURE == 0, "Must specify exactly one architecture, not multiple");
    #undef HAVE_ARCHITECTURE
    #define HAVE_ARCHITECTURE 1

    #define ARCHITECTURE_BYTE_ORDER   BYTE_ORDER_LITTLE_ENDIAN
    static const uint8_t alignment = 4;
#endif


#if defined ARCHITECTURE_ARMV7EM
    static_assert(HAVE_ARCHITECTURE == 0, "Must specify exactly one architecture, not multiple");
    #undef HAVE_ARCHITECTURE
    #define HAVE_ARCHITECTURE 1

    #define ARCHITECTURE_BYTE_ORDER   BYTE_ORDER_LITTLE_ENDIAN
    static const uint8_t alignment = 4;
#endif


#if defined ARCHITECTURE_ARMV7A
    static_assert(HAVE_ARCHITECTURE == 0, "Must specify exactly one architecture, not multiple");
    #undef HAVE_ARCHITECTURE
    #define HAVE_ARCHITECTURE 1

    #define ARCHITECTURE_BYTE_ORDER   BYTE_ORDER_LITTLE_ENDIAN
    // The ARMV7A (Coretex A) parts will work with 4-byte alignment
    // even for 8-byte values (uint64_t, double,...)
    // However performance may be better with 8 byte alignment on wider buses.
    // PENDING: For now we just leave it at 4.
    static const uint8_t alignment = 4;

#endif

static_assert(HAVE_ARCHITECTURE != 0, "Must specify exactly one architecture, not zero");

}
}
}

#endif // __ARCHITECTURE_H__
