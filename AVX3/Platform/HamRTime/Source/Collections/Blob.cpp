/// Implementation  of a 'Blob' of data.
/// Allows management of a free-form array of bytes of an unknown structure.
///

#include "HamRTime/Collections/Blob.h"

#include "HamRTime/Diagnostics/Debug.h"


namespace HamJet {
namespace RTE {
namespace Collections
{

void Blob::Set( uint8_t* pbytes, uint32_t count )
{
    _pdata = ( count == 0 ) ? nullptr : pbytes;
    _ndata = ( _pdata == nullptr ) ? 0 : count;
}

uint8_t* Blob::Clear()
{
    uint8_t* presult = _pdata;
    _ndata = 0;
    _pdata = nullptr;
    return presult;
}

void Blob::Truncate( uint32_t newCount )
{
    _DEBUG_ASSERT_( newCount <= _ndata );
    if ( newCount < _ndata )
    {
        _ndata = newCount;
    }
}

void Blob::SetByte( uint32_t index, uint8_t value )
{
    _DEBUG_ASSERT_( index < _ndata );
    if ( index < _ndata )
    {
        _pdata[index] = value;
    }
}

uint8_t Blob::Byte( uint32_t index ) const
{
    _DEBUG_ASSERT_( index < _ndata );
    if ( index < _ndata )
    {
        return _pdata[index];
    }
    else
    {
        // PENDING:(WLF:) Is this safe? Is something relying on this? Such as for a NULL-Terminator?
        // It should probably _TRACE_ASSERT_() instead...
        return 0;
    }
}

}
}
}
// namespace HamJet::RTE::Collections
