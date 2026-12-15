/// Implements a templated stack storage
///
/// @file   Stack.h
/// @date   18/11/2015
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Collections/Pair.h"


// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{
    /// A Stack of objects of type T with capacity C.
    ///
    template<typename T, uint32_t C>
    class Stack
    {
    public:
        /// Create a new Stack
        Stack() :
            _count( 0 )
        {
        }

        /// Reset the stack to its initial state
        ///
        void Clear()
        {
            _count = 0;
        }

        /// Returns true if stack is empty
        ///
        bool Empty()
        {
            return (_count == 0);
        }

        /// Returns true if stack is full
        ///
        bool Full()
        {
            return (_count == C);
        }

        /// Push an item onto the top of the stack
        /// return true if successful, false if the stack full to capacity
        ///
        bool Push( T in )
        {
            if ( _count < C )
            {
                _stack[_count++] = in;

                return true;
            }
            else
            {
                return false;
            }
        }

        /// Pop an item off the top of the stack
        /// returns true if successful, false if the stack is empty
        ///
        bool Pop( T& out )
        {
            if ( _count > 0 )
            {
                out = _stack[--_count];

                return true;
            }
            else
            {
                return false;
            }
        }

        /// Get the total capacity of this Stack
        ///
        uint32_t Capacity() const
        {
            return C;
        }

    private:
        T _stack[C];
        uint32_t _count;
    };

    /// A Stack of paired objects of type T1 and T2 with capacity C.
    ///
    template<typename T1, typename T2, uint32_t C>
    class Stack2 : public Stack<Pair<T1, T2>, C>
    {
    public:

        /// Push an item pair onto the top of the stack
        /// return true if successful, false if the stack full to capacity
        ///
        bool Push( T1 in1, T2 in2 )
        {
            Pair<T1, T2> pair = { in1, in2 };

            return BaseT::Push( pair );
        }

        /// Pop an item pair off the top of the stack
        /// returns true if successful, false if the stack is empty
        ///
        bool Pop( T1& out1, T2& out2 )
        {
            Pair<T1, T2> pair;

            if ( BaseT::Pop( pair ) )
            {
                out1 = pair.Item1;
                out2 = pair.Item2;

                return true;
            }
            else
            {
                return false;
            }
        }
    private:
        using BaseT = Stack<Pair<T1, T2>, C>;
    };

// Global data

// Macros

// Functions

}
}
}