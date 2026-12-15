/// A template class for help in making Singleton classes.
///
#pragma once

// Includes
#include "HamRTime/Diagnostics/Trace.h"


// Defines

// Types

namespace HamJet::RTE::Patterns
{
    /// A template class for help in making Singleton classes.
    ///
    /// Usage:
    /// class Foo : Highlander<Foo>
    /// {
    ///    - Your code goes here -
    /// }
    ///
    template<class T>
    class Highlander
    {
    public:
        /// Highlander Constructor
        ///
        Highlander()
        {
            _TRACE_ASSERT_(_pthereCanBeOnlyOne == nullptr);
            _pthereCanBeOnlyOne = (T*)this;
        }

        /// Highlander Destructor
        ///
        ~Highlander()
        {
            _TRACE_ASSERT_( _pthereCanBeOnlyOne != nullptr );
            _pthereCanBeOnlyOne = nullptr;
        }

        static T& Instance()
        {
            _TRACE_ASSERT_( _pthereCanBeOnlyOne != nullptr );
            return *_pthereCanBeOnlyOne;
        }

        // DEPRECATED! Do not use for new Development - use Instance() instead.
        // Or if you insist on using this, you MUST call 'Exists()' first and only call this
        // if it returns 'true'.
        static T* GetInstance()
        {
            _TRACE_ASSERT_( _pthereCanBeOnlyOne != nullptr );
            return _pthereCanBeOnlyOne;
        }

        static bool Exists()
        {
            // TODO: Evaluate whether this is required.
            // It is here due to unit tests that use BufferPools
            // having no guarantee of order of running
            return (_pthereCanBeOnlyOne != nullptr);
        }

    private:
        static inline T* _pthereCanBeOnlyOne = nullptr;

    };

}

