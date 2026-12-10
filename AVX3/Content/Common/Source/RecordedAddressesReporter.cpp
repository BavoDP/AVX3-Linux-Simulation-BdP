/// Handler for requests for node addresses recorded by NodeMonitor
///

// Includes
#include <stdint.h>

#include "RecordedAddressesReporter.h"

#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJDataLinkComms/NodeMonitor.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Comms::DataLink;
using namespace HamJet::Drivers;
using namespace HamJet::Types::NMEA2000Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Collections;


namespace AVX3
{
    uint8_t RecordedAddressesReporter::_canPortCount = 0;
    RecordedAddressesReporter::GetRecordedAddressesFunction* RecordedAddressesReporter::_pgetRecordedAddresses = nullptr;

    void RecordedAddressesReporter::Init( uint8_t canPortCount, GetRecordedAddressesFunction* pgetRecordedAddresses /*=nullptr*/ )
    {
        _canPortCount = canPortCount;
        _pgetRecordedAddresses = pgetRecordedAddresses;
    }

    /// Handle a request for the recorded addresses
    ///
    bool RecordedAddressesReporter::HandleRecordedAddressesRequest( const AVX3Protocol::RecordedAddressesParameterPairs& fields,
                                                                    NetworkPortReference sourceNetwork,
                                                                    NMEA2000Protocol::AcknowledgeGroupFunction& ack)
    {
        bool canReply = false;

        if (!fields.PortNumber.IsRelevant())
        {
            ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else if (fields.PortNumber.GetValue() >= _canPortCount )
        {
            ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        else
        {
            uint8_t portNumber = fields.PortNumber.GetValue();
            HWMap::CANPort port = static_cast<HWMap::CANPort>( portNumber );
            uint8_t portIndex = 0;
            AddressArray addresses;
            uint8_t recordedAddressCount = 0;

            if ( fields.PortIndex.IsRelevant() )
            {
                portIndex = fields.PortIndex.GetValue();
            }

            if ( _pgetRecordedAddresses != nullptr )
            {
                canReply = ( *_pgetRecordedAddresses )( port, portIndex, sourceNetwork, addresses, recordedAddressCount );
            }
            else if ( NodeMonitor::RecorderIsAvailableForPort( port ) )
            {
                recordedAddressCount = NodeMonitor::GetActiveAddresses( addresses, SystemConstraints::MaximumNodeAddressesPerBus, port, portIndex );

                canReply = true;
            }
            else
            {
                // Not configured for this port, neither by special handling nor the default NodeMonitor.
            }

            if ( !canReply )
            {
                // Not set up to handle the request
                ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorUnknown;
            }
            else
            {
                if ( recordedAddressCount > SystemConstraints::MaximumNodeAddressesPerBus )
                {
                    // PENDING - Should we report in the message if there are more recorded?
                    recordedAddressCount = SystemConstraints::MaximumNodeAddressesPerBus;
                }

                HamJet::RTE::Collections::Blob blob;
                static_assert( sizeof( ISO11783Protocol::Address ) == sizeof( uint8_t ),
                               "Cannot treat Addresses as bytes." );
                blob.Set( reinterpret_cast<uint8_t*>(addresses), recordedAddressCount );

                AVX3Protocol::RecordedAddresses msg( portNumber, portIndex, &blob );
                NetworkService::Send( &msg, sourceNetwork );
            }
        }

        // Send the ack if we couldn't reply
        bool sendAck = !canReply;
        return sendAck;
    }
}
