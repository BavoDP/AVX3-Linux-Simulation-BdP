/// Implementation of a CAN Over Socket Driver.
///

// Includes


#include <string.h>
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJHAL/CANBridgedRingOverSocketDriver.h"


using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Drivers::HWMap;
using namespace HamJet::Protocols::BaseProtocol;

InputPin HamJet::Drivers::CANBridgedRingOverSocketDriver::_powerOnDetectPin( ( InputPin ) ChannelNone );

namespace HamJet {
namespace Drivers
{
    /// CANBridgedRingOverSocketDriver
    ///   The driver is implemented with 2 CAN BUS that will appear as single BUS to higher layer. The design is very
    ///     specific for AVX-DS system. The two CAN bus will referred as StationStart (SS) and StationEnd (SE). Both
    ///     bus are on the same Ring (series connection).
    CANBridgedRingOverSocketDriver::CANBridgedRingOverSocketDriver( SocketDriver& start,
                                                                    SocketDriver& end ) :
        CANOverSocketDriver(start),
        _startPort( start, CANPortIndex::CAN1 ),
        _endPort( end, CANPortIndex::CAN2 ),
        _pactiveSocket( nullptr )
    {
        _canPorts.Add(_startPort);
        _canPorts.Add(_endPort);

        // 'NotApplicable' status is used in this driver as initial state when the driver is not aware yet of its behaviour
        //  The behaviour of 'NotApplicable' never bridge and never check for fault. Only reads and write in CAN1(SS).
        SetRingStatus( RingStatus::NotApplicable );

        // Enable diagnostics for measuring CAN Message orbit time from SS to SE of PO units.
        // Optionally this can be disabled when branching for release.
        RingDriverDiagnostics::CANMessageOrbitTimeDiagnostic.Enable();
    }

    SocketDriver* CANBridgedRingOverSocketDriver::GetActiveSocket()
    {
        _TRACE_ASSERT_(_pactiveSocket != nullptr );
        return _pactiveSocket;
    }

    void CANBridgedRingOverSocketDriver::SetRingStatus( RingStatus status )
    {
        // It should not change the status if its currently broken (unless we're forcing a break).
        // Change of RingStatus from Broken only happens when the ring is healed internally.
        if ( ( Status() != RingStatus::Broken ) || ( status == RingStatus::ForcedBreak ) )
        {
            RingDriver::SetRingStatus( status );
        }
    }

    bool CANBridgedRingOverSocketDriver::SendOn( SocketDriver& socket, const CANFrame& frame )
    {
        // set active socket, then send.
        _pactiveSocket = &socket;
        return CANOverSocketDriver::Send( frame );
    }

    bool CANBridgedRingOverSocketDriver::Send( const CANFrame& frame )
    {
        // Send out all queued bridged messages for each _port
        //
        SendPendingTxFrames();

        // Save source address information. This will be used to detect ring fault
        //  The CANFrame Identifier is in 29-bit Identifier format.
        //
        HamJet::Protocols::ISO11783Protocol::CANFrame isoCANFrame;
        isoCANFrame.SetIdentifier( frame.Identifier() );

        if ( Status() == RingStatus::Working || Status() == RingStatus::Broken )
        {
            if ( !_ringStatusCheckTimerExpiry.IsRunning() )
            {
                // start monitoring for ring status.
                _monitoredSourceAddress = isoCANFrame.Source();
                _ringStatusCheckTimerExpiry.Start( _RingCheckForBrokenStatusExpiryTimeout );

                // also measure CAN message orbit time when Ring is not Broken.
                if ( Status() != RingStatus::Broken )
                {
                    RingDriverDiagnostics::CANMessageOrbitTimeDiagnostic.Start( isoCANFrame.PGN() );
                }
            }
        }

        // append mySourceAddresses in case this is new address
        //
        _mySourceAddresses.AppendAddress( isoCANFrame.Source() );

        // Rules for Sending CANFrames:
        //  1. All Except PO + Single: Send on SS + SE
        //  2. PO + Single: Send on SS
        //  3. PO + Single: Send to SS & SE when Network is Fault and SE is powered
        //
        bool sentOrQueued = SendOn( _startPort.Socket, frame);
        if ( !sentOrQueued )
        {
            sentOrQueued = AddFrameToTxQueue( _startPort, frame );
        }

        // Consider sending to CAN2.
        if ( sentOrQueued && ( Status() == RingStatus::ForcedBreak || Status() == RingStatus::Broken ) && IsEndPortPowered() )
        {
            if ( !SendOn( _endPort.Socket, frame) )
            {
                AddFrameToTxQueue( _endPort, frame );
            }
        }

        return sentOrQueued;
    }

    void CANBridgedRingOverSocketDriver::SendPendingTxFrames()
    {
        for ( const auto& iterator : _canPorts )
        {
            while ( !iterator.Item().TxQueue.IsEmpty() )
            {
                CANFrame* prxFrame = iterator.Item().TxQueue.Tail();

                if ( SendOn( iterator.Item().Socket, *prxFrame ) )
                {
                    iterator.Item().TxQueue.Dequeue();
                }
                else
                {
                    // theres no point sending succeeding frames if this Send() fails.
                    break;
                }
            }
        }
    }

    bool CANBridgedRingOverSocketDriver::Fetch( CANFrame& frame )
    {
        if (!_rxFrameQueue.IsEmpty())
        {
            CANFrame* prxFrame = _rxFrameQueue.Tail();
            frame = *prxFrame;
            _rxFrameQueue.Dequeue();

            return true;
        }

        return false;
    }

    bool CANBridgedRingOverSocketDriver::FetchOn( SocketDriver& socket, HamJet::Protocols::BaseProtocol::CANFrame& frame )
    {
        _pactiveSocket = &socket;
        return CANOverSocketDriver::Fetch( frame );
    }

    bool CANBridgedRingOverSocketDriver::HasFramesToFetch()
    {
        // Rules of Receiving CANMessages
        // 1. All except PO and Single, send/receive on SS + SE (i.e both socket)
        // 2. PO and Single: send/receive on SS only. (i.e _startPort and RingStatus::Working)
        // 3. PO and Single: send/receive on SS + SE when in NetworkFault and SE is powered

        for ( const auto& iterator : _canPorts )
        {
            CANPort& port = iterator.Item();
            CANFrame frame;

            while ( FetchOn( port.Socket, frame ) )
            {
                HamJet::Protocols::ISO11783Protocol::CANFrame isoCANFrame;
                isoCANFrame.SetIdentifier( frame.Identifier() );
                // Its has a valid CAN Frame. Update the PortIdentifier
                frame.SetReceivedPortIndex( port.PortIndex == CANPortIndex::CAN1 ? 0 : 1 );

                // Check for RingFault and update Status if needed.
                if ( _monitoredSourceAddress != HamJet::Protocols::ISO11783Protocol::Address::AddressNull )
                {
                    bool resetRingStatusCheck = false;
                    if ( Status() == RingStatus::Working )
                    {
                        if ( _monitoredSourceAddress == isoCANFrame.Source() )
                        {
                            // everything looks good! restart ring status check cycle.
                            resetRingStatusCheck = true;

                            // This may be the message that is marked for orbit time measurement. Call Stop() and let the it handle if so.
                            RingDriverDiagnostics::CANMessageOrbitTimeDiagnostic.Stop( isoCANFrame.PGN() );
                        }
                        else
                        {
                            // This message is a CANFrame from other units in ring bus. Check if the timer has expired which could mean
                            //  we've been waiting for a round trip message that did not make it on time.
                            if ( _ringStatusCheckTimerExpiry.IsExpired() )
                            {
                                RingDriver::SetRingStatus( RingStatus::Broken );
                                resetRingStatusCheck = true;

                                // Orbit time measurement is affected when Ring is broken. Let it know that Ring is broken.
                                RingDriverDiagnostics::CANMessageOrbitTimeDiagnostic.HandleRingBroken();
                            }
                        }
                    }
                    else
                    {
                        if ( Status() == RingStatus::Broken && _monitoredSourceAddress == isoCANFrame.Source() )
                        {
                            // Not broken anymore!
                            RingDriver::SetRingStatus( RingStatus::Working );
                            resetRingStatusCheck = true;
                        }
                    }

                    if ( resetRingStatusCheck )
                    {
                        _ringStatusCheckTimerExpiry.Stop();
                        _monitoredSourceAddress = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;
                    }
                }

                // Add Frame to _rxFrameQueue.
                //  1. When RingStatus is ForcedBreak ( This all P-lines except port outer and single jet ).
                //  2. All frames received in CAN1
                //  3. When its RingStatus is Broken (Port Outer or Single)
                if ( port.PortIndex == CANPortIndex::CAN1 ||
                     Status() == RingStatus::ForcedBreak ||
                     Status() == RingStatus::Broken )
                {
                    CANFrame* pframe = _rxFrameQueue.Head();
                    *pframe = frame;
                    _rxFrameQueue.Enqueue();
                    ReceivedAndQueued++;
                }

                // Bridge this CAN frame if needed.
                if ( BridgeThisFrame( port.PortIndex, isoCANFrame ) )
                {
                    CANPort& otherPort = port.PortIndex == CANPortIndex::CAN1 ? _endPort : _startPort;
                    if ( !otherPort.TxQueue.IsFull() )
                    {
                        CANFrame *ptxQueue = otherPort.TxQueue.Head();
                        *ptxQueue = frame;
                        otherPort.TxQueue.Enqueue();
                    }
                    else
                    {
                        otherPort.DroppedBridgedMessageCount++;
                    }
                }
            }
        }

        return (!_rxFrameQueue.IsEmpty());
    }

    bool CANBridgedRingOverSocketDriver::AddFrameToTxQueue( CANPort& canPort, const CANFrame& frame )
    {
        if ( !canPort.TxQueue.IsFull() )
        {
            CANFrame *ptxQueue = canPort.TxQueue.Head();
            *ptxQueue = frame;
            canPort.TxQueue.Enqueue();
            return true;
        }

        canPort.DroppedBridgedMessageCount;
        return false;
    }

    bool CANBridgedRingOverSocketDriver::BridgeThisFrame( CANPortIndex source, HamJet::Protocols::ISO11783Protocol::CANFrame& isoCANFrame ) const
    {
        // Bridging Rules (Intra networking)
        // 1. All except PO and Single: Bridge message when SE is powered and Message not from itself.
        // 2. PO Only: Bridge message when:
        //      a. network is fault and SE is powered,
        //      b. message not from itself
        //      c. message does not have Bridged Flag Set (probably not needed)

        // Bridge when Broken or ForcedBreak (#1 & #2.a)
        if ( Status() == RingStatus::Broken || Status() == RingStatus::ForcedBreak )
        {
            // only bridge frame from other unit (#2.b)
            if ( !_mySourceAddresses.IsAddressPresent( isoCANFrame.Source() ) )
            {
                // when bridging to CAN2, SE should be powered (#2.a)
                return ( source == CANPortIndex::CAN1 ? IsEndPortPowered() : true );
            }
        }

        return false;
    }

    bool CANBridgedRingOverSocketDriver::HasFault() const
    {
        return Status() == RingStatus::Broken;
    }

    bool CANBridgedRingOverSocketDriver::IsEndPortPowered() const
    {
        // PENDING: Should the driver have knowledge about this GPIO? Or driver just be told about the SE power status?
        if ( _powerOnDetectPin != ChannelNone )
        {
            bool active = false;
            return HAL::ReadPin(_powerOnDetectPin, active, true ) ? active : false;
        }

        //PENDING: For Simulation, always assume CAN2(SE) is powered. Hence always return true;
        return true;
    }

    void CANBridgedRingOverSocketDriver::DumpCounters()
    {
        CANOverSocketDriver::DumpCounters();
        Trace::WriteLine("CANOverUDPDriver:");
        Trace::WriteLine( "  CAN1 Dropped Bridge Msg     %u", _startPort.DroppedBridgedMessageCount );
        Trace::WriteLine( "  CAN2 Dropped Bridge Msg     %u", _endPort.DroppedBridgedMessageCount );
        Trace::WriteLine("");
    }

}
}
