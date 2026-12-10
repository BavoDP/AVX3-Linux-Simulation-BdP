/// Functions used for filtering frames on the SDUConsole Bus Bridge
///

#include "SDUConsoleFrameFilters.h"
#include "Generated/HWMap.h"
#include "SDUConsole.h"
#include "SDUConsoleParameters.h"

#include "HJIdentity/NodeIdentity.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Identity;

using HamJet::Protocols::AVX3Protocol::PGNumber;


// Local Constants
namespace
{
    static constexpr uint32_t VesselPositionMessages[] =
    {
        (uint32_t)AVX3Protocol::PGNumber::PGNGeographicCoordinates,
        (uint32_t)AVX3Protocol::PGNumber::PGNNorthEastVelocity,
        // This one contains 'Heading' information...
        (uint32_t)AVX3Protocol::PGNumber::PGNRollPitchYawAngles,
        // These are other candidates for blocking as they *could* be used to determine the location of the vessel,
        // *BUT* we need them for use with the GUI in the SDUDisplay... So we can't block them without causing 'Source Functionality' Faults...
        //(uint32_t)AVX3Protocol::PGNumber::PGNVesselVelocityFeedback,
    };
}


// Local Functions

bool SDUConsoleFrameFilters::SystemBusBridgeFrameIsBridged( const ISO11783Protocol::CANFrame& frame,
                                                            HWMap::CANPort sourcePortID,
                                                            HWMap::CANPort targetPortID )
{
    if ( HWMap::CANPort::Cross == sourcePortID )
    {
        // We may block some Vessel Position-related messages from being passed on to prevent them from being logged (to prevent
        // the logs being used to determine the location of the vessel)
        // See HLDM:713
        if ( SDUConsoleParameters::DisableVesselPositionDataLogging() )
        {
            const uint32_t RxPGN = frame.PGN();
            for ( const auto BlockedPGN : VesselPositionMessages )
            {
                if ( RxPGN == BlockedPGN )
                {
                    // Disable Logging of the message by NOT passing it on to the SDUDisplay
                    return false;
                }
            }
        }
        // Pass on ALL other messages
        return true;
    }

    // Pass on ALL messages from ALL other Ports.
    return true;
}
