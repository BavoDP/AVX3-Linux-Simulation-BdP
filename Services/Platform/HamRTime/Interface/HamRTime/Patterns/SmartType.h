/// A template class for help in making variables of lockable and defaultable types
/// Please note that this can be difficult to use with structs and classes as you need your
/// default value to be a constexpr. Also note that the overloaded copy constructor will only work with two smart type
/// variables with the same DefaultValue, attempting with a different default value will not compile!
///


#pragma once

#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/BaseTypes.h"

namespace HamJet::RTE::Patterns
{

    template<typename T, T DefaultValue>
    class SmartType
    {
    public:
        // Default, copy and value setting constructors
        SmartType() : _value( DefaultValue ), _defaulted( true ), _locked( false ) { }
        SmartType( const SmartType<T, DefaultValue>& b ) : _value( b._value ), _defaulted( false ), _locked( false ) { }
        // NOTE: DELIBERATELY NOT explicit - we want to use for assignment - e.g. SmartType<uint32_t, 50> testVar = 100;
        SmartType( T Value ) : _value( Value ), _defaulted( false ), _locked( false ) { }

        // Lock the variable so that nothing can alter its value
        void Lock() { _locked = true; }

        // Set the variable back to its default value if it isn't locked. Return the value of the variable.
        T Default();

        // Functions to check the state of the variable
        bool IsLocked() { return _locked; }
        bool IsDefaulted() { return _defaulted; }

        // Due to the template in BaseTypes, the presence of these member functions means all SmartTypes will work with the
        // standard HamJet::Types::IsInRange/IsValid free functions.
        constexpr bool IsInRange() const { return HamJet::Types::IsInRange( _value ); }
        constexpr bool IsValid() const { return HamJet::Types::IsValid( _value ); }

        // Implement the = operator to set the value if possible and mark it as non-default
        T& operator =( T const& b );

        // Implement the = operator for two of the same smart types
        T& operator =( SmartType<T, DefaultValue> const& b );

        // Cast the variable back to the base type
        operator T() const { return _value; }


        /// Integer operators:

        // Implement the == operator as the == operator on the value stored in the variable
        // NOTE: Only the value is checked. A non-defaulted, locked variable compared to a
        // defaulted, unlocked variable with the same value will return true.
        bool operator ==( const T& b ) const { return _value == b; }

        // Implement the + operator as the + operator on the value stored in the variable
        T operator +( const T& b ) const { return _value + b; }

        // Implement the * operator as the * operator on the value stored in the variable
        T operator *( const T& b ) const { return _value * b; }

        // Implement the / operator as the / operator on the value stored in the variable
        T operator /( const T& b ) const { return _value / b; }

        // Implement the > operator as the > operator on the value stored in the variable
        bool operator >( const T& b ) const { return _value > b; }

        // Implement the < operator as the < operator on the value stored in the variable
        bool operator <( const T& b ) const { return _value < b; }

    private:
        T _value;

        bool _defaulted;
        bool _locked;

    };

    template <typename T, T DefaultValue>
    inline T SmartType<T, DefaultValue>::Default()
    {
        if ( !_locked )
        {
            _defaulted = true;
            _value = DefaultValue;
        }
        else
        {
            // Trying to set a locked variable!
            _DEBUG_ASSERT_( false );
        }
        return _value;
    }

    template <typename T, T DefaultValue>
    inline T& SmartType<T, DefaultValue>::operator=( const T& b )
    {
        if ( !_locked )
        {
            _value = b;
            _defaulted = false;
        }
        else
        {
            // Trying to set a locked variable!
            _DEBUG_ASSERT_( false );
        }
        return _value;
    }

    template <typename T, T DefaultValue>
    inline T& SmartType<T, DefaultValue>::operator=( const SmartType<T, DefaultValue>& b )
    {
        if ( !_locked )
        {
            _value = T( b );
            _defaulted = false;
        }
        else
        {
            // trying to set a locked variable!
            _DEBUG_ASSERT_( false );
        }
        return _value;
    }
}
