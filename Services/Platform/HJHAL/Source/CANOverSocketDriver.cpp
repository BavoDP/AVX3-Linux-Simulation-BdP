/// Implementation of a CAN Over Socket Driver.
///

// Includes

#include "HJHAL/CANOverSocketDriver.h"
#include <string.h>
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "IPCProtocol/Protocol.h"

using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Data::Utilities;

using namespace HamJet::Protocols::IPCProtocol;
using namespace HamJet::Protocols::BaseProtocol;

namespace HamJet {
namespace Drivers
{
    // Constant Data
    // As an implementation detail, this driver sends CANMessages over a SocketDriver, so the data buffers must be sized appropriately
    static constexpr uint32_t MaximumBufferSize = SocketDriver::MaximumHeaderSize + CANMessage::MaxEncodedSize;

    /// CANOverSocketDriver Constructor
    ///
    CANOverSocketDriver::CANOverSocketDriver( SocketDriver& socket ) :
        CANDriver( nullptr, nullptr ),
        _socket( socket )
    {
        // Un-supported Error Counts
        // RxOverruns
        // TransmitErrors
        // ModeChanges
        // BusOffs
        // MissingAcks
        // ReceiveErrors
    }

    /// Send a single CAN frame via the CAN Device.
    /// @see    CANDriver::Send()
    ///
    bool CANOverSocketDriver::Send( const CANFrame& frame )
    {
        // Boundary checks
        static_assert( CANMessage::DataCapacity == CANFrame::DataCapacity, "Incompatible transport" );
        _DEBUG_ASSERT_( frame.DLC() <= CANMessage::DataCapacity );

        CANMessage message;
        CANFrameToMessage( message, frame );

        // Give the socket the instructions for what to do after it populates the header.
        // In this case, pack the CANMessage into the data pointer it gives us:
        auto processLambda = [&message]( uint8_t* pdata, uint32_t capacity ) -> uint32_t
        {
            Packer packer( pdata, capacity );
            packer.Add( &message );
            return packer.Size();
        };
        FunctorLambda<decltype( processLambda ), uint32_t, uint8_t*, uint32_t> processFunctor( &processLambda );

        uint8_t buffer[MaximumBufferSize];
        GetActiveSocket()->Send( buffer, MaximumBufferSize, processFunctor );

        Transmitted++;

        return true;
    }


    /// Fetch a single CAN frame from the receive queue.
    /// @see    CANDriver::Fetch()
    ///
    bool CANOverSocketDriver::Fetch( CANFrame& frame )
    {
        // Give the socket the instructions for what to do after it strips the header.
        // In this case, unpack the data it gives us into a CANMessage:
        CANMessage message;
        auto processLambda = [&message]( uint8_t* pdata, uint32_t fetched ) -> void
        {
            Unpacker unpacker( pdata, fetched );
            unpacker.Get( &message );
        };
        FunctorLambda<decltype( processLambda ), void, uint8_t*, uint32_t> processFunctor( &processLambda );

        uint8_t buffer[MaximumBufferSize];
        uint32_t fetched = GetActiveSocket()->Fetch( buffer, MaximumBufferSize, processFunctor );
        if ( fetched > 0 )
        {
            _DEBUG_ASSERT_( message.DLC <= CANFrame::DataCapacity );
            CANMessageToFrame( frame, message );
            frame.SetReceivedPortIndex( 0 );
            ReceivedAndQueued++;
        }

        return ( fetched > 0 );
    }


    /// Returns true if there is data to fetch
    /// @see    CANDriver::HasFramesToFetch()
    ///
    bool CANOverSocketDriver::HasFramesToFetch()
    {
        return GetActiveSocket()->HasDataToFetch();
    }


    void CANOverSocketDriver::DumpCounters()
    {
        Trace::WriteLine("CANOverUDPDriver:");
        Trace::WriteLine( "  Received          %u", ReceivedAndQueued );
        Trace::WriteLine( "  Transmitted       %u", Transmitted );
        Trace::WriteLine("");
    }


    void CANOverSocketDriver::ApplyFilter( CANFrameFilter filter )
    {
        // Filters not supported by this implementation
        (void)filter;
    }

    SocketDriver* CANOverSocketDriver::GetActiveSocket()
    {
        return &_socket;
    }

    void CANOverSocketDriver::CANMessageToFrame( CANFrame& to, const CANMessage& from, bool updateTimeStamp /* = true */ )
    {
        to.SetIdentifier( from.Arbitrator );
        to.SetData( from.Data, from.DLC );
        to.SetTimeStamp( updateTimeStamp ? SystemTick::GetTickCount() : from.TimeStamp );
    }

    void CANOverSocketDriver::CANFrameToMessage( CANMessage& to, const CANFrame& from, bool updateTimeStamp /* = true */ )
    {
        to.Arbitrator = from.Identifier();
        to.DLC = from.DLC();
        to.TimeStamp = updateTimeStamp ? SystemTick::GetTickCount() : from.TimeStamp();

        memcpy( to.Data, from.PeekData(), to.DataCapacity );
    }

}
}
