/// A template for a class that has a value that can be incremented and decremented in steps (with a fixed delta).
/// NOTE that there is ALWAYS a step set at '0' - regardless of span, sign, or delta.
///
/// For numeric types, may also be set to any value in between - but will snap back to a valid step on Increment or Decrement.
/// For enum types, will only step a value of '1' within the bounds defined by an 'IsValid' function, and cannot be manually
/// set to an invalid value. Thus, EnumSteppable requires the valid enum values to be in a contiguous range.
///
/// IMPORTANT: For Numeric-based Types, requires `T` to contain a public or protected:
///  - BaseT _value;
///  - Span
///  - Maximum
///  - Minimum
///
/// This is true for all our auto-generated Numeric Types.
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Math/Arithmetic.h"

// Types

namespace HamJet::RTE::Patterns
{

/// Interface for all 'Steppable' types.
///
template<typename T>
class ISteppable
{
public:
    virtual void Set( T value ) = 0;

    virtual void Set( T value, T snapMargin ) = 0;

    /// Increment the value by a single step (if possible)
    virtual void Increment() = 0;

    /// Decrement the value by a single step (if possible)
    virtual void Decrement() = 0;

    virtual T Value() const = 0;
};


/// Numeric-type-based Steppable.
///
/// Template usage:
///  - T: The Numeric type to inherit from. This lets this type keep the functionality and
///       interface of the type while adding stepping functionality
///  - steps: The number of steps from maximum to minimum. This will set the delta per step to be ( T::Span / steps ).
///       NOTE that there is ALWAYS a step set at '0' - regardless of span, sign, or delta.
///
/// NOTE: If the value is constructed or Set outside of the Minimum-Maximum range for BaseType, the step will be set to Zero.
/// Incrementing or decrementing from an invalid number will cause it to step one up or down from Zero in that direction.
///
/// Usage examples:
///     - Unsigned type: 15 evenly spaced steps where: step 0 = 0; step 15 = 20,000
///         typedef Steppable<HamJet::Types::HJTypes::Percentage, 15> ThrottleDemand;
///
///     - Signed type: 7 evenly spaced steps each side of zero where: step 0 = -20,000; step 7 = 0; step 14 = 20,000
///         typedef Steppable<HamJet::Types::HJTypes::PercentageBipolar, 14> SteeringDemand;
///
///     - Signed type: 5 steps total where: step 0 = -4000; step 1 = 0; step 5 = 24,000
///         typedef Steppable<HamJet::Types::HJTypes::Signal, 5> SteeringFeedback;
///
template<typename T, uint8_t Steps>
class Steppable : public T, public ISteppable<typename T::BaseT>
{
public:
    // Fancy C++11 feature to use T's typedef for the type of _value in this template without having to
    // manually specify it as a template argument:
    using BaseT = typename T::BaseT;

    /// Create an instance set to the zero position
    ///
    Steppable()
    {
        Reset();
    }

    /// Create an instance set the value to a specific point, or to a step if it is within the specified margin.
    /// Equivalent to default constructing and then calling Set( BaseT value, BaseT snapMargin )
    ///
    Steppable( BaseT value, BaseT snapMargin )
    {
        Steppable::Set( value, snapMargin );
    }

    /// Create an instance set to the value given .
    /// Equivalent to default constructing and then calling Set().
    ///
    explicit Steppable( BaseT value )
    {
        Steppable::Set( value );
    }

    /// Manually set the value to a specific point.
    /// It will not snap to a step until Increment or Decrement is called (unless an Out-Of-Range value has been supplied).
    ///
    /// When `Increment()` is called it will snap to the step above the value
    /// When `Decrement()` is called it will snap to the step below the value
    ///
    void Set( BaseT value ) override
    {
        T::_value = value;
        if ( (T::_value < T::Minimum) || (T::Maximum < T::_value) )
        {
            _step = _ZeroStep;
            SnapValueToStep();
        }
        else
        {
            // Note that this _step will always round TOWARDS ZERO
            /// I.e. If value is +ve we always round the Step down. E.g. : 30 / 25 + 0 = 1 (as float = 1.2)
            /// But for Bipolar types values < 0 will actually round to the next Step UP!
            //  E.g. : -30 / 25 + 5 = 4 (as float = 3.8)
            //          30 / 25 + 5 = 6 (as float = 6.2)
            _step = ( value / _Delta ) + _ZeroStep;
            _aligned = ( ( value % _Delta ) == 0 ) ||
                       IsAtMinimum() ||
                       IsAtMaximum();
        }
    }

    /// Manually set the value to a specific point, or to a step if it is within the specified margin.
    /// NOTE that if the Delta is used as the snap margin, setting to an exact mid-point between values will round TOWARDS ZERO (just like `Set()`).
    /// NOTE that using a dumb margin (> the Delta) will result in values rounding TOWARDS ZERO (just like `Set()`).
    ///
    void Set( BaseT value, BaseT snapMargin ) override
    {
        T::_value = value;
        if ( (T::_value < T::Minimum) || (T::Maximum < T::_value) )
        {
            _step = _ZeroStep;
            SnapValueToStep();
        }
        else
        {
            // Note that this _step will always round towards ZeroStep
            _step = ( value / _Delta ) + _ZeroStep;
            if ( HamJet::RTE::Math::Abs( value % _Delta ) <= HamJet::RTE::Math::Abs( snapMargin ) )
            {
                SnapValueToStep();
            }
            else
            {
                uint_fast8_t step = _step;
                // Need to check BOTH these explicitly (can't use `else if`) 'cos if we are AT the Zero-Step; we could round to 3 possible values:
                //  - Zero / next Step UP from Zero / next step DOWN from Zero
                if ( (_ZeroStep != 0) && (step <= _ZeroStep) )
                {
                    BaseT nextValue = ValueFromStep( step - 1 );
                    if ( HamJet::RTE::Math::Equals( value, nextValue, snapMargin ) )
                    {
                        _step--;
                        SnapValueToStep();
                    }
                }
                if ( step >= _ZeroStep )
                {
                    BaseT nextValue = ValueFromStep( step + 1 );
                    if ( HamJet::RTE::Math::Equals( value, nextValue, snapMargin ) )
                    {
                        _step++;
                        SnapValueToStep();
                    }
                }
            }
            _aligned = ( ( T::_value % _Delta ) == 0 ) ||
                       IsAtMinimum() ||
                       IsAtMaximum();
        }
    }

    /// Increment the value by a step
    /// @see ISteppable::Increment()
    ///
    void Increment() override
    {
        // Do not attempt to go up a step unless we are aligned OR the current (unaligned) value is
        // greater than the 'step' value (won't be the same - or we would be aligned!).
        // If we are unaligned and BELOW the 'step' value we will just snap up to the step at the end...
        if ( _aligned || ( T::_value > (( _step - _ZeroStep ) * _Delta) ) )
        {
            if ( _step < _NumberOfSteps )
            {
                _step++;
            }
        }
        SnapValueToStep();
    }

    /// Decrement the value by a step
    /// @see ISteppable::Decrement()
    ///
    void Decrement() override
    {
        // Do not attempt to go down a step unless we are aligned OR the current (unaligned) value is
        // less than the 'step' value (won't be the same - or we would be aligned!).
        // If we are unaligned and ABOVE the 'step' value we will just snap down to the step at the end...
        if ( _aligned || ( T::_value < (( _step - _ZeroStep ) * _Delta) ) )
        {
            // Step down if we can.
            if ( _step >= 1 )
            {
                _step--;
            }
        }
        SnapValueToStep();
    }

    BaseT Value() const override
    {
        return T::_value;
    }

    void Reset()
    {
        _step = _ZeroStep;
        SnapValueToStep();
    }

    bool IsAtMaximum() const
    {
        return ( Value() == T::Maximum );
    }

    bool IsAtMinimum() const
    {
        return ( Value() == T::Minimum );
    }

private:
    void SnapValueToStep()
    {
        T::_value = ValueFromStep( _step );
        _aligned = true;
    }

    BaseT ValueFromStep( uint_fast8_t step )
    {
        if ( step == _NumberOfSteps )
        {
            return T::Maximum;
        }
        else if ( step == 0 )
        {
            return T::Minimum;
        }
        // If step is < _ZeroStep, we get a -ve result - which is what we want.
        // For Unipolar types, _ZeroStep will always be '0'
        return ( (BaseT)( step - _ZeroStep ) * _Delta );
    }

    static constexpr uint8_t CalculateZeroStep( const BaseT delta )
    {
        if ( T::Minimum == 0 )
        {
            // Unipolar - Zero step ALWAYS at '0'...
            return (uint8_t)0;
        }
        if ( ((int32_t)T::Minimum * -1) < delta )
        {
            // Bipolar, but with less than a full step below '0' - avoid rounding to '0' for Zero step...
            return (uint8_t)1;
        }
        // Bipolar with at least one full step below '0' - calculate where Zero step lies...
        return (uint8_t)( ((int32_t)T::Minimum * -1) / delta );
    }

    static constexpr uint8_t _NumberOfSteps = Steps;
    static constexpr BaseT _Delta = ( T::Span / _NumberOfSteps );
    static constexpr uint8_t _ZeroStep = CalculateZeroStep( _Delta );

    uint8_t _step;
    bool _aligned;
};


/// Enum-type-based Steppable.
///
/// Template usage:
///  - T: The Enum type to inherit from. This lets this type keep the functionality and
///       interface of the type while adding stepping functionality
///  - BaseT: The underlying base type of the enum
///  - IsValid: Pointer to a function that returns 'true' for valid values, and false otherwise
///
/// NOTE: On Construction, this class will set itself to the first valid value searching from 0 up.
/// Thus, this class guarantees that its value is ALWAYS valid.
///
/// IMPORTANT: This will only step a value of '1' within the bounds defined by the 'IsValid'
/// function, and cannot be manually set to an invalid value. Thus, EnumSteppable requires the
/// valid enum values to be in a contiguous range.
///
/// Usage examples:
/// enum class Colour : uint8_t
/// { None = 0, Red, Orange, Yellow, Green, Blue, Indigo, Violent, Count };
///
/// static bool IsValid( Colour value )
/// {
///     return (value != Colour::Count);
/// }
///
/// typedef EnumSteppable<Colour, uint8_t, IsValid> Rainbow;
///
template<typename T, typename BaseT, bool(*IsValid)(T)>
class EnumSteppable : public ISteppable<BaseT>
{
public:

    EnumSteppable() :
        _value( (T)(0) )
    {
        // Find the first valid value
        while ( !IsValid( _value ) )
        {
            _value = (T)((BaseT)_value + 1);
        }
    }

    void Set( T value )
    {
        // Don't allow setting to invalid values
        if ( IsValid( value ) )
        {
            _value = value;
        }
    }

    void Set( BaseT value ) override
    {
        // Don't allow setting to invalid values
        Set( static_cast<T>(value) );
    }

    void Set( BaseT value, BaseT snapMargin ) override
    {
        // Same as calling `Set()`
        Set( value );
    }

    /// Increment the value by a step
    /// @see ISteppable::Increment()
    ///
    void Increment() override
    {
        if ( IsValid( (T)((BaseT)_value + 1 ) ) )
        {
            _value = (T)((BaseT)_value + 1);
        }
    }

    /// Decrement the value by a step
    /// @see ISteppable::Decrement()
    ///
    void Decrement() override
    {
        if ( IsValid( (T)((BaseT)_value - 1) ) )
        {
            _value = (T)((BaseT)_value - 1);
        }
    }

    BaseT Value() const override
    {
        return static_cast<BaseT>( _value );
    }

    // Cast the variable to the Enum type
    constexpr operator T() const { return _value; }


private:
    T _value;
};

}
// namespace HamJet::RTE::Patterns
