/// A type safe ordered list.
///

// Includes
#include <stdint.h>
#include <stddef.h>
#include <cstring>

#include "HamRTime/Collections/List.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Macros.h"
#include "HamRTime/Architecture.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Collections;

BaseList::BaseList(uint32_t capacity, uint32_t itemSize)
    : _index(0), _capacity(capacity),
     // Round up to the nearest aligned amount, but support byte and word sizes natively
     // PENDING: Brought over from bA2, do we need to do this or is sizeof(T) already aligned?
    _itemSize( itemSize == 1 ? 1 : itemSize == 2 ? 2 : ALIGN( itemSize, HamJet::RTE::Architecture::alignment ) )
{
    _DEBUG_ASSERT_(_itemSize != 0);
    _DEBUG_ASSERT_(_capacity < INT32_MAX);
    _pitems = new uint8_t[ALIGN((capacity * _itemSize), HamJet::RTE::Architecture::alignment)];
    _TRACE_ASSERT_(_pitems != nullptr);
}

BaseList::BaseList( uint32_t capacity, uint32_t itemSize, uint8_t* pstorage ) :
    _pitems( pstorage ),
    _index( 0 ),
    _capacity( capacity ),
    _itemSize( itemSize )
{
    _DEBUG_ASSERT_( _itemSize != 0 );
    _DEBUG_ASSERT_( _capacity < INT32_MAX );
    _TRACE_ASSERT_( _pitems != nullptr );
}

bool BaseList::Add(const void* pitem)
{
    if (_index == _capacity)
    {
        return false;
    }
    else
    {
        memcpy(_pitems + _itemSize * _index, pitem, _itemSize);
        _index++;

        return true;
    }
}

bool BaseList::Remove(const void* pitem)
{
    if (_index == 0)
    {
        // No items
        return false;
    }
    else
    {
        // Search from the back to the front as we assume the earlier
        // items don't really change. This definitely applies to a
        // timer list.
        for (int32_t  i = _index - 1; i >= 0; i--)
        {
            uint8_t* plocal = reinterpret_cast<uint8_t*>(_pitems) + _itemSize * i;

            if (memcmp(plocal, pitem, _itemSize) == 0)
            {
                // Found - Remove
                RemoveAt(i);
                return true;
            }
        }

        return false;
    }
}

void BaseList::RemoveAt(uint32_t index)
{
    // PENDING: Brought over from bA2, do we need to do the SystemHeap checks???
    //_DEBUG_ASSERT_(SystemHeap::IsValid(_pitems));

    if (index < _index)
    {
        // Index is valid (and maybe the last item)
        _index--;

        if (index < _index)
        {
            // Index ISN'T the last item
            uint8_t* plocal = _pitems + (_itemSize * index);

            // Remove by shifting all the others down
            memmove(plocal, plocal + _itemSize, _itemSize * (_index - index));
        }
        //_DEBUG_ASSERT_(SystemHeap::IsValid(_pitems));
    }
}

void* BaseList::Item(uint32_t index) const
{
    // PENDING: Brought over from bA2, do we need to do the SystemHeap checks???
    //_DEBUG_ASSERT_(SystemHeap::IsValid(_pitems));

    if (index >= _index)
    {
        return nullptr;
    }
    else
    {
        return reinterpret_cast<uint8_t*>(_pitems) + _itemSize * index;
    }
}

void BaseList::Clear()
{
    // PENDING: Brought over from bA2, do we need to do the SystemHeap checks???
    //_DEBUG_ASSERT_(SystemHeap::IsValid(_pitems));
    _index = 0;
}

int32_t BaseList::IndexOf(const void* pitem) const
{
    // PENDING: Brought over from bA2, do we need to do the SystemHeap checks???
    //_DEBUG_ASSERT_(SystemHeap::IsValid(_pitems));

    for (uint32_t i = 0; i < _index; i++)
    {
        uint8_t* plocal = reinterpret_cast<uint8_t*>(_pitems) + _itemSize * i;

        if (memcmp(plocal, pitem, _itemSize) == 0)
        {
            return (int32_t)i;
        }
    }

    return NotFound;
}

bool BaseList::Insert(uint32_t index, const void* pitem)
{
    // PENDING: Brought over from bA2, do we need to do the SystemHeap checks???
    // _DEBUG_ASSERT_(SystemHeap::IsValid(_pitems));

    if (_index == _capacity)
    {
        // Nowhere to put it
        return false;
    }
    else
    {
        if (index > _index)
        {
            // Add to the end if the index is past the last
            index = _index;
        }

        uint8_t* plocal = _pitems + _itemSize * index;

        // Shift the remaining down
        memmove(plocal + _itemSize, plocal, _itemSize * (_index - index));

        // Insert this one
        memcpy(plocal, pitem, _itemSize);
        _index++;

        // PENDING: Brought over from bA2, do we need to do the SystemHeap checks???
        //_DEBUG_ASSERT_(SystemHeap::IsValid(_pitems));
        return true;
    }
}
