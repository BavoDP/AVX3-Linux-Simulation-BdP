/// Functors which provide function pointer like access to instance methods.
/// Use these instead of function pointers.
///

#pragma once

// Includes

// Types

namespace HamJet::RTE::Patterns
{

    /// A functor that takes an arbitrary number of arguments.
    ///
    /// @see Functor, Function, LambdaFunctor for the actual implementation.
    ///
    template<typename R, typename ... A>
    class IFunctor
    {
    public:
        virtual R operator()(A ... args) const = 0;
        // PENDING: WHEN IT MAKES SENSE TO DO SO... Uncomment this line and implement overrides.
        // There's a significant cost in Code AND Data space so only do it when we need to.
        // Currently this is only implemented for `Function` class.
        // virtual bool IsValid() const = 0;
    };

    /// Aliases for functors taking specific numbers of arguments (0-5)
    template <typename R>
    using IFunctor0 = IFunctor<R>;

    template <typename R, typename A>
    using IFunctor1 = IFunctor<R, A>;

    template <typename R, typename A, typename B>
    using IFunctor2 = IFunctor<R, A, B>;

    template <typename R, typename A, typename B, typename C>
    using IFunctor3 = IFunctor<R, A, B, C>;

    template <typename R, typename A, typename B, typename C, typename D>
    using IFunctor4 = IFunctor<R, A, B, C, D>;

    template <typename R, typename A, typename B, typename C, typename D, typename E>
    using IFunctor5 = IFunctor<R, A, B, C, D, E>;


    /// A functor with an arbitrary number arguments for a specific class.
    /// Specifying N variadic type arguments will produce a Functor satisfying IFunctorN
    /// e.g. Functor<Foo, void, bool, int> satisfies IFunctor2
    ///
    /// To use:
    ///   - Say you have a class Foo with method void callme(bool, int) and an instance foo.
    ///   - Create the functor using fun = Functor<Foo, void, bool, int>(&foo, &Foo::callme);
    ///   - Invoke using fun(true, 1)
    ///
    template<typename T, typename R, typename ... A>
    class Functor : public IFunctor<R, A ...>
    {
    public:
        /// Create a new functor that will call the given method on the given instance.
        ///
        Functor(T* pinstance, R(T::*pmethod)(A ...)) : _pinstance(pinstance), _pmethod(pmethod) {}

        R operator()(A ... args) const override { return (R)(*_pinstance.*_pmethod)(args...); }

        // PENDING: WHEN IT MAKES SENSE TO DO SO... Uncomment this line and implement the override.
        // There's a significant cost in Code AND Data space so only do it when we need to.
        // Currently this is only implemented for `Function` class.
        // bool IsValid() const override { return ( _pinstance != nullptr ) && ( _pmethod != nullptr ); }

    private:
        T* _pinstance;
        R (T::*_pmethod)(A ... args);
    };

    /// A functor for calling a method on a static class, or any other free function.
    /// Specifying N variadic type arguments will produce a Function satisfying IFunctionN
    /// e.g. Function<void, bool, int> satisfies IFunctor2
    ///
    /// To use:
    ///   - Say you have a class Foo with method static void callme(void)
    ///   - Create the functor using fun = Function<void>(&Foo::callme);
    ///   - Invoke using fun()
    ///
    /// To use with a non-capturing lambda (if captures are required, use FunctorLambda):
    ///   - auto invert = Function<bool, bool>( [] ( bool value ) { return !value; } );
    ///
    template<typename R, typename ... A>
    class Function : public IFunctor<R, A ...>
    {
    public:
        /// Create a new function that will call the given method.
        ///
        Function(R(*pfunction)(A ...)) :
            _pfunction(pfunction)
        { }

        R operator()( A ... args ) const override { return ( R )( *_pfunction )( args... ); }

        // PENDING: WHEN IT MAKES SENSE TO DO SO... Add to the base IFunctor and make this an override.
        // There's a significant cost in Code AND Data space so only do it when we need to.
        bool IsValid() const { return _pfunction != nullptr; }

    private:
        R(*_pfunction)(A ... args);
    };


    /// A functor for use with a lambda, or any other object implementing operator().
    /// Lambdas without captures have an explicit conversion to a function pointer so
    /// can be used with Function, but those with captures do not; this class can be used instead.
    ///
    /// To use:
    ///   - Say you have a lambda myLambda which takes two arguments and returns void:
    ///        auto myLambda = [&varA, &varB] (uint32_t a, uint8_b){ varA = a; varB = b; };
    ///   - Create the functor using fun = FunctorLambda<decltype(myLambda), void, uint32_t , uint8_t>(&myLambda);
    ///   - Invoke using fun(a, b)
    ///
    template<typename T, typename R, typename ... A>
    class FunctorLambda : public IFunctor<R, A ...>
    {
    public:
        /// Create a new functor that will call the given instance.
        ///
        FunctorLambda(T *pinstance) : _pinstance( pinstance) {}

        R operator()(A ... args) const override { return (R)(_pinstance->operator())(args...); }

        // PENDING: WHEN IT MAKES SENSE TO DO SO... Uncomment this line and implement the override.
        // There's a significant cost in Code AND Data space so only do it when we need to.
        // Currently this is only implemented for `Function` class.
        // bool IsValid() const override { return _pinstance != nullptr; }

    private:
        T* _pinstance;
    };

}
// namespace HamJet::RTE::Patterns
