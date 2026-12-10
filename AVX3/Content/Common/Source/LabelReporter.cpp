/// Sends out unit/sub-assembly labels when requested
///

// Includes
#include <stdint.h>

#include "LabelReporter.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJNetworkComms/NetworkService.h"

using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Characteristics;


// Class Implementation
namespace AVX3
{
    bool LabelReporter::HandleLabelRequest( const HJProtocol::LabelParameterPairs& fields,
                                            NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                            NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        bool sendAck = true;

        if (fields.LabelType.IsRelevant())
        {
            const uint8_t* plabel = nullptr;

            switch (fields.LabelType.GetValue())
            {
            case HJTypes::LabelType::IdentityUnitPartNumber:
                plabel = Identity::NodeIdentity::UnitPartNumber();
                break;
            case HJTypes::LabelType::IdentityUnitSerialNumber:
                plabel = Identity::NodeIdentity::UnitSerialNumber();
                break;
            case HJTypes::LabelType::IdentityUnitRevision:
                plabel = Identity::NodeIdentity::UnitRevision();
                break;
            case HJTypes::LabelType::IdentitySubAssemblyPartNumber:
                plabel = Identity::NodeIdentity::SubAssemblyPartNumber();
                break;
            case HJTypes::LabelType::IdentitySubAssemblySerialNumber:
                plabel = Identity::NodeIdentity::SubAssemblySerialNumber();
                break;
            case HJTypes::LabelType::IdentitySubAssemblyRevision:
                plabel = Identity::NodeIdentity::SubAssemblyRevision();
                break;
            default:
                // Unknown label type
                break;
            }

            if (plabel != nullptr)
            {
                // We're sending the Response - DON'T send the Ack
                sendAck = false;

                // Store label in array
                uint_fast8_t index = 0;
                uint8_t label[Identity::LabelLength] = { '\0' };
                uint8_t byte = *plabel;
                for (index = 0; index < Identity::LabelLength && byte != '\0'; index++)
                {
                    label[index] = byte;
                    byte = *++plabel;
                }

                HamJet::RTE::Collections::Blob blob;
                blob.Set( label, index );

                HJProtocol::Label response( fields.LabelType.GetValue(), &blob );
                // Send response direct to the Requestor
                NetworkService::Send( &response, sourceNetwork, sourceAddress );
            }

        }
        return sendAck;
    }

}
// namespace AVX3
