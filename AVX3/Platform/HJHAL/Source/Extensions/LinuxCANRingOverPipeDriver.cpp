///
/// Linux CAN driver for the ring bus using pipes
///
/// @file   LinuxCANRingOverPipeDriver.cpp
/// @date   12/04/2016
///

// Includes
#include <windows.h>

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJHAL/Extensions/LinuxCANRingOverPipeDriver.h"

using namespace HamJet::Protocols;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace Drivers
{

    /// CANRingOverPipeDriver Constructor
    ///
    CANRingOverPipeDriver::CANRingOverPipeDriver( const char* ppipeName1, 
                                          const char* ppipeName2,
                                          ISettable* prxEvent, 
                                          ISettable* ptxEvent, 
                                          ISettable* pup1Event, 
                                          ISettable* pup2Event  )
    : CANOverPipeDriver(ptxEvent),
      _lastMsgType(MessageType::DuplicateMessage), _txTimeStamp(0), _txIdentifier(0), 
      _txd( false ), _prxEvent( prxEvent )
    {
        // Assume the ring is working on startup
        SetRingStatus( RingStatus::Working );
        // Create pipe drivers and reactor
        _preactor = new Reactor();

        // Error Counts set-up in CANOverPipeDriver constructor
        // The Ring Driver supports no additional Error Counts...

        ClientPipe * ppipe1 = new ClientPipe(ppipeName1, this, pup1Event);

        _ppipeDriver1 = new FormattedPipeDriver<IPCProtocol::CANMessage>( *ppipe1, BaseProtocol::MessageFormat::CAN, prxEvent );

        _preactor->Add( ppipe1 );

        /// PENDING: CANRingEmulator, see LinuxCANRingOverPipeDriver.h
        ///
        (void)ppipeName2;
        (void)pup2Event;
        (void)_ppipeDriver2;
        //ClientPipe * ppipe2 = new ClientPipe( ppipeName2, this, pup2Event );
        //_ppipeDriver2 = new FormattedPipeDriver<IPCProtocol::CANMessage>( *ppipe2, BaseProtocol::MessageFormat::CAN, prxEvent );
        //_preactor->Add( ppipe2 );

        StartReactor();

    } // CANRingOverPipeDriver


    CANRingOverPipeDriver::~CANRingOverPipeDriver()
    {

    } // ~CANRingOverPipeDriver

    /// Send a single CAN frame via the CAN Device.
    /// @see    CANDriver::Send()
    ///
    bool CANRingOverPipeDriver::Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame )
    {
        if (_txd)
        {
            // The _txd flag hasn't been cleared since the last time we called sent
            // This means there is a broken ring.

            /// PENDING: CANRingEmulator, see LinuxCANRingOverPipeDriver.h
            ///
            //Trace::WriteLineIf(Trace&&_ringStatus==RingStatus::Working, "%s - Didn't recieve last sent message back so changing to RingStatus::Broken", __FUNCTION__);
            //_ringStatus = RingStatus::Broken;
        }
        bool sent;

        if ( _ringStatus == RingStatus::Working )
        {
            // Ring is working - just send on pipe1
            _ppipeDriver = _ppipeDriver1;
            // Get parent class to send
            sent = CANOverPipeDriver::Send( frame );
            if (sent)
            {
                Transmitted++;
            }
        }
        else
        {
            // Ring is BROKE
            // Send on both pipes. CanOverPipeDriver::Send AWLAYS returns true
            // so don't need any complicated logic for return value here.
            _ppipeDriver = _ppipeDriver1;
            sent = CANOverPipeDriver::Send( frame );
            if (sent)
            {
                Transmitted++;
            }
            /// PENDING: CANRingEmulator, see LinuxCANRingOverPipeDriver.h
            /*
            _ppipeDriver = _ppipeDriver2;
            sent = CANOverPipeDriver::Send(frame);
            if (sent)
            {
                Transmitted++;
            }
            */
        }
        _txd = true;
        _txTimeStamp = HamJet::RTE::Timing::SystemTick::GetTickCount();
        _txIdentifier = frame.Identifier();
        return sent;

    } // Send


    /// Returns true if there is data to fetch
    /// @see    CANDriver::HasFramesToFetch()
    ///
    bool CANRingOverPipeDriver::HasFramesToFetch()
    {
        return (!_items.IsEmpty());

    } // HasFramesToFetch


    void CANRingOverPipeDriver::DumpCounters()
    {
        Trace::WriteLine("LinuxCANRingOverPipeDriver:");
        Trace::WriteLine( "  Received & Queued %u", ReceivedAndQueued );
        Trace::WriteLine( "  ReceiveErrors     %d", ReceiveErrors );
        Trace::WriteLine( "  Transmitted       %u", Transmitted );
        Trace::WriteLine("");
    }


    /// Fetch a single CAN frame from the receive queue.
    /// @see    CANDriver::Fetch()
    ///
    bool CANRingOverPipeDriver::Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame )
    {
        if (_items.IsEmpty())
        {
            // Nothing to fetch. False advertising.
        }
        else
        {
            IPCProtocol::CANMessage* pcanMessage = _items.Tail();
            CANMessageToFrame(frame, *pcanMessage);
            ReceivedAndQueued++;
            _items.Dequeue();

            return true;
        }
        return false;
    } // Fetch

    /// Called by reactor when data received event is triggered
    ///
    bool CANRingOverPipeDriver::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
    {
        // Temporarily unpack to check the fields.
        IPCProtocol::GenericPipeMessage message;
        if ( !message.UnpackFromBytes( pbuffer, count ) )
        {
            // Bad message - ignore
            ReceiveErrors++;
        }
        else if ( !FormattedPipeDriverBase::CheckGenericPipeMessage( pbuffer, count, BaseProtocol::MessageFormat::CAN ) )
        {
            // Bad message - ignore
            ReceiveErrors++;
        }
        else
        {
            // Unpack to IPCProtocol::CANMessage
            IPCProtocol::CANMessage message;
            bool validFrame = message.UnpackFromBytes( pbuffer, count );
            /// PENDING: CANRingEmulator, see LinuxCANRingOverPipeDriver.h
            (void)psource;
            /*
            uint32_t identifier = message.Arbitrator;
            uint32_t timeDifference = (SystemTick::GetTickCount() -  _txTimeStamp);
            // Is this the frame we just sent ?
            if ((identifier == _txIdentifier) && (timeDifference < 10) && (_txd))
            {
                // This is the frame we just sent coming back ground the ring.
                // Ring is working
                _txd = false;
                Trace::WriteLineIf(Trace&&_ringStatus==RingStatus::Broken, "%s - Recieved last sent message back so changing to RingStatus::Working", __FUNCTION__);
                _ringStatus = RingStatus::Working;
                _lastMsgType = MessageType::DuplicateMessage;
                validFrame = false;
            }
            else
            {
                if (_lastMsgType == MessageType::DuplicateMessage)
                {
                    // Last message was a duplicate, so this must be a new one
                    _lastMsgType = MessageType::NewMessage;
                    validFrame = true;
                }
                else
                {
                    // Last frame was a new message, so this one could be a duplicate
                    // Check whether from same pipe connection
                    if (_plastPipe != (Pipe*)psource)
                    {
                        // This message is from a different port to the last one
                        if (identifier == _txIdentifier)
                        {
                            // Identifier is the same, so is a duplictae from other ring half.
                            // Ring is working ok, discard message
                            _lastMsgType = MessageType::DuplicateMessage;
                            Trace::WriteLineIf(Trace&&_ringStatus==RingStatus::Broken, "%s - Got same msg on both ports so changing to RingStatus::Working", __FUNCTION__);
                            _ringStatus = RingStatus::Working;
                            validFrame = false;
                        }
                        else
                        {
                            // Last two messages were on different ports with different identifiers
                            // Ring must be BROKE
                            _lastMsgType = MessageType::NewMessage;
                            Trace::WriteLineIf(Trace&&_ringStatus==RingStatus::Working, "%s - Last two messages were on different ports with different identifiers so changing to RingStatus::Broken", __FUNCTION__);
                            _ringStatus = RingStatus::Broken;
                            validFrame = true;
                        }
                    }
                    else
                    {
                        // Two messages in a row on same port
                        // Ring must be BROKE
                        _lastMsgType = MessageType::NewMessage;
                        Trace::WriteLineIf(Trace&&_ringStatus==RingStatus::Working, "%s - Two messages in a row on same port so changing to RingStatus::Broken", __FUNCTION__);
                        _ringStatus = RingStatus::Broken;
                        validFrame = true;
                    } // Same pipe check
                } // Duplicate message check
            } // Same frame returned

            // Record the port and identifier of the current frame for the next rx interrupt
            _plastPipe = (Pipe*) psource;
            _txIdentifier = identifier;
            */
            if (!validFrame)
            {
                // Invalid frame - silently drop
            }
            else
            {
                if ( _items.IsFull() )
                {
                    // Ran out of room in queue
                    // Silently drop frame
                }
                else
                {
                    IPCProtocol::CANMessage *pqueuedMessage = _items.Head();
                    pqueuedMessage->Arbitrator = message.Arbitrator;
                    pqueuedMessage->TimeStamp = message.TimeStamp;
                    pqueuedMessage->DLC = message.DLC;
                    memcpy(pqueuedMessage->Data, message.Data, message.DLC);
                    _items.Enqueue();
                }
            }
            ISettable::SafeSet(_prxEvent);
        } // Valid message check

        return true;

    } // Dispatch


} // namespace Drivers
} // namespace HamJet
