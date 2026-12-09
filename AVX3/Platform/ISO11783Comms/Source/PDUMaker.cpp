///
/// This PDUMaker makes PDUs from single framebuffers.
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/PDUPool.h"
#include "ISO11783Comms/PDUMaker.h"

// Defines & Macros

using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::RTE::Diagnostics;


namespace HamJet {
namespace Comms {
namespace ISO11783
{
    // Types

    // External Functions & Data

    // Global data

    // Local data

    // Constant data

    // Local Functions

    // Class Implementation

    /// Convert a CAN framebuffer into a PDU.
    /// The PDU is claimed from the global PDUPool.
    ///
    bool PDUMaker::ProcessFrameBuffer( DataLink::CANFrameBuffer& frameBuffer )
    {
        bool frameBufferProcessed = false;

        if ( ( frameBuffer.CANContent.DLC() > 0 ) &&
             ( frameBuffer.CANContent.DLC() <= 8 ) )
        {
            // -:ISOPDUMAKERPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
            _ppduBuffer = PDUPool::Claim();
            if ( _ppduBuffer != nullptr )
            {
                bool initialised = _ppduBuffer->PDUContent.Initialise( frameBuffer.CANContent.PGN(),
                                                                       frameBuffer.CANContent.Destination(),
                                                                       frameBuffer.CANContent.Source(),
                                                                       frameBuffer.CANContent.DLC(),
                                                                       frameBuffer.CANContent.TimeStamp() );

                if ( initialised )
                {
                    for ( uint_fast8_t i = 0; i < frameBuffer.CANContent.DLC(); i++ )
                    {
                        _ppduBuffer->PDUContent.AddByte( i, frameBuffer.CANContent.Data()[i] );
                    }
                    frameBufferProcessed = true;
                }
                else
                {
                    // Give up now
                    // -:ISOPDUMAKERPDUOWNERCLAIM:- Search on this text to find all matching claims...
                    _ppduBuffer->ReleaseClaim();
                    _ppduBuffer = nullptr;
                }
            }
            else
            {
                Trace::WriteLine( "Single-Frame PDUMaker PDU starved!" );
                _pdusUnfetched++;
            }
        }
        return frameBufferProcessed;
    }

    /// Get the PDU that has been built from the CAN frame.
    ///
    PDUBuffer* PDUMaker::GetPDU()
    {
        return _ppduBuffer;
    }

}
}
}
