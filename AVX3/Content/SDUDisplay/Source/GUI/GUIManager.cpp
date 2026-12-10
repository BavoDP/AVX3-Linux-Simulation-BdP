/// Static class to keep track of whether the GUI is responding to commands.
/// All GUI comms must use the sequence numbers and register the commands they send with this class
///

// Includes
#include "HamRTime/Compatibility.h"
#include "GUIManager.h"
#include <string.h>
#include <stdlib.h>
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "DisplayModelManager.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::System::PropulsionLineMap;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;

// Types

// External Functions & Data

// Global data

// Local data
HamJet::RTE::Collections::FixedSizeList<GUIManager::SequenceNumber, GUIManager::_MaxPendingAcks> GUIManager::_pendingAcks;
GUIManager::SequenceNumber GUIManager::_sequenceNumber = 0;
bool GUIManager::_initialised = false;
char GUIManager::_responseBuffer[_ResponseBufferSize] = { '\0' };
uint32_t GUIManager::_responseIndex = 0;

/// Protocol definitions:
// These need to be kept identical to that in SDUQTGUI/Protocol
// The best way would be to share but currently SDUQTGUI needs some SCO work
const char* GUIManager::_pBadCommand = "Bad cmd\n";
const char* GUIManager::_pResultOK = " OK\n";
const char* GUIManager::_pResultError = " ER";
const char* GUIManager::_pResultUnknown = " ??\n";

// Constant data

// Local Functions

// Class Implementation

void GUIManager::Init()
{
    _sequenceNumber = 0;
    _initialised = true;
}

void GUIManager::Tick()
{
    // Nothing to do
    // PENDING: Remove?
}

GUIManager::SequenceNumber GUIManager::NextSequenceNumber()
{
    if ( !_initialised )
    {
        _DEBUG_ASSERT_( false );
        return 0;
    }
    return _sequenceNumber++;
}

void GUIManager::RegisterCommand()
{
    if (!_initialised )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        bool success = _pendingAcks.Add( _sequenceNumber );
        // If this fails our MaxPendingAcks is too low
        // or we're not getting responses from the GUI
        if ( !success )
        {
            // we've lost the GUI. PENDING:Action here
            //_DEBUG_ASSERT_( false );
        }
    }
}

void GUIManager::HandleGUIMessages( const uint8_t* pdata, const uint32_t count )
{
    // All results other than the "Bad cmd" result are 3 chars + '\0'
    SequenceNumber sequenceNumber = 0;
    const uint32_t maxResultLength = 4;
    char result[maxResultLength];
    // Copy the data into the response buffer and process whenever we hit an end
    for ( uint32_t i = 0; i < count; i++ )
    {
        char c = pdata[i];
        if ( c == '\n' || c == '\0' )
        {
            _responseBuffer[_responseIndex] = '\0';
            // process _responseBuffer[0:responseIndex]
            if ( strcasecmp( _pBadCommand, _responseBuffer ) == 0 )
            {
                // The GUI is not recognising our commands
                // PENDING: Recovery action?
                _DEBUG_ASSERT_( false );
            }
            else
            {
                if ( !ParseResponse( sequenceNumber, result, maxResultLength ) )
                {
                    // couldn't parse the response
                    // PENDING: Action?
                    // _DEBUG_ASSERT_( false );
                }
                else
                {
                    // Go find the id in our pending list
                    // and do something
                    int32_t index = _pendingAcks.IndexOf( sequenceNumber );
                    if ( index == HamJet::RTE::Collections::List<SequenceNumber>::NotFound )
                    {
                        // Got an ack for something we didn't send??
                        // PENDING: Action?
                        //_DEBUG_ASSERT_( false );
                    }
                    else
                    {
                        // OK or Error or Unknown is fine with us for now
                        // It means the comms are up. Later on we might do something here.
                        _pendingAcks.RemoveAt( index );
                    }
                }
            }
            // Response has been processed
            _responseIndex = 0;
        }
        else
        {
            _responseBuffer[_responseIndex] = c;
            if ( _responseIndex < _ResponseBufferSize - 1 )
            {
                _responseIndex++;
            }
            else
            {
                _DEBUG_ASSERT_( false );
            }
        }
    }
}

bool GUIManager::ParseResponse( SequenceNumber sequenceNumber, char* presult, uint32_t resultLength )
{
    // Note if the width of the SequenceNumber changes this format needs to change too
    static_assert( sizeof( SequenceNumber ) == sizeof( uint8_t ), "Format needs to change" );
    // For portability between Win32 and Linux, manually parse the response
    // Format is "%Xhh%s"
    const uint32_t seqWidth = 2;
    char seq[seqWidth + 1];
    seq[0] = _responseBuffer[0];
    seq[1] = _responseBuffer[1];
    seq[2] = '\0';
    // seq should always be less than 0xFF but let's make sure
    uint64_t temp = strtol( seq, nullptr, 16 );
    if ( temp > 0xFF )
    {
        // strtol failed (overflow)
        return false;
    }
    if ( temp == 0 )
    {
        if ( seq[0] != '0' || seq[1] != '0' )
        {
            // strtol failed (returned zero when at least one byte of seq wasn't zero)
            return false;
        }
    }
    sequenceNumber = static_cast<SequenceNumber>( temp & 0xFF );
    // Copy the whole length of the result buffer
    // or everything that's in the response buffer
    // Or to the first '\0' in the response buffer
    // Whichever is smaller
    uint32_t toCopy = resultLength;
    if ( toCopy > _responseIndex - seqWidth )
    {
        toCopy = _responseIndex - seqWidth;
    }
    for ( uint8_t i = 0; i < toCopy; i++ )
    {
        presult[i] = _responseBuffer[i + seqWidth];
        if ( presult[i] == '\0' )
        {
            break;
        }
    }
    presult[resultLength - 1] = '\0';
    return true;
}
