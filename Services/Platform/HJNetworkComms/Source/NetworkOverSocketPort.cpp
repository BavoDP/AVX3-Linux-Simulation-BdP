/// Defines NetworkPort that allows the sending and fetching of PDUs (Protocol Data Units)
/// over a Socket Driver
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Random.h"

#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"

#include "HJDataLinkComms/CANFrameBuffer.h"
#include "HJDataLinkComms/ICANFrameBufferPort.h"

#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"

#include "IPCProtocol/Protocol.h"

#include "HJNetworkComms/NetworkOverSocketPort.h"
#include "HJNetworkComms/NetworkService.h"


using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::Drivers;

namespace HamJet {
namespace Comms {
namespace Network
{

    // The Data buffers for sending and fetching need to leave room for the Socket message Header
    // Defined in the cpp so that builds that don't actually need this implementation can build without the IPCProtocol dependency
    constexpr uint32_t RequiredBufferSize = SocketDriver::MaximumHeaderSize + IPCProtocol::PDUMessage::MaxEncodedSize;

    NetworkOverSocketPort::NetworkOverSocketPort( HamJet::Comms::ISO11783::AddressClaimSTM* paddressClaimSTM,
                                                  SocketDriver& socket,
                                                  ISettable& txWaitingEvent,
                                                  uint32_t txQueueCapacity ) :
        NetworkPort( paddressClaimSTM ),
        _socket( socket ),
        _txWaitingEvent( txWaitingEvent ),
        _pduTxQueue( txQueueCapacity )
    {
    }

    bool NetworkOverSocketPort::HasDataToFetch()
    {
        return _socket.HasDataToFetch();
    }

    bool NetworkOverSocketPort::RequiresFlush()
    {
        return ( _pduTxQueue.Count() > 0 );
    }

    bool NetworkOverSocketPort::Flush()
    {
        // This is the ONLY spot that PDUBuffers are sent via the Socket,
        // and it is ONLY called from one thread

        // This takes ALL pending Buffers out of the PDUBuffer Queue and
        // sends them on the Socket (until it is full or we run out of frames)
        ISO11783::PDUBuffer* ppduBuffer = _pduTxQueue.Peek();

        while ( ppduBuffer != nullptr )
        {
            IPCProtocol::PDUMessage message( ppduBuffer->PDUContent.PGN(),
                                             ppduBuffer->PDUContent.DestinationAddress(),
                                             ppduBuffer->PDUContent.SourceAddress(),
                                             ppduBuffer->PDUContent.EncodedParameterGroupLength(),
                                             ppduBuffer->PDUContent.EncodedParameterGroup(),
                                             ppduBuffer->PDUContent.EncodedParameterGroupLength() );

            // Give the socket the instructions for what to do after it populates the header.
            // In this case, pack the PDUMessage into the data pointer it gives us:
            auto processLambda = [&message]( uint8_t* pdata, uint32_t capacity ) -> uint32_t
            {
                Packer packer( pdata, capacity );
                packer.Add( &message );
                return packer.Size();
            };
            FunctorLambda<decltype( processLambda ), uint32_t, uint8_t*, uint32_t> processFunctor( &processLambda );

            uint8_t buffer[RequiredBufferSize];
            _socket.Send( buffer, RequiredBufferSize, processFunctor );

            ISO11783::PDUBuffer* pcheck = _pduTxQueue.Dequeue( true );
            // Check that what we sent is what we dequeued
            _DEBUG_ASSERT_( pcheck == ppduBuffer );
            ppduBuffer = _pduTxQueue.Peek();
        }

        // We've completely flushed everything now, so return false
        return false;
    }

    bool NetworkOverSocketPort::HasCommsConnected()
    {
        // PENDING: Does this mean anything?
        // I can't find where it's even used...
        return true;
    }

    ISO11783::PDUBuffer* NetworkOverSocketPort::Fetch()
    {
        ISO11783::PDUBuffer* ppduBuffer = nullptr;

        // Give the socket the instructions for what to do after it strips the header.
        // In this case, unpack the data it gives us into a CANMessage:
        IPCProtocol::PDUMessage message;
        auto processLambda = [&message]( uint8_t* pdata, uint32_t fetched ) -> void
        {
            Unpacker unpacker( pdata, fetched );
            unpacker.Get( &message );
        };
        FunctorLambda<decltype( processLambda ), void, uint8_t*, uint32_t> processFunctor( &processLambda );

        uint8_t buffer[RequiredBufferSize];
        uint32_t fetched = _socket.Fetch( buffer, RequiredBufferSize, processFunctor );
        if ( fetched > 0 )
        {
            // It is assumed that PDUMessages use the ISO11783 Address space
            auto destinationAddress = static_cast<ISO11783Protocol::Address>( message.DestinationAddress );
            auto sourceAddress = static_cast<ISO11783Protocol::Address>( message.SourceAddress );

            // This now checks ALL Addresses claimed by the Port (as well as 'Broadcast')
            if ( AddressMatches( destinationAddress ) )
            {
                // PDUMessage is for this node so process it to get a PDU
                // -:NETOVERUDPPORTPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
                ppduBuffer = ISO11783::PDUPool::Claim();
                if ( ppduBuffer != nullptr )
                {
                    bool initialised = ppduBuffer->PDUContent.Initialise( message.PGN,
                                                                          destinationAddress,
                                                                          sourceAddress,
                                                                          message.DataLength,
                                                                          SystemTick::GetTickCount() );
                    if ( !initialised )
                    {
                        // -:NETOVERUDPPORTPDUOWNERCLAIM:-
                        ppduBuffer->ReleaseClaim();
                        ppduBuffer = nullptr;

                        _pduUnfetched++;
                        Trace::WriteLine("%s - Failed to initialise PDU", __FUNCTION__);
                    }
                    else
                    {
                        // Copy in the data too
                        for ( uint32_t i = 0; i < message.DataLength; i++ )
                        {
                            ppduBuffer->PDUContent.AddByte( i, message.Data[i] );
                        }
                    }
                }
                else
                {
                    _pduUnfetched++;
                    Trace::WriteLine("%s - Fail to claim PDU", __FUNCTION__);
                }
            }
            else
            {
                // PDUMessage is NOT for this node so just drop it
            }
        }

        return HandleFetchedPDU( ppduBuffer );
    }

    bool NetworkOverSocketPort::Send( ISO11783::PDUBuffer& pduBuffer )
    {
        bool sendOk = false;

        if ( IsCommsEstablished() )
        {
            sendOk = SendFrom( pduBuffer, LocalAddress() );
        }
        else
        {
            Trace::WriteLine( "%s - Address is NULL", __FUNCTION__ );
        }
        return sendOk;
    }

    bool NetworkOverSocketPort::SendFrom( ISO11783::PDUBuffer& pduBuffer, HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        bool sendOk = false;

        // Check here for AddressMatches so we ONLY allow sending from Addresses we have claimed, BUT NOT if we're sending an AddressClaim PG - that
        // can go from whatever address it bloody well likes - even 'AddressNull' in the case of sending "Cannot Claim Address"!
        if ( AddressMatches( sourceAddress ) || ( pduBuffer.PDUContent.PGN() == ISO11783Protocol::PGNumber::PGNAddressClaimed ) )
        {
            // Set PDU source address to the specified address
            pduBuffer.PDUContent.SetSourceAddress( sourceAddress );

            if ( _pduTxQueue.Enqueue( pduBuffer ) )
            {
                _pdusSent++;
                _txWaitingEvent.Set();
                sendOk = true;
            }
            else
            {
                _pdusUnsent++;
                Trace::WriteLine( "%s - Unable to Enqueue PDU", __FUNCTION__ );
            }
        }
        else
        {
            Trace::WriteLine( "%s - Invalid address", __FUNCTION__ );
        }

        return sendOk;
    }
}
}
}
