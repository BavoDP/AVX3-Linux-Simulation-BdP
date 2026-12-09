/// Functions used for filtering bus bridge frames on the NTU Monitor
///

#include "NTUMonitorFrameFilters.h"

#include "Generated/HWMap.h"
#include "HJProtocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

bool NTUMonitorFrameFilters::System0BusFrameIsReceived( const ISO11783Protocol::CANFrame& frame,
                                                        HWMap::CANPort sourcePortID )

{
    bool receive = true;

    if ( sourcePortID == HWMap::CANPort::Extension )
    {
        //  CAN Termination messages should NOT be received on the extension bus port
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
        receive = (pgn != HJProtocol::PGNumberInvalid) &&
                  (pgn != HJProtocol::PGNCANTermination);
    }

    return receive;
}
