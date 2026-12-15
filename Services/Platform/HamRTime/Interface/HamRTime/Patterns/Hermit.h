/// A template class for help in making Singleton classes that keep to themselves.
/// If used correctly, allows static member functions of a class to obtain a pointer to a
/// static instance of the class, but nobody else.
/// The intention is that all public access is through a static interface, yet the class
/// can still have virtual functions that are implemented by inheriting classes.
///

#pragma once

// Includes
#include "HamRTime/Diagnostics/Trace.h"


// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Patterns
{
/// A template class for help in making Singleton classes that keep to themselves.
///
/// The intention is that all public access is through a static interface, yet the class
/// can still have virtual functions that are implemented by inheriting classes.
///
/// Usage:
///     class Foo : public HamJet::RTE::Patterns::Hermit<Foo>
///     {
///     public:
///         static bool DoStuff()
///         {
///             return Hermit<Foo>::Instance().DoCustomStuff();
///         }
///
///     protected:
///         virtual bool DoCustomStuff() = 0;
///     };
///
///     class MyFoo : public Foo
///     {
///     protected:
///         bool DoCustomStuff() override
///         {
///             - Useful Code -
///         }
///     };
///
template<class T>
class Hermit
{
protected:
    /// Hermit Constructor - protected as this should only ever be constructed by an
    /// inheriting subclass
    Hermit()
    {
        _TRACE_ASSERT_( _ptimothyOfGilliam == nullptr );
        _ptimothyOfGilliam = (T*)this;
    }

    /// Hermit Destructor
    ///
    ~Hermit()
    {
        _TRACE_ASSERT_( _ptimothyOfGilliam != nullptr );
        _ptimothyOfGilliam = nullptr;
    }

    static T& Instance()
    {
        _TRACE_ASSERT_( _ptimothyOfGilliam != nullptr );
        return *_ptimothyOfGilliam;
    }

    /// Checks that an Instance has been created. Useful for static interface functions to handle the "not instantiated" case.
    static bool Exists()
    {
        return (_ptimothyOfGilliam != nullptr);
    }

private:
    static T* _ptimothyOfGilliam;

};


template<class T>
T* Hermit<T>::_ptimothyOfGilliam = nullptr;

}
}
}
// namespace HamJet::RTE::Patterns


// Global data

// Macros

// Functions
