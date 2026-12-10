///
/// The NetworkService provides a way of interacting with the NetworkPorts
/// the node communicates on.
///

// Includes
#include "BaseProtocol/IParameterGroup.h"

#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"

#include "HJNetworkComms/NetworkPort.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Collections/Blob.h"

#include "HJDataLinkComms/DatablockPool.h"
#include "NMEA2000Protocol/Protocol.h"

using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Comms;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Collections;

using namespace HamJet::Protocols::ISO11783Protocol;


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace Network
{
    // Types

    // External Functions & Data

    // Global data

    // Local data
    NetworkService::NetworkPorts NetworkService::_networkPorts;
    LoopbackPort* NetworkService::_ploopbackPort = nullptr;


    // Metrics
    uint16_t NetworkService::_pdusUnsent = 0;


    // Constant data

    // Local Functions

    // Class Implementation

// public:

    /// Add a network port so that it can be used for sending parameter groups
    ///
    NetworkPortReference NetworkService::AddNetworkPort( NetworkPort& networkPort )
    {
        NetworkPortReference networkReference = ( 1 << _networkPorts.Count() );
        bool added = _networkPorts.Add( networkPort );

        _DEBUG_ASSERT_( added );
        if ( !added )
        {
            return 0;
        }
        networkPort.SetNetworkReference( networkReference );

        // Start the address claim now that the port has
        // been added to the service as network port is
        // now available to handle any triggered events
        // or state changes.
        networkPort.StartAddressClaim();

        return networkReference;
    }

    bool NetworkService::AddLoopbackPort( LoopbackPort& port )
    {
        _DEBUG_ASSERT_( _ploopbackPort == nullptr );
        if ( _ploopbackPort == nullptr )
        {
            _ploopbackPort = &port;
            return true;
        }
        return false;
    }


    /// Send a parameter group to a particular network or to all the networks
    /// owned by the NetworkService. The purpose of this function is to
    /// convert a parameter group into a PDU containing an encoded parameter
    /// group and then to send that PDU.
    ///
    //PENDING:(WLF:) MAKE THIS USE A REFERENCE!!!
    bool NetworkService::Send( const BaseProtocol::IParameterGroup* pparameterGroup,
                               NetworkPortReference networkReference /* = AllNetworks */,
                               ISO11783Protocol::Address destinationAddress  /* = HamJet::Protocols::ISO11783Protocol::AddressGlobal */ )
    {
        bool allSentSuccessfully = true;

        // Check to see if any referenced network port can send before claiming
        // a PDU buffer and packing data into it.
        if ( HasCommsEstablished(networkReference) )
        {
            // Call 'SendFrom()' and tell it to use the Port's claimed address as the source...
            allSentSuccessfully = SendFrom( pparameterGroup, ISO11783Protocol::AddressGlobal, networkReference, destinationAddress );
        }
        else
        {
            // No referenced port has an address so the parameter group can't be sent
            allSentSuccessfully = false;
        }

        return allSentSuccessfully;
    }

    bool NetworkService::Loopback( const BaseProtocol::IParameterGroup& parameterGroup )
    {
        if ( ( _ploopbackPort != nullptr ) &&
             LoopbackIsSupported( parameterGroup.PGN(), parameterGroup.EncodedSize() ) )
        {
            ISO11783::PDUBuffer pduBuffer;

            pduBuffer.PDUContent.Initialise( parameterGroup, ISO11783Protocol::AddressGlobal );
            pduBuffer.PDUContent.SetSourceNetwork( Network::LocalNetwork );
            pduBuffer.PDUContent.SetSourceAddress( ISO11783Protocol::Address::AddressNull );
            // Encode the Parameter Group into it's data area
            if ( pduBuffer.PDUContent.EncodeParameterGroup( parameterGroup ) )
            {
                return _ploopbackPort->Send( pduBuffer);
            }
        }
        // FAIL! Loopback NOT ALLOWED (should'a used the static assert) - OR there's no loopback port set.
        // DO NOT ASSERT! Some things (like JCUControl) count on this just doing nothing...
        return false;
    }


    /// Similar to the Send function however sends from a specific source address,
    /// regardless if it has been claimed or not.
    /// NOTE that it is illegal to send from the broadcast or 'Global' address.
    /// Calling this function with GlobalAddress as the sourceAddress will have the same
    /// effect as calling Send().
    ///
    //PENDING:(WLF:) MAKE THIS USE A REFERENCE!!!
    bool NetworkService::SendFrom( const BaseProtocol::IParameterGroup* pparameterGroup,
                                   ISO11783Protocol::Address sourceAddress,
                                   NetworkPortReference networkReference,
                                   ISO11783Protocol::Address destinationAddress )
    {
        bool allSentSuccessfully = true;

        ISO11783::PDUBuffer* ppduBuffer = nullptr;

        if ( pparameterGroup->EncodedSize() <= ISO11783::PDU::MaxConnectedModePDULength )
        {
            // This will be *either* a single frame, an NMEA2000 Fast Packet or an ISO11783 Connected Mode
            // transfer. The PDU will claim an appropriately sized data-block when Initialised
            //
            // -:NSPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
            ppduBuffer = ISO11783::PDUPool::Claim( pparameterGroup->Priority() );
        }

        if ( ppduBuffer != nullptr )
        {
            if ( InitialiseAndEncodePDU( *ppduBuffer, *pparameterGroup, destinationAddress ) )
            {
                for ( const auto& iterator : _networkPorts )
                {
                    NetworkPort& networkPort = iterator.Item();
                    if ( networkPort.NetworkReferenceMatches( networkReference ) )
                    {
                        if ( sourceAddress == ISO11783Protocol::AddressGlobal )
                        {
                            // ...send from it's claimed address (if there is one)
                            allSentSuccessfully &= networkPort.Send( *ppduBuffer );
                        }
                        else
                        {
                            // ...send from the specified sourceAddress
                            allSentSuccessfully &= networkPort.SendFrom( *ppduBuffer, sourceAddress );
                        }
                    }
                }
            }
            else
            {
                Trace::WriteLine( "%s: Unable to Encode PDU", __FUNCTION__ );
            }
            // If we claimed a PDUBuffer for sending a multi-packet frame, it is the responsibility
            // of the sender to stake a claim to the buffer and release it when they're done.
            // If we didn't claim a PDUBuffer at all and used a local one - this will have ZERO
            // effect...
            ppduBuffer->ReleaseClaim();
        }
        else
        {
            // Failed to get a PDU Buffer
            allSentSuccessfully = false;
            _pdusUnsent++;
        }

        return allSentSuccessfully;
    }


    bool NetworkService::IsCommsEstablished()
    {
        return IsAnyOtherPortsCommsEstablished(nullptr);
    }

    bool NetworkService::IsAnyOtherPortsCommsEstablished(NetworkPort* pnetworkPort)
    {
        for ( const auto& iterator : _networkPorts )
        {
            NetworkPort& networkPort = iterator.Item();
            if ( ( &networkPort != pnetworkPort ) &&
                 ( networkPort.IsCommsEstablished() ) )
            {
                return true;
            }
        }
        return false;
    }


    /// Has attribute Handler(MainTick, 50)
    ///
    void NetworkService::TickPorts()
    {
        for ( auto& iterator : _networkPorts )
        {
            iterator.Item().Tick();
        }
    }

    bool NetworkService::HandleAddressClaimedRequest( NetworkPortReference sourceNetwork,
                                                      ISO11783Protocol::Address destinationAddress,
                                                      ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // There should be one (and only one) source network
        _DEBUG_ASSERT_( HamJet::RTE::Math::CountSetBits( sourceNetwork ) == 1 );

        // Set up the Acknowledgement to be a NACK if the address claimed request fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

        for ( auto& iterator : _networkPorts )
        {
            NetworkPort& networkPort = iterator.Item();
            if ( networkPort.NetworkReferenceMatches( sourceNetwork ) )
            {
                // Don't acknowledge if it was handled...
                return ( !networkPort.HandleAddressClaimedRequest( destinationAddress ) );
            }
        }
        // No network found! Don't send anything
        _DEBUG_ASSERT_( false );
        return false;
    }


    void NetworkService::HandleAddressClaimSignal(const ISO11783::AddressClaimSTM* psignallingAddressClaimSTM,
                                                  ISO11783::AddressClaimSTM::Signal signal)
    {
        for ( auto& iterator : _networkPorts )
        {
            NetworkPort& networkPort = iterator.Item();
            if ( networkPort.IsThisPortsMachine( psignallingAddressClaimSTM ) )
            {
                if ( ( signal == ISO11783::AddressClaimSTM::Signal::GotAddress ) &&
                     ( !IsAnyOtherPortsCommsEstablished( &networkPort ) ) )
                {
                    // Only port to be established, throw event
                    CommsEstablished();
                }
                else if ( ( signal == ISO11783::AddressClaimSTM::Signal::LostAddress ) &&
                          ( !IsCommsEstablished() ) )
                {
                    // No other ports are established, throw event
                    CommsLost();
                }
                else
                {
                    // Do nothing
                }
            }
        }
    }


    NetworkPort* NetworkService::Port( NetworkPortReference reference )
    {
        // There should be one (and only one) source network given here
        _DEBUG_ASSERT_( HamJet::RTE::Math::CountSetBits( reference ) == 1 );
        for ( auto& iterator : _networkPorts )
        {
            NetworkPort& networkPort = iterator.Item();
            if ( networkPort.NetworkReferenceMatches( reference ) )
            {
                return &networkPort;
            }
        }
        return nullptr;
    }


    /// Total number of PDUBuffers that have been successfully Fetched.
    uint32_t NetworkService::PDUsFetched()
    {
        uint32_t total = 0;
        for ( auto& iterator : _networkPorts )
        {
            total += iterator.Item().PDUsFetched();
        }
        return total;
    }

    /// Total number of PDUBuffers that have been successfully Sent.
    uint32_t NetworkService::PDUsSent()
    {
        uint32_t total = 0;
        for ( auto& iterator : _networkPorts )
        {
            total += iterator.Item().PDUsSent();
        }
        return total;
    }

    /// Number of times we could not claim a PDUBuffer on Receive.
    uint16_t NetworkService::PDUsUnfetched()
    {
        uint32_t total = 0;
        for ( auto& iterator : _networkPorts )
        {
            total += iterator.Item().PDUsUnfetched();
        }
        return total;
    }

    void NetworkService::DumpCounters()
    {
        Trace::WriteLine( "Network Service" );
        Trace::WriteLine( "  PDUs Fetched   %u", PDUsFetched() );
        Trace::WriteLine( "  PDUs Sent      %u", PDUsSent() );
        Trace::WriteLine( "  PDUs Unsent    %d", PDUsUnsent() );
        Trace::WriteLine( "  PDUs Unfetched %d", PDUsUnfetched() );
        Trace::WriteLine( "" );
        for ( auto& iterator : _networkPorts )
        {
            iterator.Item().DumpCounters();
        }
    }

// private:

    /// This function looks to see if _any_ of the network ports set in the network
    /// reference can be used to send messages. The condition is met on a port if:
    ///    - There is no address claim configured, or
    ///    - Address claim is configured, and we have claimed an address
    ///
    bool NetworkService::HasCommsEstablished( NetworkPortReference networkReference )
    {
        for ( auto& iterator : _networkPorts )
        {
            NetworkPort& networkPort = iterator.Item();
            if ( networkPort.NetworkReferenceMatches( networkReference ) && networkPort.IsCommsEstablished() )
            {
                return true;
            }
        }

        return false;
    }


    /// Initialisation code to set-up the PDUBuffer for the Parameter Group being sent.
    /// Decides whether we need to use a destination specific proprietary parameter group or not.
    /// Populates the PDUBuffer accordingly and also Encodes it into it's data buffer.
    ///
    bool NetworkService::InitialiseAndEncodePDU( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer,
        const HamJet::Protocols::BaseProtocol::IParameterGroup& parameterGroup,
        HamJet::Protocols::ISO11783Protocol::Address destinationAddress )
    {
        const BaseProtocol::IParameterGroup* pchosenParameterGroup = &parameterGroup;
        // Initialise BOTH of these with empty Blobs - we will sort that out later...
        NMEA2000Protocol::DestinationAddressableSingleFrame destinationAddressableSingleFrame;
        NMEA2000Protocol::DestinationAddressableFastPacket destinationAddressableFastPacket;

        //
        // NOTE: This relies on IsFastPacket() being set correctly - it appears than not ALL NMEA2000 messages are!!!
        // However this just means that messages that aren't specifically marked as Fast-Packet will get the Connected-Mode treatment
        // instead - which is actually what we want for XCIU External Network.
        // ALSO NOTE that NMEA2000::PDUForge::ProcessFrameBuffer() relies on the DATA PAGE to determine Fast-Packet status on receive.
        // This is at odds with all transmit code...
        //
        if ( CANFrame::IsPDU2( parameterGroup.PGN() ) &&
             destinationAddress <= ISO11783Protocol::Address::AddressLast &&
             ( (parameterGroup.IsFastPacket() &&
                 (parameterGroup.EncodedSize() <= (ISO11783::PDU::MaxFastPacketPDULength - destinationAddressableFastPacket.EncodedSize()))) ||
               (!parameterGroup.IsFastPacket() &&
                 (parameterGroup.EncodedSize() <= (BaseProtocol::CANFrame::DataCapacity - destinationAddressableSingleFrame.EncodedSize()))) ) )
        // PENDING:(WLF:-XCIU-:) We may want to force Connected Mode for sending small messages that are destination-addressed on External Networks!
        {
            // Parameter group is of type PDU2 and we want it to be destination addressable, AND it can go in a Fast-Packet OR a Single-Frame
            // This means we have to set up our new parameter group which allows us to send PDU2s to a specific destination
            uint32_t dataCapacity = 0;
            // This SHOULD return the size of the non-blob part of the Parameter Group
            uint32_t destinationAddressablePrefixSize = parameterGroup.IsFastPacket() ? destinationAddressableFastPacket.EncodedSize()
                                                                                      : destinationAddressableSingleFrame.EncodedSize();
            if ( parameterGroup.IsFastPacket() )
            {
                // Sending in a Fast Packet
                destinationAddressableFastPacket.PGNLSByte = parameterGroup.PGN() & 0xFF;
                pchosenParameterGroup = &destinationAddressableFastPacket;
            }
            else
            {
                // Sending in a Single Frame
                destinationAddressableSingleFrame.PGNLSByte = parameterGroup.PGN() & 0xFF;
                pchosenParameterGroup = &destinationAddressableSingleFrame;
            }

            pduBuffer.PDUContent.Initialise( *pchosenParameterGroup, destinationAddress );
            // Get the data area of the PDUBuffer
            uint8_t* ppayload = pduBuffer.PDUContent.GetDataPointer( parameterGroup.EncodedSize() + destinationAddressablePrefixSize, dataCapacity )
                                                                    + destinationAddressablePrefixSize;
            // Pack the original Parameter Group into the data area of the NEW one, BUT offset by a prefix for the Destination-Addressable part...
            parameterGroup.PackIntoBytes( ppayload, dataCapacity );
            // Now sort out the Blob. Basically we point the Blob at the pre-packed Payload - which contains the packed data of the original message
            // that we are encapsulating into a Destination-Addressable one.
            // Yes. That's right. We are effectively pointing this Blob at itself (encoded into the PDU data).
            // It's OK. Calling EncodeParameterGroup() will now just copy the pre-packed Data onto itself. No harm no foul.
            Blob& blob = parameterGroup.IsFastPacket() ? destinationAddressableFastPacket.Data
                                                       : destinationAddressableSingleFrame.Data;
            blob.Set( ppayload, parameterGroup.EncodedSize() );
        }
        else
        {
            // Parameter group is a PDU1, or a broadcast PDU2, or will be sent using ISO11783 connected mode
            pduBuffer.PDUContent.Initialise( parameterGroup, destinationAddress );
        }
        // Encode the Parameter Group into it's data area
        return pduBuffer.PDUContent.EncodeParameterGroup( *pchosenParameterGroup );
    }

}
}
}
