/// A CAN over NIL Driver which sends and receives CAN frames using the
/// NIL protocol.
///
/// @file   CANOverNILDriver.cpp
/// @date   21/01/2016
///

// Includes
#include <stdint.h>
#include <cstring>

#include "HJHAL/CANOverNILDriver.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Monitor/ConcurrentTrap.h"


using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Monitor;

using HamJet::Protocols::BaseProtocol::CANFrame;
using HamJet::Protocols::BaseProtocol::NILFrame;


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace Drivers
{

    /// Create a new CANOverUARTDriver
    ///
    CANOverNILDriver::CANOverNILDriver(NILDriver* pnil, NIL::TunnelType tunnel /*=NIL::TunnelAll*/)
        : CANDriver(nullptr, nullptr), _pnil(pnil), _tunnel(tunnel), _flag(0), _sequenceNumber(0),
        _transmitErrorBucket(_LeakyBucketIncrement, _LeakyBucketDecrement),
        _receiveErrorBucket(_LeakyBucketIncrement, _LeakyBucketDecrement)
    {
        // Un-supported Error Counts
        // RxOverruns
        // ModeChanges
        // BusOffs
        // MissingAcks
        // DeviceReceiveErrors
        // DeviceTransmitErrors

        // Supported Error Counts
        ReceiveErrors = 0;
        TransmitErrors = 0;
    }


    /// @see CANDriver::Fetch
    ///
    bool CANOverNILDriver::Fetch( CANFrame &frame )
    {
        ConcurrentTrap trap(_flag);
        NILFrame nilFrame;

        if (_pnil->Read(nilFrame, _tunnel))
        {
            if (!ConvertNILFrameToCANFrame(nilFrame, frame))
            {
                ReceiveErrors++;
                _receiveErrorBucket.Increment();
                return false;
            }
            else
            {
                _receiveErrorBucket.Decrement();
                if (!FilterIdentifier(frame.Identifier()))
                {
                    // Throw away the frame as it doesn't match any identifier filters
                    return false;
                }
                // Incrementing 'Received' here matches the behaviour of the hardware CANs
                // where filtering is applied BEFORE the receive interrupt
                ReceivedAndQueued++;
                return true;
            }
        }
        else
        {
            // Don't flag this as a ReceiveError.
            // HasFramesToFetch will return true if there is a frame for *either* tunnel A or tunnel B
            // but Read will return false if the waiting frame isn't for our tunnel.
            // The NIL driver will flag errors if there are errors decoding a frame
            return false;
        }

    }

    /// @see CANDriverDiagnostics::HasFault
    bool CANOverNILDriver::HasFault() const
    {
        // PENDING - the Overrun / Error counters never decrement, so these faults
        // can never heal
        return ( (_pnil == nullptr) ||  _pnil->HasFault() ||
                 _transmitErrorBucket.IsFaulty() || _receiveErrorBucket.IsFaulty() );
    }


    /// @see CANDriver::Send
    ///
    bool CANOverNILDriver::Send(const CANFrame &frame)
    {
        // Prepare NIL Frame
        NILFrame nilFrame;

        ConvertCANFrameToNILFrame( frame, nilFrame, _sequenceNumber++, _tunnel );

        if (_pnil->Write(nilFrame))
        {
            Transmitted++;
            _transmitErrorBucket.Decrement();
            return true;
        }
        else
        {
            TransmitErrors++;
            _transmitErrorBucket.Increment();
            return false;
        }

    }


    /// @see CANDriver::HasFramesToFetch
    ///
    bool CANOverNILDriver::HasFramesToFetch()
    {
        _DEBUG_ASSERT_(_pnil != nullptr);
        if (_pnil == nullptr)
        {
            return false;
        }
        else
        {
            return _pnil->HasFramesToRead();
        }

    }


    void CANOverNILDriver::DumpCounters()
    {
        Trace::WriteLine("CAN over NIL:");
        Trace::WriteLine( "  Received & Queued %u", ReceivedAndQueued );
        Trace::WriteLine( "  ReceiveErrors     %d", ReceiveErrors );
        Trace::WriteLine( "  Transmitted       %u", Transmitted );
        Trace::WriteLine( "  TransmitErrors    %d", TransmitErrors );
        Trace::WriteLine( "" );

    }


    /// @see CANDriver::ApplyFilter
    ///
    void CANOverNILDriver::ApplyFilter( CANFrameFilter filter )
    {
        // NOTE: Function is not thread-safe, however doesn't need to be for its current use.
        _filters.Add(filter);
    }


    /// Filter implementation that determines whether the identifier matches
    /// the filter or not.
    ///
    /// @param  identifier  CAN frame identifier
    ///
    /// @return Returns true if the identifier matches a filter, false otherwise.
    ///
    bool CANOverNILDriver::FilterIdentifier(uint32_t identifier)
    {
        uint32_t filterCount = _filters.Count();

        for (uint32_t i = 0; i < filterCount; i++)
        {
            if ((identifier & _filters.Item(i)->Mask) == _filters.Item(i)->Identifier)
            {
                return true;
            }
        }
        if (filterCount == 0)
        {
            return true;
        }
        return false;
    }

}
}

