/// Implementation of a NetworkPort that allows the sending and fetching of PDUs (Protocol Data Units)
///

// Includes
#include "HJNetworkComms/NetworkPort.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Binary.h"

#include "ISO11783Comms/PDUPool.h"
#include "NMEA2000Comms/GroupFunctionManager.h"
#include "NMEA2000Protocol/Protocol.h"

#include "HJNetworkComms/NetworkService.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Math;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;


namespace HamJet::Comms::Network
{
    static_assert( sizeof( ISO11783::NetworkReference ) >= sizeof( NetworkPortReference ),
                   "ISO11783 NetworkReference is too small for NetworkPortReference" );

    /// Create a new NetworkPort
    ///
    NetworkPort::NetworkPort( ISO11783::AddressClaimSTM* paddressClaim ) :
        _paddressClaim( paddressClaim ),
        _pextraAddressClaims( nullptr ),
        _networkReference( NoNetwork ),
        _pgSendFunctor( this, &NetworkPort::SendPG ),
        _pgBroadcastFunctor( this, &NetworkPort::BroadcastPG ),
        _connectedModeReceiverActivityFunctor( this, &NetworkPort::HandleConnectedModeReceiverCTSActivity )
    { }


    void NetworkPort::SetNetworkReference( NetworkPortReference reference )
    {
        _DEBUG_ASSERT_INFO_( CountSetBits( reference ) == 1,
                             "A Network Port should have a single populated Reference" );
        _networkReference = reference;
        if (_paddressClaim != nullptr)
        {
            _paddressClaim->Configure( _networkReference, _pgBroadcastFunctor );
            if ( _pextraAddressClaims != nullptr )
            {
                for ( auto& iterator : *_pextraAddressClaims )
                {
                    iterator.Item().Configure( _networkReference, _pgBroadcastFunctor );
                }
            }
        }
    }

    bool NetworkPort::NetworkReferenceMatches( NetworkPortReference other )
    {
        return ( ( other & _networkReference ) != 0 );
    }

    void NetworkPort::Tick()
    {
        CheckAddressClaimExpiry();
    }


    void NetworkPort::AttachAddressClaims( AddressClaimVector& addressClaims )
    {
        _pextraAddressClaims = &addressClaims;
        for ( auto& iterator : *_pextraAddressClaims )
        {
            iterator.Item().Configure( _networkReference, _pgBroadcastFunctor );
        }
    }

    ISO11783Protocol::Address NetworkPort::LocalAddress()
    {
        if ( _paddressClaim != nullptr )
        {
            return _paddressClaim->ClaimedAddress();
        }
        return ISO11783Protocol::Address::AddressNull;
    }

    bool NetworkPort::SetLocalAddress( ISO11783Protocol::Address address )
    {
        if ( _paddressClaim != nullptr )
        {
            return _paddressClaim->SetAddressToClaim( address );
        }
        return false;
    }

    bool NetworkPort::SetLocalAddressRange( ISO11783Protocol::Address first, ISO11783Protocol::Address last )
    {
        if ( _paddressClaim != nullptr )
        {
            bool success = _paddressClaim->SetAddressRange( first, last );
            if ( _pextraAddressClaims != nullptr )
            {
                for ( auto& iterator : *_pextraAddressClaims )
                {
                    success = ( iterator.Item().SetAddressRange( first, last ) ) && success;
                }
            }
            return success;
        }
        return false;
    }

    bool NetworkPort::AddressMatches( ISO11783Protocol::Address target )
    {
        if ( ISO11783Protocol::Address::AddressGlobal == target )
        {
            // Global Broadcast Address => ALWAYS matched
            return true;
        }
        else if ( ISO11783Protocol::Address::AddressNull == target )
        {
            // we never want to send from Null address
            return false;
        }
        else if ( _paddressClaim == nullptr )
        {
            // Not doing Address Claim => ALL Addresses match
            return true;
        }
        // In the previous implementation, we didn't check for NO Address Claim, and LocalAddress() returns 'AddressNull' if there
        // is no Address Claim on the Port.
        // This meant that a target of 'AddressNull' would match to any Port that didn't do Address Claim!!! But nothing else would!!!
        // Now we allow ANY address to match if there is no Address Claim at all (above) - See #7843...
        else if ( LocalAddress() == target )
        {
            // Target matches Local Claimed Address
            return true;
        }
        else if ( _pextraAddressClaims != nullptr )
        {
            for ( auto& iterator : *_pextraAddressClaims )
            {
                if ( iterator.Item().ClaimedAddress() == target )
                {
                    // Target matches Extra Claimed Address
                    return true;
                }
            }
        }
        else
        {
            // No match - will return false
        }
        return false;
    }


    bool NetworkPort::IsCommsEstablished()
    {
        // If this port skipped address claim, Comms is ALWAYS established.
        // Otherwise we have to have claimed a non-null address.
        return ( (_paddressClaim == nullptr) ||
                 (_paddressClaim->ClaimedAddress() != ISO11783Protocol::Address::AddressNull) );
    }

    void NetworkPort::StartAddressClaim()
    {
        if ( _paddressClaim != nullptr )
        {
            _paddressClaim->Start();
        }
    }

    void NetworkPort::StopAddressClaim()
    {
        if ( _paddressClaim != nullptr )
        {
            _paddressClaim->Stop();
            _paddressClaim->ReleaseClaimedAddress();
            if ( _pextraAddressClaims != nullptr )
            {
                for ( auto& iterator : *_pextraAddressClaims )
                {
                    iterator.Item().Stop();
                    iterator.Item().ReleaseClaimedAddress();
                }
            }
        }
    }

    /// Check the address claim expiry timer for this network port to see if it has timed out.
    /// If it has it fires a TimerExpired event in the Address Claim state-machine.
    /// Expiry time = 250 ms.
    ///
    void NetworkPort::CheckAddressClaimExpiry()
    {
        if ( _paddressClaim != nullptr )
        {
            _paddressClaim->CheckExpiry();
            if ( _pextraAddressClaims != nullptr )
            {
                for ( auto& iterator : *_pextraAddressClaims )
                {
                    iterator.Item().CheckExpiry();
                }
            }

        }
    }

    bool NetworkPort::HandleAddressClaimedRequest( ISO11783Protocol::Address target )
    {
        if ( _paddressClaim != nullptr )
        {
            bool handled = _paddressClaim->HandleAddressClaimedRequest( target );
            if ( _pextraAddressClaims != nullptr )
            {
                for ( auto& iterator : *_pextraAddressClaims )
                {
                    handled = iterator.Item().HandleAddressClaimedRequest( target ) || handled;
                }
            }
            return handled;
        }
        else
        {
            // Returning true means we have handled the request and we don't send a NACK - we aren't doing Address Claim in this case anyway so
            // this is what we want.
            return true;
        }
    }


    void NetworkPort::DumpCounters() const
    {
        Trace::WriteLine( "Network Port" );
        Trace::WriteLine( "  PDUs Fetched       %u", PDUsFetched() );
        Trace::WriteLine( "  PDUs Sent          %u", PDUsSent() );
        Trace::WriteLine( "  PDUs Unsent        %d", PDUsUnsent() );
        Trace::WriteLine( "  PDUs Unfetched     %d", PDUsUnfetched() );
        Trace::WriteLine( "  Address Clashes    %d", _addressClashes );
    }

    ISO11783::PDUBuffer* NetworkPort::HandleFetchedPDU( ISO11783::PDUBuffer* ppduBuffer )
    {
        if ( ppduBuffer != nullptr )
        {
            _pdusFetched++;

            if ( ppduBuffer->PDUContent.PGN() == NMEA2000Protocol::PGNDestinationAddressableSingleFrame ||
                 ppduBuffer->PDUContent.PGN() == NMEA2000Protocol::PGNDestinationAddressableFastPacket )
            {
                ppduBuffer = ExtractProprietaryPDU( *ppduBuffer );
            }

            // Check for nullptr again as call to ExtractProprietryPDU could have returned nullptr
            if ( ppduBuffer != nullptr )
            {
                // Pass PDU to AddressClaim to be handled and then return the PDU to the
                // application for distribution to application-specific handlers.

                if ( _paddressClaim != nullptr && ppduBuffer->PDUContent.PGN() == ISO11783Protocol::PGNAddressClaimed )
                {
                    ISO11783Protocol::AddressClaimed addressClaimedPG;
                    if ( addressClaimedPG.UnpackFromBytes( ppduBuffer->PDUContent.EncodedParameterGroup(),
                                                           ppduBuffer->PDUContent.EncodedParameterGroupLength() ) )
                    {
                        // Handle AddressClaimed PG
                        ISO11783Protocol::Address source = ppduBuffer->PDUContent.SourceAddress();
                        _paddressClaim->Handle( addressClaimedPG, source );
                        if ( _pextraAddressClaims != nullptr )
                        {
                            for ( auto& iterator : *_pextraAddressClaims )
                            {
                                iterator.Item().Handle( addressClaimedPG, source );
                            }
                        }
                    }
                }
                // Set the source network for the PDU so that the application can know where it came from.
                ppduBuffer->PDUContent.SetSourceNetwork( _networkReference );
            }
        }
        else
        {
            // PENDING - Add a counter for the number of times we failed to fetch due
            // to not being able to get a PDU here
        }

        return ppduBuffer;
    }

    void NetworkPort::HandleConnectedModeReceiverCTSActivity( uint32_t pgn,
                                                              ISO11783Protocol::Address peerAddress )
    {
        NMEA2000::GroupFunctionManager::HandleConnectedModeActivity( pgn, peerAddress, _networkReference );
    }

    /// Takes an existing PDU Buffer containing a Destination Addressable Proprietary Parameter Group
    /// and returns a new PDU Buffer containing the corresponding Broadcast Proprietary Parameter Group
    /// (0xFF00-0xFFFF and 0x1FF00-0x1FFFF) with the destination address stored in the PDU.
    ///
    ISO11783::PDUBuffer* NetworkPort::ExtractProprietaryPDU( ISO11783::PDUBuffer& pduBuffer )
    {
        // Arguments should be checked before passing to this function
        _TRACE_ASSERT_( pduBuffer.PDUContent.PGN() == NMEA2000Protocol::PGNDestinationAddressableSingleFrame ||
                        pduBuffer.PDUContent.PGN() == NMEA2000Protocol::PGNDestinationAddressableFastPacket );

        // Create new PDU buffer as we need to change a bunch of stuff from the original
        // and it's easier to just create a new one.
        // -:NPPROPPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
        ISO11783::PDUBuffer* pnewPDUBuffer = ISO11783::PDUPool::Claim();

        if ( pnewPDUBuffer == nullptr )
        {
            _DEBUG_ASSERT_( false );
            Trace::WriteLine( "%s: PDU starved!", __FUNCTION__ );
            // Couldn't claim a new buffer. No choice but to return nullptr -
            // the caller will have to check for nullptr before using the returned buffer.
        }
        else
        {
            // Construct the Destination Global PGN
            uint32_t pgn = 0;
            uint8_t pgnLSByte = pduBuffer.PDUContent.EncodedParameterGroup()[0];
            if ( pduBuffer.PDUContent.PGN() == NMEA2000Protocol::PGNDestinationAddressableSingleFrame )
            {
                // Convert to Single Frame Proprietary Destination Global PGN (0xFF00 - 0xFFFF)
                pgn = 0xFF00 | pgnLSByte;
            }
            else
            {
                // Convert to Fast-Packet Proprietary Destination Global PGN (0x1FF00 - 0x1FFFF)
                pgn = 0x1FF00 | pgnLSByte;
            }

            // Create a pointer to the original PDU data offset by 1 as the first byte is the PGN LSByte
            const uint8_t* pnewData = &( pduBuffer.PDUContent.EncodedParameterGroup()[1] );
            uint32_t newDataLength = pduBuffer.PDUContent.EncodedParameterGroupLength() - 1;

            // Initialise the new PDU with the already encoded data from the original PDU.
            // This copies the data from the original PDU to the new PDU
            bool initialised = pnewPDUBuffer->PDUContent.Initialise( pgn, pduBuffer.PDUContent.Priority(), pnewData, newDataLength,
                                                                     pduBuffer.PDUContent.IsFastPacket(), pduBuffer.PDUContent.DestinationAddress() );
            if ( initialised )
            {
                // Set the same source address
                pnewPDUBuffer->PDUContent.SetSourceAddress( pduBuffer.PDUContent.SourceAddress() );
            }
            else
            {
                // We claimed a PDU (above) but were unable to claim the memory required to make our copy
                // -:NPPROPPDUOWNERCLAIM:- Search on this text to find all matching claims...
                pnewPDUBuffer->ReleaseClaim();

                pnewPDUBuffer = nullptr;
            }
        }

        // -:ISOPDUMAKERPDUOWNERCLAIM:-
        // -:NMEAPDUMAKERPDUOWNERCLAIM:-
        // -:NETOVERUDPPORTPDUOWNERCLAIM:-
        // Release this PDU buffer as we have all the information in our new buffer...
        pduBuffer.ReleaseClaim();

        return pnewPDUBuffer;
    }

    bool NetworkPort::SendPG( BaseProtocol::IParameterGroup& toSend, ISO11783Protocol::Address destination, ISO11783Protocol::Address source )
    {
        if ( _networkReference == 0 )
        {
            return false;
        }

        return NetworkService::SendFrom( &toSend, source, _networkReference, destination );
    }

    bool NetworkPort::BroadcastPG( BaseProtocol::IParameterGroup& toBroadcast, ISO11783Protocol::Address source )
    {
        if ( _networkReference == 0 )
        {
            return false;
        }
        return NetworkService::SendFrom( &toBroadcast, source, _networkReference, ISO11783Protocol::Address::AddressGlobal );
    }

}
