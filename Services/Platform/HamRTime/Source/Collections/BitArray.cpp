/// Fixed length bit arrays.
///
/// @file   BitArray.cpp
/// @date   18/08/2015
///

// Includes
#include <stdint.h>
#include <cstring>

#include "HamRTime/Collections/BitArray.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Collections
{
    BitArray::BitArray(uint32_t  count)
    {
        _DEBUG_ASSERT_(count < UINT16_MAX);
        _count = (uint16_t )count;

        _ownBits = true;
        _pbits = new uint32_t [GetWordCount()];
        SetAll(false);
    }

    BitArray::BitArray( uint8_t* pbytes, uint32_t count )
    {
        _DEBUG_ASSERT_( count < UINT16_MAX );
        _DEBUG_ASSERT_( pbytes != nullptr );
        // Convert the count from bytes to bits
        _count = (uint16_t)(count * 8);

        // Don't delete the bits on destruction, they're not ours!
        _ownBits = false;
        // Reinterpret the array of bytes to an array of dwords
        // Note we want this to do [0x01, 0x02, 0x03, 0x04, ...] -> [0x04030201, ...]
        // not [0x00000001, 0x00000002, 0x00000003, 0x00000004]!
        _pbits = reinterpret_cast<uint32_t*>(pbytes);
    }

    BitArray::~BitArray()
    {
        // Only delete the bits if I own them
        if ( _ownBits )
        {
            delete[] _pbits;
        }
    }

    bool BitArray::Get(uint32_t  index) const
    {
        if (!CheckValid(index))
        {
            return false;
        }
        else
        {
            return (_pbits[index/WordSize] & (1 << (index & Mask))) != 0;
        }
    }

    void BitArray::Set(uint32_t  index, bool value)
    {
        if (CheckValid(index))
        {
            if (value)
            {
                _pbits[index/WordSize] |= 1U << (index & Mask);
            }
            else
            {
                _pbits[index/WordSize] &= ~(1U << (index & Mask));
            }
        }
    }

    void BitArray::SetAll(bool value)
    {
        uint32_t fill = (value ? (uint32_t )~0 : 0);

        for (uint32_t  i = 0; i < GetWordCount(); i++)
        {
            _pbits[i] = fill;
        }
    }

    uint32_t  BitArray::NextZeroBit(uint32_t  start) const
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

    uint32_t  BitArray::NextOneBit(uint32_t  start) const
    {
        _DEBUG_ASSERT_(start != NotFound);

        if (start == NotFound)
        {
            return NotFound;
        }

        while (start < Count())
        {
            if (Get(start))
            {
                return start;
            }

            start++;
        }

        return NotFound;
    }

    bool BitArray::AllBitsZero() const
    {
        for (uint32_t  i = 0; i < GetWordCount(); i++)
        {
            if (_pbits[i] != 0)
            {
                return false;
            }
        }

        return true;
    }

    uint32_t  BitArray::HighestOneBit() const
    {
        _DEBUG_ASSERT_(Count() != 0);
        if (Count() == 0)
        {
            return NotFound;
        }

        uint32_t  i = GetWordCount();
        do
        {
            i--;
            uint32_t bits = _pbits[i];
            if (bits != 0)
            {
                uint32_t  bit = 0;
                while ((bits >>= 1) != 0)
                {
                    bit++;
                }

                return i * WordSize + bit;
            }
        } while (i != 0);

        return NotFound;
    }

    uint32_t  BitArray::Count() const
    {
        return _count;
    }

    uint32_t  BitArray::Cardinality() const
    {
        uint32_t  words = GetWordCount();
        uint32_t  count = 0;

        for (uint32_t  i = 0; i < words; i++)
        {
            uint32_t bits = _pbits[i];

            while (bits != 0)
            {
                count++;
                bits &= bits - 1;
            }
        }

        return count;
    }

    const uint32_t * BitArray::GetNative(uint32_t & count) const
    {
        count = GetWordCount();
        return _pbits;
    }

    bool BitArray::CheckValid(uint32_t  index) const
    {
        _DEBUG_ASSERT_(index < _count);
        return index < _count;
    }

    uint32_t  BitArray::GetWordCount() const
    {
        return (_count + WordSize - 1) / WordSize;
    }

    BitArray& BitArray::operator=(const BitArray& other)
    {
        if (&other == this)
        {
            // Do nothing
        }
        else
        {
            _DEBUG_ASSERT_(other._count <= _count);

            if (other._count == _count)
            {
                memcpy(_pbits, other._pbits, GetWordCount()*sizeof(*_pbits));
            }
            else
            {
                memset(_pbits, 0, GetWordCount()*sizeof(*_pbits));
                memcpy(_pbits, other._pbits, other.GetWordCount()*sizeof(*_pbits));
            }
        }

        return *this;
    }

    BitArray& BitArray::And(const BitArray& other)
    {
        if (&other == this)
        {
            // ANDing with self does nothing
        }
        else
        {
            if (other._count == _count)
            {
                for (uint32_t  i = 0; i < GetWordCount(); i++)
                {
                    _pbits[i] &= other._pbits[i];
                }
            }
            else
            {
                _DEBUG_ASSERT_(false);
            }
        }

        return *this;
    }

    BitArray& BitArray::Or(const BitArray& other)
    {
        if (&other == this)
        {
            // ORing with self does nothing
        }
        else
        {
            if (other._count == _count)
            {
                for (uint32_t  i = 0; i < GetWordCount(); i++)
                {
                    _pbits[i] |= other._pbits[i];
                }
            }
            else
            {
                _DEBUG_ASSERT_(false);
            }
        }

        return *this;
    }

    BitArray& BitArray::Xor(const BitArray& other)
    {
        if (&other == this)
        {
            // XORing with self sets all bits to zero
            SetAll(false);
        }
        else
        {
            if (other._count == _count)
            {
                for (uint32_t  i = 0; i < GetWordCount(); i++)
                {
                    _pbits[i] ^= other._pbits[i];
                }
            }
            else
            {
                _DEBUG_ASSERT_(false);
            }
        }

        return *this;
    }

    BitArray& BitArray::Not()
    {
        for (uint32_t  i = 0; i < GetWordCount(); i++)
        {
            _pbits[i] = ~_pbits[i];
        }

        return *this;
    }

    bool BitArray::Equals(const BitArray& other)
    {
        if (&other == this)
        {
            // BitArray always equals itself.
            return true;
        }
        else if (this->Count() != other.Count())
        {
            // Different lengths, certainly not equal.
            _DEBUG_ASSERT_(false);
            return false;
        }
        else
        {
            uint32_t  count;
            const uint32_t * pthisBits = this->GetNative(count);
            const uint32_t * potherBits = other.GetNative(count);

            return memcmp(pthisBits, potherBits, count*sizeof(uint32_t )) == 0;
        }
    }
} // namespace Collections
} // namespace RTE
} // namespace HamJet