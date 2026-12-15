/// Provides helper functions and classes for diagnosing Stacks.
///

#pragma once

// Includes
#include <stdint.h>
#include <cstring>
#include <string.h>

// Defines & Macros

// Types
namespace HamJet {
namespace RTE {
namespace Diagnostics
{

    class ICheckableStack
    {
    public:
        virtual const uint8_t* Bottom() const = 0;
        virtual const uint8_t* Top() const = 0;
        virtual uint32_t Size() const = 0;
        virtual uint32_t BottomGuard() const = 0;
        virtual uint32_t TopGuard() const = 0;
    };

    class StackChecker
    {
    public:
        /// Value assumed to fill un-used bytes in a stack - RACTL initialises task stacks with a fill of 0xCD, so we use the same here
        static const uint8_t Fill8 = 0xCD;
        static const uint32_t Fill32 = 0xCDCDCDCD;
        /// Value placed before and after usable stack region
        static const uint32_t Guard = 0xDEADC0DE;

        /// Reports maximum use of a stack as number of un-used bytes, and as a
        /// Percentage used (if required).
        /// Return value of UINT16_MAX = 'Not Supported'.
        /// E.g. Unused bytes = 0, Percentage used = 100% (no space!)
        ///
        /// @param  pstart  Pointer to start of stack
        /// @param  size    Size of stack in bytes
        /// @param  pusage  On return, holds percentage of stack used (may be
        ///                 nullptr)
        ///
        /// @return Number of bytes that have not been used
        ///
        static uint16_t BytesFree(const uint8_t* pstart, uint32_t size, uint8_t* pusage =nullptr);

        /// Reports maximum use of a Thread's stack as number of un-used bytes,
        /// and as a Percentage used (if required).
        /// Return value of UINT16_MAX = 'Not Supported'.
        /// E.g. Unused bytes = 0, Percentage used = 100% (no space!)
        ///
        /// @param  pstack  Pointer to CheckableStack
        /// @param  pusage  On return, holds percentage of stack used (may be
        ///                 nullptr)
        ///
        /// @return Number of bytes that have not been used
        ///
        static uint16_t BytesFree(const ICheckableStack* pstack, uint8_t* pusage =nullptr);

        /// Checks guard values around a stack. Returns false if guards OK,
        /// true if either guard has gone missing.
        ///
        /// @param  pstart  Pointer to start of stack (NOT to guard)
        /// @param  size    Size of stack in bytes
        ///
        static bool CheckGuards(const uint8_t* pstart, uint32_t size);

        /// Checks guard values around a Thread's stack. Returns false if
        /// guards OK, true if either guard has gone missing.
        ///
        /// @param  pstack  Pointer to CheckableStack
        ///
        static bool CheckGuards(const ICheckableStack* pstack);

    private:
        // Private constructor as this is a static class.
        StackChecker() = default;
    };


    template <uint32_t Nbytes>
    class CheckableStack : public ICheckableStack
    {
    public:
        CheckableStack()
        {
            // Take a copy of the guard as you can't memcpy from a static const
            uint32_t guard =  HamJet::RTE::Diagnostics::StackChecker::Guard;
            memset(&_stack[sizeof(uint32_t)], HamJet::RTE::Diagnostics::StackChecker::Fill8, Nbytes);
            memcpy(&_stack[0], &guard, sizeof(uint32_t));
            memcpy(&_stack[sizeof(uint32_t) + Nbytes], &guard, sizeof(uint32_t));
        }
        virtual ~CheckableStack() { };

        const uint8_t* Bottom() const override { return &_stack[sizeof(uint32_t)]; }
        const uint8_t* Top() const override { return &_stack[sizeof(uint32_t) + Nbytes - 1]; }
        uint32_t Size() const override { return (Nbytes); }
        uint32_t BottomGuard() const override
        {
            uint32_t guard;
            memcpy(&guard, &_stack[0], sizeof(uint32_t));
            return guard;
        }

        uint32_t TopGuard() const override
        {
            uint32_t guard;
            memcpy(&guard, &_stack[sizeof(uint32_t) + Nbytes], sizeof(uint32_t));
            return guard;
        }

    private:
        uint8_t _stack[sizeof(uint32_t) + Nbytes + sizeof(uint32_t)];
    };

}
}
}
