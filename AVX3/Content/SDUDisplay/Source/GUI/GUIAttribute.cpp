/// Static class to keep track of whether the GUI is responding to commands.
/// All GUI comms must use the sequence numbers and register the commands they send with this class
///
/// @file   GUIAttribute.cpp
/// @date   10/04/2019
///

// Includes
#include "GUI/GUIAttribute.h"
#include "HamRTime/Diagnostics/Debug.h"

using AVX3::BaseGUIAttribute;
using HamJet::Drivers::PipeDriver;

// Static storage for the driver pointer
PipeDriver* BaseGUIAttribute::_pdriver = nullptr;

void BaseGUIAttribute::Init( PipeDriver& guiPipe )
{
    // Should only be assigned in one place
    _DEBUG_ASSERT_( _pdriver == nullptr );
    _pdriver = &guiPipe;
}

BaseGUIAttribute::BaseGUIAttribute( const char* pparentName, const char* pattributeName )
{
    // cache the start of the command here
    // Leave 2 chars for a sequence number
    // Note if the width of the SequenceNumber changes this format needs to change too
    static_assert( sizeof( GUIManager::SequenceNumber ) == sizeof( uint8_t ), "Format needs to change" );
    _commandLength = HamJet::RTE::Utilities::StringHelper::Format( _commandBuffer, _MaxCommandLength, "00 %s %s", pparentName, pattributeName );
}

uint32_t BaseGUIAttribute::LastChanged()
{
    return _lastChanged;
}

bool BaseGUIAttribute::NotifyChanged()
{
    uint32_t sent = 0;
    uint32_t offset = _commandLength;
    // Assume that these calls will succeed. Format will DEBUG_ASSERT if they do not, and all strings that pass through here are hard-coded,
    // so this should always succeed.
    offset += HamJet::RTE::Utilities::StringHelper::Format( _commandBuffer + offset, ( _MaxCommandLength - offset ), " " );
    offset += InsertValueString( offset );
    offset += HamJet::RTE::Utilities::StringHelper::Format( _commandBuffer + offset, ( _MaxCommandLength - offset ), "\n" );
    // Add the sequence number in the space at the start
    // Remove the null terminator Format will put where we want a space
    uint32_t sequence = HamJet::RTE::Utilities::StringHelper::Format( _commandBuffer, 3, "%02X", GUIManager::NextSequenceNumber() );
    _DEBUG_ASSERT_( sequence == 2 );
    _commandBuffer[2] = ' ';
    if ( _pdriver != nullptr )
    {
        sent = _pdriver->Write( (const uint8_t*)_commandBuffer, offset );
    }
    else
    {
        // Something has tried to NotifyChanged before we've been initialised
        // with a PipeDriver
        _DEBUG_ASSERT_( false );
    }
    if ( sent == offset )
    {
        GUIManager::RegisterCommand();
        return true;
    }
    else
    {
        return false;
    }
}