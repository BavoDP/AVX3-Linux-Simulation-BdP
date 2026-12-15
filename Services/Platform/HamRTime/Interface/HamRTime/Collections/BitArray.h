/// Fixed length bit arrays.
///
#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{
    /// A short fixed length bit arrays.  Holds the same number of bits as
    /// the given underlying type.
    ///
    template<typename T>
    class ShortBitArray
    {
    public:
        /// Create new bit array with all bits zero.
        ShortBitArray() : _bits(0) {}

        /// Return true if bit at given index is one, false otherwise.
        bool Get(uint32_t  index) const;

        /// Set bit at given index to given value.
        void Set(uint32_t  index, bool value);

        /// Set all bits to given value.
        void SetAll(bool value);

        /// Set the first number of bits to the given value
        ///
        void SetFirst( uint32_t count, bool value );

        /// Return number of bits in this bit array.
        uint32_t  Count() const { return sizeof(T) * 8; }

        /// Return index of next zero bit from start onwards, or NotFound if no more are zero.
        uint32_t  NextZeroBit(uint32_t  start) const;

        /// Return index of next one bit from start onwards, or NotFound if no more are one.
        uint32_t  NextOneBit(uint32_t  start) const;

        /// Return index of highest one bit, or NotFound if none are one.
        uint32_t  HighestOneBit() const;

        /// Return true if all bits are zero, false otherwise.
        bool AllBitsZero() const { return _bits == 0; }

        /// Perform bitwise AND of our bits with bits from given bit array.
        ShortBitArray& And(const ShortBitArray& other) { _bits &= other._bits; return *this; }

        /// Perform bitwise OR of our bits with bits from given bit array.
        ShortBitArray& Or(const ShortBitArray& other) { _bits |= other._bits; return *this; }

        /// Perform bitwise XOR of our bits with bits from given bit array.
        ShortBitArray& Xor(const ShortBitArray& other) { _bits ^= other._bits; return *this; }

        /// Perform bitwise NOT (complement) of our bits.
        ShortBitArray& Not() { _bits = ~_bits; return *this; }

        /// Return true if all bits are equal to bits of other.
        bool Equals(const ShortBitArray& other) { return _bits == other._bits; }

        /// Return value if requested bit not found.
        static const uint32_t  NotFound = (uint32_t )-1;

        /// Returns bits in internal form.
        T GetNative() const { return _bits; }

    private:
        bool CheckValid(uint32_t  index) const;

        T _bits;
    };

    /// A bit array with length set at construction.
    ///
    class BitArray
    {
    public:
        /// Create a new bit array of count bits with all bits zero.
        explicit BitArray( uint32_t count );

        /// Create a bit array from an existing array of bytes with all bits left alone.
        /// Note the count in this constructor is the count of bytes, not bits
        /// Simply stores the pointer
        BitArray( uint8_t* pbytes, uint32_t count );

        /// Destroy the bit array.
        ~BitArray();

        /// Return true if bit at given index is one, false otherwise.
        bool Get(uint32_t  index) const;

        /// Set bit at given index to given value.
        void Set(uint32_t  index, bool value);

        /// Set all bits to given value.
        void SetAll(bool value);

        /// Return number of bits in this bit array.
        uint32_t  Count() const;

        /// The number of set bits in this bit array.  Name taken from Java.
        uint32_t  Cardinality() const;

        /// Return index of next zero bit from start onwards, or NotFound if no more are zero.
        uint32_t  NextZeroBit(uint32_t  start) const;

        /// Return index of next one bit from start onwards, or NotFound if no more are one.
        uint32_t  NextOneBit(uint32_t  start) const;

        /// Return index of highest one bit, or NotFound if none are one.
        uint32_t  HighestOneBit() const;

        /// Return true if all bits are zero, false otherwise.
        bool AllBitsZero() const;

        /// Perform bitwise AND of our bits with bits from given bit array.
        BitArray& And(const BitArray& other);

        /// Perform bitwise OR of our bits with bits from given bit array.
        BitArray& Or(const BitArray& other);

        /// Perform bitwise XOR of our bits with bits from given bit array.
        BitArray& Xor(const BitArray& other);

        /// Perform bitwise NOT (complement) of our bits.
        BitArray& Not();

        /// Return true if all bits are equal to bits of other.
        bool Equals(const BitArray& other);

        /// Return value if requested bit not found.
        static const uint32_t  NotFound = (uint32_t )-1;

        /// Returns a pointer to the bits in the internal form.
        ///
        /// @param count  on return, contains the number of uint32s
        ///               returned
        /// @return       the internal bits as a array of uint32s
        const uint32_t * GetNative(uint32_t & count) const;

        /// Assignment operator (to allow "bits1 = bits2" without memory leaks).
        /// Destination Count() must be greater than or equal to source (if
        /// greater, high bits are set to zero).
        ///
        BitArray& operator=(const BitArray& other);

    private:
        /// Mark copy constructor private to make copy-constructing illegal
        /// (to "solve" heaps/memory leak problems).
        BitArray(const BitArray& other);

        static const uint32_t  WordSize = sizeof(uint32_t ) * 8;
        static const uint32_t  Mask = WordSize - 1;

        bool CheckValid(uint32_t  index) const;
        uint32_t  GetWordCount() const;

        uint32_t * _pbits;
        uint16_t _count;

        // Am I responsible for deleting _pbits on destruction?
        bool _ownBits;
    };

    /// An 8-bit bit array.
    class BitArray8 : public ShortBitArray < uint8_t >
    {
    };

    /// A 16-bit bit array.
    class BitArray16 : public ShortBitArray < uint16_t >
    {
    };

    /// A 32 length bit array.
    class BitArray32 : public ShortBitArray < uint32_t >
    {
    };

    /// A 64 length bit array.
    class BitArray64 : public ShortBitArray < uint64_t >
    {
    };

    /// A 256 length bit array (inherits from BitArray, so allocates
    /// bits memory with "new"). This is here so BitArray256 can have
    /// a default constructor for when you need an array of them.
    ///
    class BitArray256 : public BitArray
    {
    public:
        BitArray256() : BitArray(256) { }
    };

    template<typename T>
    bool ShortBitArray<T>::Get(uint32_t index) const
    {
        if (!CheckValid(index))
        {
            return false;
        }
        else
        {
            return (_bits & ((uint64_t )1 << index)) != 0;
        }
    }

    template<typename T>
    void ShortBitArray<T>::Set(uint32_t index, bool value)
    {
        if (CheckValid(index))
        {
            if (value)
            {
                _bits |= (uint64_t )1 << index;
            }
            else
            {
                _bits &= ~(1 << index);
            }
        }
    }

    template<typename T>
    void ShortBitArray<T>::SetAll(bool value)
    {
        if (value)
        {
            _bits = (T)-1;
        }
        else
        {
            _bits = 0;
        }
    }

    template<typename T>
    void ShortBitArray<T>::SetFirst( uint32_t count, bool value )
    {
        if ( count >= Count() )
        {
            // Cannot create a mask (even for == Count()), just set all.
            SetAll( value );
        }
        else
        {
            const T mask = (( uint64_t )1 << count) - 1;
            if ( value )
            {
                _bits |= mask;
            }
            else
            {
                _bits &= ~mask;
            }
        }


    }

    template<typename T>
    uint32_t  ShortBitArray<T>::NextZeroBit(uint32_t  start) const
    {
        _DEBUG_ASSERT_(start != NotFound);

        if (start == NotFound)
        {
            return NotFound;
        }

        while (start < Count())
        {
            if (!Get(start))
            {
                return start;
            }

            start++;
        }

        return NotFound;
    }

    template<typename T>
    uint32_t  ShortBitArray<T>::NextOneBit(uint32_t  start) const
    {
        _DEBUG_ASSERT_(start != NotFound && start < Count());

        if (start == NotFound || start >= Count())
        {
            // Param 'start' out of range.
            return NotFound;
        }
        else if (_bits == 0)
        {
            // Special optimisation for an all-zero array.
            return NotFound;
        }
        else
        {
            // Loop forever (will always be at least one bit set, due to optimization above).
            for (;;)
            {
                _TRACE_ASSERT_(start < Count());

                if (Get(start))
                {
                    return start;
                }

                start++;
            }
        }
    }

    template<typename T>
    uint32_t ShortBitArray<T>::HighestOneBit() const
    {
        T bits = _bits;
        uint32_t  index = sizeof(T) * 8 - 1;

        if (bits == 0)
        {
            return NotFound;
        }

        while ((bits & (T(0xFF) << (sizeof(T) * 8 - 8))) == 0)
        {
            bits <<= 8;
            index -= 8;
        }

        while (true)
        {
            if ((bits & (T(1) << (sizeof(T) * 8 - 1))) != 0)
            {
                return index;
            }

            index--;
            bits <<= 1;
        }
    }

    template<typename T>
    bool ShortBitArray<T>::CheckValid(uint32_t  index) const
    {
        bool valid = (index < Count());
        _DEBUG_ASSERT_(valid);

        return valid;
    }
}
}
}
