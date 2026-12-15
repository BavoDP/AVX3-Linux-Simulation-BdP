/// Definition of an Iterator
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet::RTE::Collections
{
/// An Iterator for a collection.  If you want the collection to remain read-only, use the
/// ConstIterator class.
///
/// To enable usage of the iterator, implement the following templated methods that
/// form the interface between the iterator and the collection.  If methods are not
/// used, they do not need to be implemented.
///
///     /// Initialises the context to start iteration.
///     /// @param context      Iteration context
///     ///
///     template <typename ContextType>
///     void Begin(ContextType& context);
///
///     /// Retrieves a reference to an element of the collection
///     /// @param context      Iteration context
///     /// @return             Reference to the element
///     ///
///     template <typename ContextType, typename DataType>
///     DataType& Get(ContextType& context);
///
///
///     /// Moves to the next item in the collection.
///     /// @param context      Iteration context
///     ///
///     template <typename ContextType>
///     void Next(ContextType& context);
///
///     /// Returns true if the iterator is at the end of the collection.
///     /// @param context      Iteration context
///     /// @return             True if at the end of the collection
///     template <typename ContextType>
///     bool AtEnd(const ContextType& context) const;
///
template<class ContainerType, typename ContextType, typename DataType>
class Iterator
{
public:
    /// Initialize the iterator to start at the beginning of the collection.
    /// @param container    Reference to the container
    ///
    void Begin(ContainerType& container)
    {
        _context.pcontainer = &container;
        _context.pcontainer-> template Begin<ContextType>(_context);
    }

    /// Dereference operator used to obtain the value pointed to by the iterator.
    /// @return reference to element
    ///
    DataType& operator*()
    {
        return _context.pcontainer-> template Get<ContextType, DataType>(_context);
    }

    /// -> operator
    /// @return pointer to element
    ///
    DataType* operator->()
    {
        return &_context.pcontainer-> template Get<ContextType, DataType>(_context);
    }

    /// Prefix ++
    /// @return reference to iterator
    ///
    const Iterator& operator++()
    {
        _context.pcontainer-> template Next<ContextType>(_context);
        return *this;
    }

    /// Postfix ++
    /// @param dummy    parameter required to differentiate between prefix and postfix
    /// @return reference to iterator
    ///
    const Iterator& operator++(int dummy)
    {
        (void)dummy;
        _context.pcontainer-> template Next<ContextType>(_context);
        return *this;
    }

    /// Empty checking convenience method
    /// @return true if iterator valid, false if pointing to end
    ///
    operator bool() const
    {
        return !_context.pcontainer-> template AtEnd<ContextType>(_context);
    }

    /// NULL checking convenience method
    /// @return nullptr if iterator point to end, non-null otherwise
        ///
    operator void *() const
    {
        if (*this == true)
        {
            return (void *)~0;
        }
        else
        {
            return nullptr;
        }
    }

private:
    ContextType _context;
};


}
