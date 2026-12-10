/// Extension of a BusPort which adds rate limiting to the Fetch
///
/// @file   GuardedBusPort.cpp
/// @date   05/04/2016
///

// Includes
#include "HJDataLinkComms/GuardedBusPort.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Timing/SystemTick.h"

using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;
using namespace HamJet::Comms::DataLink;
using namespace HamJet::Protocols;


// Defines
// We need to pass all BootMessage through as they are used to program other nodes and while
// the message PGN is the same the content is not, therefore limiting to the _AllowedDuplicates
// would reduce the speed of reprogramming nodes.

static constexpr uint32_t _busWhiteList[] = { (uint32_t)HJProtocol::PGNumber::PGNBootMessage };

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

// Class Implementation

/// GuardedBusPort Constructor
///
GuardedBusPort::GuardedBusPort(HamJet::Drivers::CANDriver& canDriver, uint32_t rate)
    : BusPort(canDriver),
    _rate(rate)
{
} // GuardedBusPort

/// Similar to BusPort::Fetch with the added functionality of rate limiting
///
CANFrameBuffer* GuardedBusPort::Fetch()
{
    CANFrameBuffer* pframeBuffer = nullptr;

    if (_canDriver.HasFramesToFetch())
    {
        // The CANDriver has CAN frames to fetch so claim a CANFrameBuffer
        // to store the CAN frame and pass the frame to the driver to
        // be populated with the received CAN data.
        //
        // -:GBPRXCFBOWNERCLAIM:- Search on this text to find all matching un-claims...
        pframeBuffer = RXCANFramePool::Claim();

        if (pframeBuffer != nullptr)
        {
            if (_canDriver.Fetch(pframeBuffer->CANContent))
            {
                // Remove any frames older than the specified time period.
                uint32_t currentTime = HamJet::RTE::Timing::SystemTick::GetTickCount();
                pframeBuffer->CANContent.SetTimeStamp(currentTime);

                for (int i = _frames.Count() - 1; i >= 0; i--)
                {
                    if (currentTime - (*_frames.Item(i)).TimeStamp() >= _rate)
                    {
                        _frames.RemoveAt(i);
                    }
                }

                // Identify whether current frame has the same source address and PGN as any in the stored list.
                // Drop the frame if so.
                ISO11783Protocol::CANFrame frame;
                uint32_t duplicates = 0;

                for ( uint32_t i = 0; i < _frames.Count() && pframeBuffer != nullptr; i++ )
                {
                    frame = *_frames.Item(i);
                    if ( ( pframeBuffer->CANContent.Source() == frame.Source() ) &&
                         ( pframeBuffer->CANContent.PGN() == frame.PGN() ) &&
                         ( !MessageIsWhiteListed( frame.PGN() ) ) )
                    {
                        duplicates++;
                        if (duplicates > _AllowedDuplicates)
                        {
                            // Frame is in list of frames. Drop the frame and flag error
                            // PENDING: How to flag error?
                            // -:GBPRXCFBOWNERCLAIM:- Dropping the duplicate Frame! Release the claim made above...
                            pframeBuffer->ReleaseClaim();
                            pframeBuffer = nullptr;
                        }
                    }
                }
                if (pframeBuffer != nullptr)
                {
                    _fetched++;
                    _frames.Add(pframeBuffer->CANContent);
                }
            }
            else
            {
                // CANDriver Fetch() failed
                // -:GBPRXCFBOWNERCLAIM:- Nothing in the CAN! Release the claim made above...
                pframeBuffer->ReleaseClaim();
                pframeBuffer = nullptr;
            }
        }
        else
        {
            // CANFramePool Claim() failed
            //PENDING:(WLF:-CSR-:) Decide what to do about this... Delete or re-instate...
            // This was causing a problem in HWVCmdTunneler, but that has been fixed by
            // switching to instant Buffer release (instead of garbage-collected)...
            // ALSO exists in BusPort::Fetch()
            //// Unable to claim a CANFrameBuffer but we want to consume the
            //// CAN frame data in the driver anyway (and count it as dropped)
            //// so that when we do claim a CANFrameBuffer we are getting the
            //// newest CAN frame data to put into it.
            ////
            //HamJet::Protocols::BaseProtocol::CANFrame frame;

            //if (_canDriver.Fetch(frame))
            //{
            //    Dropped++;
            //}
        }
    }
    return pframeBuffer;
} // Fetch

bool GuardedBusPort::MessageIsWhiteListed( uint32_t messagePGN )
{
    for (auto& pgn : _busWhiteList)
    {
        if (messagePGN == pgn)
        {
            return true;
        }
    }
    return false;
}
