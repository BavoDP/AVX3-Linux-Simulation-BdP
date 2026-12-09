/// During Commissioning, while Overridden, this class provides a facility to selectively mask
/// Electrical System Errors, by their Electrical System Error ID.
/// This is necessary because the number of Errors and Notifications that can be raised
/// simultaneously is limited to values that are suitable for normal operation, but are insufficient
/// during the initial stages of Electrical System Commissioning where components or entire systems are not yet operational.
///

#include "ElectricalSystemErrorOverrides.h"
#include "MembershipManager.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;

bool ElectricalSystemErrorOverrides::HandleCommand( const AVX3Protocol::ElectricalSystemErrorOverridesParameterPairs& fields,
                                                    NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    if ( !MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    if ( !fields.Mask.IsRelevant() )
    {
        // Incomplete command - what do you want us to do?
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        // Everything is awesome.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        const bool mask = fields.Mask.GetValue();

        const auto errorID = fields.ErrorID.IsRelevant() ? fields.ErrorID.GetValue() :
                                                           AVX3Types::ElectricalSystemErrorID::None;
        // Trigger the "Apply to all" behaviour if not relevant, or explicitly set to None
        if ( errorID == AVX3Types::ElectricalSystemErrorID::None )
        {
            _isMasked.Fill( mask );
        }
        else
        {
            if ( bool* const pentry = _isMasked.At( errorID );
                 pentry != nullptr )
            {
                *pentry = mask;
            }
            else
            {
                // Unrecognised Error ID
                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
            }
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}
