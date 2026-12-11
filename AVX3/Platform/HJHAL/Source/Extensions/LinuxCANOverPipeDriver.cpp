///
/// Implementation of a CAN Over Pipe Driver.
///
/// @file   LinuxCANOverPipeDriver.cpp
/// @date   09/04/2015
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Timing/SystemTick.h"

#include "HamRTime/Extensions/Blocking/LinuxReactor.h"
#include "HJHAL/Extensions/LinuxCANOverPipeDriver.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Comms;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{
    // Local routines
    void RunCANReactor( void * arg );

    /// CANOverPipeDriver Constructor
    ///
    CANOverPipeDriver::CANOverPipeDriver( const char* ppipeName,
                                          ISettable* prxEvent,
                                          ISettable* ptxEvent,
                                          ISettable* pupEvent )
        : CANDriver(nullptr, ptxEvent)
    {
        _notConnected = true;

        // Un-supported Error Counts
        // RxOverruns
        // TransmitErrors
        // ModeChanges
        // BusOffs
        // MissingAcks

        // Supported Error Counts
        ReceiveErrors = 0;

        // Create pipe driver and reactor
        _preactor = new Reactor();

        ClientPipe* ppipe = new ClientPipe( ppipeName, this, pupEvent );

        _ppipeDriver = new FormattedPipeDriver<IPCProtocol::CANMessage>( *ppipe, BaseProtocol::MessageFormat::CAN, prxEvent );

        _preactor->Add( ppipe );

        StartReactor();

    }


    /// CANOverPipeDriver Constructor without pipe initialisation
    /// Used in extensions based on this driver that will initialise
    /// pipes and the reactor themselves.
    ///
    CANOverPipeDriver::CANOverPipeDriver( ISettable* ptxEvent )
        : CANDriver(nullptr, ptxEvent)
    {
    }


    CANOverPipeDriver::~CANOverPipeDriver()
    {
        // Stop the reactor thread
        _preactor->WaitStopped();     // calls Stop() then waits for Run() to finish
        if (_reactorThread.joinable())
            _reactorThread.join();

    }


    /// Send a single CAN frame via the CAN Device.
    /// @see    CANDriver::Send()
    ///
    bool CANOverPipeDriver::Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame )
    {
        // Boundary checks
        _DEBUG_ASSERT_( frame.DLC() <= 8 );

        IPCProtocol::CANMessage CANPipeMessage;
        CANPipeMessage.Arbitrator = frame.Identifier();
        CANPipeMessage.DLC = frame.DLC();
        CANPipeMessage.TimeStamp = HamJet::RTE::Timing::SystemTick::GetTickCount();

        memcpy( CANPipeMessage.Data, frame.PeekData(), sizeof( CANPipeMessage.Data ) );

        _ppipeDriver->Write( &CANPipeMessage );

        Transmitted++;

        ISettable::SafeSet( _ptxEvent );

        return true;

    }


    void CANOverPipeDriver::CANMessageToFrame( HamJet::Protocols::BaseProtocol::CANFrame& to, const IPCProtocol::CANMessage& from)
    {
        to.SetIdentifier( from.Arbitrator );
        to.SetReceivedPortIndex( 0 );

        to.SetData( from.Data, from.DLC );

        to.SetTimeStamp( SystemTick::GetTickCount() );
    }

    /// Fetch a single CAN frame from the receive queue.
    /// @see    CANDriver::Fetch()
    ///
    bool CANOverPipeDriver::Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame )
    {
        IPCProtocol::CANMessage CANPipeMessage;

        int readCount = _ppipeDriver->Read( &CANPipeMessage );

        if ( readCount > 0 )
        {
            if (!FilterIdentifier(CANPipeMessage.Arbitrator))
            {
                // Throw away the frame as it doesn't match any identifier filters
                return false;
            }
            CANMessageToFrame(frame, CANPipeMessage);
            // Incrementing 'Received' here matches the behaviour of the real CANs
            // where filtering is applied BEFORE the receive interrupt
            ReceivedAndQueued++;

            return true;
        }
        else
        {
            return false;
        }

    }


    /// Returns true if there is data to fetch
    /// @see    CANDriver::HasFramesToFetch()
    ///
    bool CANOverPipeDriver::HasFramesToFetch()
    {
        return (!_ppipeDriver->IsEmpty());

    }


    void CANOverPipeDriver::DumpCounters()
    {
        Trace::WriteLine("LinuxCANOverPipeDriver:");
        Trace::WriteLine( "  Received & Queued %u", ReceivedAndQueued );
        Trace::WriteLine( "  ReceiveErrors     %d", ReceiveErrors );
        Trace::WriteLine( "  Transmitted       %u", Transmitted );
        Trace::WriteLine("");
    }


    /// Applies an identifier filter on received frames
    /// @see CANDriver::ApplyFilter()
    ///
    void CANOverPipeDriver::ApplyFilter( CANFrameFilter filter )
    {
        _filters.Add( filter );
    }


    /// Filter implementation that determines whether the identifier matches
    /// the filter or not.
    ///
    /// @param  identifier  CAN frame identifier
    ///
    /// @return Returns true if the identifier matches a filter, false otherwise.
    ///
    bool CANOverPipeDriver::FilterIdentifier(uint32_t identifier)
    {
        uint32_t filterCount = _filters.Count();

        for ( uint_fast8_t i = 0; i < filterCount; i++)
        {
            if ((identifier & _filters.Item(i)->Mask) == _filters.Item( i )->Identifier )
            {
                return true;
            }
        }

        if (filterCount == 0)
        {
            return true;
        }
        else
        {
            return false;
        }

    }


    /// Called by reactor when data received event is triggered
    ///
    bool CANOverPipeDriver::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
    {
        if ( _ppipeDriver != NULL )
        {
            // This call to Dispatch causes the rxEvent passed into this object to
            // be set. This unblocks the consumer which can then call Fetch to fetch
            // frames to process.
            if (!_ppipeDriver->Dispatch(psource, pbuffer, count))
            {
                ReceiveErrors++;
            }
        }

        return true;

    }


    /// Start the reactor and create reactor thread
    ///
    void CANOverPipeDriver::StartReactor()
    {
        // Start thread for the reactor
        _reactorThread = std::thread([this] { _preactor->Run(); });
    }


    /// Run the reactor
    ///
    void RunCANReactor( void * arg )
    {
        Reactor * preactor = (Reactor *)arg;

        preactor->Run();

    }

}
}
