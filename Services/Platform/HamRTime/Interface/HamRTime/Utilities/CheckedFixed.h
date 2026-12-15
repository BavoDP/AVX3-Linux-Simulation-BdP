/// A checked fixed point number that may age, have errors, and
/// overflow.
///
/// PENDING / WARNING (NE) - This class was pulled in from bA2 Checkedfixed
/// with minimal changes. It will probably be replaced with something else
/// in the future.
///
/// @file   CheckedFixed.h
/// @author NE
/// @date   20/05/2016
///

#ifndef __CHECKEDFIXED_H__
#define __CHECKEDFIXED_H__

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Utilities
{

    /// Base class of all checked fixed point types
    class BaseFixed
    {
    public:
        /// The status of the contained value.  A bit mask that shows all
        /// of the problems that have occurred with it
        enum StatusFlags
        {
            /// Value is valid
            Valid = 0,
            /// Value is an error value
            Error = 1,
            /// Value has not been received recently
            Expired = 2,
            /// Value is the result of an overflow during one of the
            /// calculations.
            Overflow = 4,
        };

        /// Returns true if the value has no errors
        bool IsValid() const { return _flags == 0; }

        /// Returns true if the value is an error code
        bool IsError() const { return (_flags & Error) != 0; }

        /// Returns the current status of the value
        StatusFlags Flags() const { return _flags; }

        /// A helper/testing function to override the status
        void SetFlags(StatusFlags value) { _flags = value; }

        /// Mark this value as expired
        void Expire() { _flags = StatusFlags(_flags | Expired); }

        /// Return true if value is expired
        bool IsExpired() const { return (_flags & Expired) != 0; }

    protected:
        StatusFlags _flags;
    };

    /// A templated checked fixed point number.  Particular instances may be
    /// signed, unsigned, and have different internal sizes.
    ///
    /// Errors propagate through operations.  For example, adding a error
    /// value to a good value will give an error value.
    ///
    /// All results are checked for overflow.  Overflows are flagged and
    /// propagate.
    ///
    template<typename fixed, typename work, int64_t Min, int64_t Max>
    class CheckedFixed : public BaseFixed
    {
    public:
        /// Create a new fixed point value from the given integer.
        CheckedFixed(int value = 0)
        {
            _flags = Valid;
            Assign((work)value * Base);
        }

        /// Create a new fixed point value from the given double.  With
        /// optimisations turned on this gets inlined and doesn't require
        /// any double support functions.
        ///
        CheckedFixed(double d)
        {
            _flags = Valid;
            Assign(static_cast<work>(d * Base));
        }

        /// Creates a new value using the given value over the given
        /// base.  For example, CheckedFixed(73, 100) gives 0.73.
        ///
        CheckedFixed(int32_t value, uint32_t base)
        {
            _flags = Valid;
            AssignWithBase(value, base);
        }

        /// Copy constructor
        CheckedFixed(const CheckedFixed& other)
        {
            _flags = other._flags;
            _value = other._value;
        }

        /// Convert the internal value into a double.  Used mainly in
        /// testing.  Shouldn't be used in embedded code as it introduces
        /// doubles.
        ///
        double AsDouble() const
        {
            return (double)_value / Base;
        }

        /// Converts the internal value into a fixed point uint32_t against
        /// the given base.
        ///
        /// @param base  the value for 1.0, such as 4096
        ///
        int32_t AsInt32(uint32_t base) const
        {
            // Cast to stop GCC complaining
            if ((fixed)base == Base)
            {
                return _value;
            }
            else
            {
                // Round to nearest and scale.
                fixed half = (_value >= 0) ? Base / 2 : -Base / 2;
                return (int32_t)((((int64_t)_value * base + half)) / Base);
            }
        }

        /// Returns the value in the internal, native form
        fixed Native() const { return _value; }

        /// Binary less than
        bool operator <(const CheckedFixed& rhs) const
        {
            if (IsValid() && rhs.IsValid())
            {
                return _value < rhs._value;
            }
            else
            {
                return false;
            }
        }

        /// Binary greater than
        bool operator >(const CheckedFixed& rhs) const
        {
            if (IsValid() && rhs.IsValid())
            {
                return _value > rhs._value;
            }
            else
            {
                return false;
            }
        }

        /// Binary greater than or equals
        bool operator >=(const CheckedFixed& rhs) const
        {
            return !(*this < rhs);
        }

        /// Binary less than or equals
        bool operator <=(const CheckedFixed& rhs) const
        {
            return !(rhs < *this);
        }

        /// Binary equals (true if flags and value both equal)
        bool operator==(const CheckedFixed& rhs) const
        {
            return _flags == rhs._flags && _value == rhs._value;
        }

        /// Binary not equals (true if flags or value differ)
        bool operator!=(const CheckedFixed& rhs) const
        {
            return _flags != rhs._flags || _value != rhs._value;
        }

    protected:
        static const fixed Base = 0x10000;

        /// Sets the internal value first checking that the value is in
        /// range
        ///
        void Assign(work value, StatusFlags otherFlags = Valid)
        {
            if (!IsValid() || otherFlags != Valid)
            {
                _flags = StatusFlags(_flags | otherFlags);
            }
            else if (value < Min || value > Max)
            {
                _flags = StatusFlags(_flags | Overflow);
                // Set it to 1.0 to prevent division by zero
                _value = Base;
            }
            else
            {
                _value = (fixed)value;
            }
        }

        void AssignWithBase(int32_t value, uint32_t base)
        {
            // Add 0.5 before divide to round to nearest.
            int32_t half = (value >= 0) ? base / 2 : -(int32_t)base / 2;

            Assign((static_cast<work>(value)* Base + half) / base);
        }

        fixed _value;
    };

    /// A signed fixed point number backed by a 32 bit integer.
    ///
    class CheckedFixed32 : public CheckedFixed<int32_t, int64_t, INT32_MIN, INT32_MAX>
    {
    public:
        CheckedFixed32(int value = 0)
            : CheckedFixed<int32_t, int64_t, INT32_MIN, INT32_MAX>(value)
        {
            }

        CheckedFixed32(double value)
            : CheckedFixed<int32_t, int64_t, INT32_MIN, INT32_MAX>(value)
        {
            }

        CheckedFixed32(int32_t value, uint32_t base)
            : CheckedFixed<int32_t, int64_t, INT32_MIN, INT32_MAX>(value, base)
        {
            }

        CheckedFixed32(const CheckedFixed<int32_t, int64_t, INT32_MIN, INT32_MAX>& other)
            : CheckedFixed<int32_t, int64_t, INT32_MIN, INT32_MAX>(other)
        {
            }

        /// Add
        CheckedFixed32& operator +=(CheckedFixed32 rhs)
        {
            Assign(_value + rhs._value, rhs._flags);
            return *this;
        }

        /// Binary add
        CheckedFixed32 operator +(CheckedFixed32 rhs) const
        {
            return CheckedFixed32(*this) += rhs;
        }

        /// Subtract
        CheckedFixed32& operator -=(CheckedFixed32 rhs)
        {
            Assign(_value - rhs._value, rhs._flags);
            return *this;
        }

        /// Binary subtract
        CheckedFixed32 operator -(CheckedFixed32 rhs) const
        {
            return CheckedFixed32(*this) -= rhs;
        }

        /// Multiply
        CheckedFixed32& operator *=(CheckedFixed32 rhs)
        {
            int32_t half = ((_value >= 0) == (rhs._value >= 0)) ? Base / 2 : -Base / 2;

            Assign(((int64_t)_value * rhs._value + half) / Base, rhs._flags);
            return *this;
        }

        /// Binary multiply
        CheckedFixed32 operator *(CheckedFixed32 rhs) const
        {
            return CheckedFixed32(*this) *= rhs;
        }

        /// Divide
        CheckedFixed32& operator /=(CheckedFixed32 rhs)
        {
            int32_t half = ((_value >= 0) == (rhs._value >= 0)) ? rhs._value / 2 : -rhs._value / 2;

            Assign(((int64_t)_value * Base + half) / rhs._value, rhs._flags);
            return *this;
        }

        /// Binary divide
        CheckedFixed32 operator /(CheckedFixed32 rhs) const
        {
            return CheckedFixed32(*this) /= rhs;
        }

        /// Unary minus
        CheckedFixed32 operator -() const
        {
            CheckedFixed32 tmp;
            tmp._flags = _flags;
            tmp._value = -_value;

            return tmp;
        }
    };

    inline CheckedFixed32 operator-(int a, CheckedFixed32 b)
    {
        return CheckedFixed32(a) - b;
    }

} // Namespace Utilities
} // Namespace RTE
} // Namespace HamJet

// Global data

// Macros

// Functions

#endif // __CHECKEDFIXED_H__
