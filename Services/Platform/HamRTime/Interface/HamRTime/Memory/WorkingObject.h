/// A helper class for where we want short-lived objects that need to be cleaned up on scope exit,
/// but where the object is too large to be allocated on the stack.
/// This class allows the working memory need to be re-used across function calls.
/// This RAII wrapper takes ownership of the working memory temporarily, ensuring that it is always correctly
/// initialised and cleaned up properly between uses, therefore allowing the elimination of functions in the object itself for re-use.
/// A benefit of using this rather than doing it manually is that this will also function correctly in the case of early returns.
/// The only thing the user must ensure is that access to the underlying working memory is exclusive to one WorkingObject at a time.
///

#pragma once

#include <optional>

namespace HamJet::RTE::Memory
{
    template<class T >
    class WorkingObject
    {
    public:

        /// Construct a new object with the given constructor parameters in the given working memory
        ///
        template< class... Args >
        WorkingObject( std::optional<T>& workingMemory, Args&&... args ) : _workingMemory( workingMemory )
        {
            _workingMemory.emplace( args... );
        }

        /// Not copyable. We can't have two WorkingObjects responsible for the same underlying memory!
        ///
        WorkingObject( const WorkingObject& other ) = delete;
        WorkingObject& operator=( const WorkingObject& other ) = delete;

        /// It would be possible to write a move constructor to allow transfer of ownership, where this would store a pointer instead
        /// that would be nulled out on move, and so using Get on a moved-from object would need to TRACE_ASSERT.
        /// However, we don't need it, so don't add that complexity now.
        /// The explicit deletion of the copy constructor and assignment operator above will prevent the default move constructor/assignment
        /// operator from being generated.

        /// On destruction, reset the object and thereby make it safe to relinquish ownership.
        ///
        ~WorkingObject()
        {
            _workingMemory.reset();
        }

        /// The underlying object is always emplaced on construction, and there is no way to clear it except destruction,
        /// so this can rely on there always being a value.
        ///
        T& Get()
        {
            return _workingMemory.value();
        }

    private:
        // "Blocks are too large for the stack". Store a reference to wrap the memory we're given, don't take a copy.
        // If someone were to accidentally omit the & here everything would work in Unit Test and simulation but it would risk
        // blowing out the stack on HW, perhaps only on some units. Seeing as saving the stack while still using the stack for RAII
        // behaviour is the entire point of this class, surely nobody could make that mistake...
        std::optional<T>& _workingMemory;
    };

}
