/// Static class to keep track of whether the GUI is responding to commands.
/// All GUI comms must use the sequence numbers and register the commands they send with this class
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Collections/List.h"
// Defines

// Types

/// Notifies the GUI process of changes to display properties
///
namespace AVX3
{
class GUIManager
{
public:
    // Set the type (and hence rollover) of sequenceNumber here
    using SequenceNumber = uint8_t;

    /// Initialise the ViewModelManager
    ///
    static void Init();

    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Tick();

    /// Call this function whenever a message comes in on the GUI pipe
    ///
    static void HandleGUIMessages(const uint8_t* pdata, const uint32_t count);

    /// Get the next sequence number to put into a GUIAttribute update.
    /// RegisterCommand should be called if the Set function returns true
    ///
    static SequenceNumber NextSequenceNumber();

    /// Call this function to register a command that was sent.
    /// Keeps track of commands sent so that we can handle it if we
    /// don't get responses.
    ///
    static void RegisterCommand();

private:
    // Private constructor as this is a static class
    GUIManager() = delete;

    /// Parse the response currently in the responseBuffer
    /// (of the format [seq][result]) into the sequence number and result
    /// Done manually instead of using scanf_s to maintain portability to linux
    ///
    /// @return whether the response was valid
    ///
    static bool ParseResponse( SequenceNumber sequenceNumber, char* presult, uint32_t resultLength );

    static bool _initialised;

    // PENDING: Design this number
    static const uint32_t _MaxPendingAcks = 50;
    static HamJet::RTE::Collections::FixedSizeList<SequenceNumber, _MaxPendingAcks> _pendingAcks;
    static SequenceNumber _sequenceNumber;

    static const uint32_t _ResponseBufferSize = 128;
    static char _responseBuffer[_ResponseBufferSize];
    static uint32_t _responseIndex;

    /// Protocol definitions:
    // These need to be kept identical to that in SDUQTGUI/Protocol
    // The best way would be to share but currently SDUQTGUI needs some SCO work
    static const char* _pBadCommand;
    static const char* _pResultOK;
    static const char* _pResultError;
    static const char* _pResultUnknown;
};
}
