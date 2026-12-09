/// Manages the job of ensuring the Vessel GUID is correct according to our Vessel Key, and synchronising to our Peer if necessary.
///

// Includes
#include "VesselIdentityValidator.h"

#include "MembershipManager.h"
#include "Measurements.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{

// Class Implementation

bool VesselIdentityValidator::VesselKeyMatchesGUID( Key32 vesselKey )
{
    // Automatically fail on bung Keys - NOTE that Field Support GUARANTEES a non-"None" value for the Vessel Key...
    if ( !IsInRange( vesselKey ) )
    {
        return false;
    }

    // We MUST have a non-"None" Vessel Key at this point...
    bool result = ( VesselIdentityManager::ComputeVesselKeyFromVesselIdentifier() == vesselKey );
    Trace::WriteLineIf( _Trace, "%s: GUID and Key (0x%08X) %s", __FUNCTION__, vesselKey, result ? "MATCH!!!" : "Do NOT Match! :(" );
    return result;
}

bool VesselIdentityValidator::HandleVesselIdentityRequest( NetworkPortReference sourceNetwork,
                                                          ISO11783Protocol::AcknowledgementMessage& ack )
{
    // Set up the acknowledgement to be a NACK if the request fails:
    ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;
    bool sendNack = false;

    Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );

    VesselIdentityManager::VesselGUID guid;

    if ( !VesselIdentityManager::VesselIdentifier( guid ) )
    {
        // Default the data
        for ( char& dataByte : guid )
        {
            dataByte = 0x00;
        }
    }
    AVX3Protocol::VesselIdentity vesselIdentityMsg( (const uint8_t*)guid, sizeof( VesselIdentityManager::VesselGUID ) );

    if ( !NetworkService::Send( &vesselIdentityMsg, sourceNetwork ) )
    {
        // Failed to send - send NACK instead
        sendNack = true;
    }
    return sendNack;

}

bool VesselIdentityValidator::HandleVesselIdentityCommand( const AVX3Protocol::VesselIdentityParameterPairs& fields,
                                                           NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        // Can only Command this when STOPPED!
        if ( !MembershipManager::IsStopped() )
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
        }
        else
        {
            // Try and store the Vessel Identifier
            VesselIdentityManager::VesselGUID guid;
            fields.VesselGUID.CopyTo( reinterpret_cast<VesselIdentityManager::VesselGUIDAsBytes&>( guid ) );

            // Setting Vessel Identifier will ERASE the ENTIRE 'PersistentVariables' Directory - Nothing should survive changing this...
            // So we also need to make sure the Measurements (that we're also wiping) know that they need to be Restored from Backup if possible...
            Measurements::ClearGeneration();
            if ( VesselIdentityManager::SetVesselIdentifier( guid ) )
            {
                // Success!
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
            }
            else
            {
                // Failure :(
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
            }
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}

}
// namespace AVX3
