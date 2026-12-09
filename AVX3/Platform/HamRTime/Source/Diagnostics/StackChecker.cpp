/// Provides helper functions and classes for diagnosing Stacks.
///
/// @file   StackChecker.cpp
/// @date   12/11/2008
///

// Includes
#include <stdint.h>
#include <stddef.h>

#include "HamRTime/Diagnostics/StackChecker.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"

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
namespace Diagnostics
{

    uint16_t StackChecker::BytesFree(const uint8_t* pstart, uint32_t size, uint8_t* pusage /*=nullptr*/)
    {
        if (size > 0 && pstart != nullptr)
        {
            // Use a WORD pointer to be more portable at the expense of accuracy.
            // Some platforms may have a hissy fit if we try to do a non-aligned
            // WORD access...
            const uint32_t* p = (const uint32_t*)pstart;

            // Work out the initial half-way point
            uint32_t i = (size / sizeof(uint32_t)) / 2;

            // Binary Tree search
            p += i;
            while (i != 0)
            {
                i = i / 2;
                // Do a 64-bit check to remove the possibility
                // of seeing the fill value legitimately on the stack
                if (*p == Fill32 && *(p - 1) == Fill32)
                {
                    p += i;
                }
                else
                {
                    p -= i;
                }
            }

            // Determine how many BYTEs are unused
            uint32_t unused = (p - (const uint32_t*)pstart) * sizeof(uint32_t);
            unused = HamJet::RTE::Math::Min(unused, size);

            if (pusage != nullptr)
            {
                *pusage = 100 - ((unused * 100) / size);
            }
            return unused;
        }
        // No Stack
        if (pusage != nullptr)
        {
            *pusage = INT8_MAX;
        }
        return UINT16_MAX;
    }

    uint16_t StackChecker::BytesFree(const HamJet::RTE::Diagnostics::ICheckableStack* pstack, uint8_t* pusage /*=nullptr*/)
    {
        if (pstack != nullptr)
        {
            return BytesFree(pstack->Bottom(), pstack->Size(), pusage);
        }
        // No Stack
        if (pusage != nullptr)
        {
            *pusage = INT8_MAX;
        }
        return UINT16_MAX;
    }

    bool StackChecker::CheckGuards(const uint8_t* pstart, uint32_t size)
    {
        _DEBUG_ASSERT_( size > 0 && pstart != nullptr );
        if (size > 0 && pstart != nullptr)
        {
            if (*((uint32_t*)pstart - 1) != Guard || *(uint32_t*)(&pstart[size]) != Guard)
            {
                return true;
            }
        }
        // Either all OK or we're pretending it is
        return false;
    }

    bool StackChecker::CheckGuards(const HamJet::RTE::Diagnostics::ICheckableStack* pstack)
    {
        if (pstack != nullptr)
        {
            return CheckGuards(pstack->Bottom(), pstack->Size());
        }
        // Pretend it's all OK
        return false;
    }
}
}
}