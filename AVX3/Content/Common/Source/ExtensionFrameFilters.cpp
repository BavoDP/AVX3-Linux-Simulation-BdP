/// Functions used for filtering frames on bus bridges
/// between the Extension Bus and the Cross bus / Ring bus
///

#include "ExtensionFrameFilters.h"
#include "HJProtocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

bool ExtensionFrameFilters::System0BusBridgeFrameIsBridged( const ISO11783Protocol::CANFrame& frame,
                                                                 HWMap::CANPort sourcePortID,
                                                                 HWMap::CANPort targetPortID )
{
    (void)sourcePortID;
    (void)targetPortID;

    // All messages APART from CAN Termination messages should be forwarded to/from the Extension bus.
    uint32_t pgn = HJProtocol::PGNumberInvalid;
    if ( frame.PGN() == (uint32_t)NMEA2000Protocol::PGNDestinationAddressableSingleFrame )
    {
        NMEA2000Protocol::DestinationAddressableSingleFrame destinationAddressableFrame;
        if ( destinationAddressableFrame.UnpackFromBytes( frame.PeekData(), frame.DLC() ) )
        {
            pgn = 0xFF00 | destinationAddressableFrame.PGNLSByte;
        }
    }
    else
    {
        pgn = frame.PGN();
    }
    return (pgn != HJProtocol::PGNumberInvalid) &&
           (pgn != HJProtocol::PGNCANTermination);
}
