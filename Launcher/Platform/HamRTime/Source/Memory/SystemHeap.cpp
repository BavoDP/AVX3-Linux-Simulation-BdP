/// Provides the system wide allocate only heap via new() and delete()
///
/// @file   SystemHeap.cpp
/// @date    03/11/2015
///

// Includes
#include <stdint.h>

#include "HamRTime/Memory/SystemHeap.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;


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
namespace Memory
{
    bool SystemHeap::_locked = false;

    void* SystemHeap::Acquire( size_t size )
    {
        // Warn if allocating when locked
        CheckIsUnlocked();

        // Shouldn't be too big - Warn if it is
        _DEBUG_ASSERT_( (size + _HeaderSize) <= _MaxSize );
        Trace::WriteLineIf( (size + _HeaderSize) > _MaxSize, "%s: MaxSize exceeded!!! DANGER WILL ROBINSON!!!", __FUNCTION__ );

        void* pitem = _heap.Acquire( size + _HeaderSize );
        _TRACE_ASSERT_( pitem != nullptr );

        uint16_t* pheader = (uint16_t*)pitem;
        pheader[0] = _Guard;
        pheader[1] = (uint16_t)size;

        // Guard at the end as well.  Assumes there is free heap...
        *(uint16_t*)( ((uint8_t*)pitem) + size + _HeaderSize ) = _Guard;

        Trace::WriteLineIf( _TraceOn, "%s(%u)", __FUNCTION__, size );
        return (uint8_t*)pitem + _HeaderSize;
    }

    uint8_t SystemHeap::Usage()
    {
        return ( _heap.Used() * 100 ) / _heap.Capacity();
    }

    uint16_t SystemHeap::BytesFree()
    {
        return _heap.Capacity() - _heap.Used();
    }

    bool SystemHeap::IsValid( void* pitem )
    {
        if ( !_heap.OwnsItem(pitem) )
        {
            return false;
        }
        else
        {
            uint16_t * pheader = ((uint16_t*)pitem) - 2;

            if ( *pheader != _Guard )
            {
                return false;
            }
            else
            {
                uint16_t length = pheader[1];

                if ( length > _MaxSize )
                {
                    return false;
                }
                else
                {
                    pheader = (uint16_t*)( ((uint8_t*)pitem) + length );

                    if ( *pheader != _Guard )
                    {
                        return false;
                    }
                    else
                    {
                        return true;
                    }
                }
            }
        }
    }

    void SystemHeap::Validate()
    {
    }

    void SystemHeap::Lock()
    {
        // If you think you're locking the system heap and someone else has already locked it you probably have a problem
        CheckIsUnlocked();
        _locked = true;
        Trace::WriteLine( "%s(): Used = %u / %u", __FUNCTION__, _heap.Used(), _heap.Capacity() );
    }

    void SystemHeap::CheckIsUnlocked()
    {
        // We're expecting the Heap to be unlocked - Warn if it isn't
        _DEBUG_ASSERT_( !_locked );
        Trace::WriteLineIf( _locked, "%s: SystemHeap LOCKED!!! DANGER WILL ROBINSON!!!", __FUNCTION__ );
    }

}
}
}
// namespace HamJet::RTE::Memory
