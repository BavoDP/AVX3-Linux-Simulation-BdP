/// STM32F4xx implementation of CAN Bridged Ring Driver.
///


// Includes
#include <stdint.h>
#include "HJHAL/Extensions/STM32F4xxCANBridgedRingDriver.h"

// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"

#include "HamRTime/Diagnostics/Debug.h"


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef CAN1
#undef CAN2

using HamJet::RTE::Blocking::ISettable;
using HamJet::Protocols::BaseProtocol::CANFrame;

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;

/// STM32F4xxCANBridgedRingDriver Constructor
///
STM32F4xxCANBridgedRingDriver::STM32F4xxCANBridgedRingDriver( STM32F4xxCANDriver::Port start,
                                        STM32F4xxCANDriver::Port end,
                                        HamJet::RTE::Blocking::ISettable* prxEvent,
                                        HamJet::RTE::Blocking::ISettable* ptxEvent,
                                        uint32_t bitRate,
                                        RTE::Collections::BaseMinQueue<RawCANFrame>& rxFrameQueue,
                                        CANDriver::Config config /*=CANDriver::Config::DefaultConfig*/ )
   : STM32F4xxCANRingDriver( start, end, prxEvent, ptxEvent, bitRate, rxFrameQueue, config ),
    _startPort( start ),
    _endPort( end )
{
    InitialiseCANPeripheral( start, bitRate, config );
    InitialiseCANPeripheral( end, bitRate, config );

    // 'NotApplicable' status is used in this driver as initial state when the driver is not aware yet of its behaviour
    //  The behaviour of 'NotApplicable' never bridge and never check for fault. Only reads and write in CAN1(SS).
    RingDriver::SetRingStatus( RingStatus::NotApplicable );

    // Enable diagnostics for measuring CAN Message orbit time from SS to SE of PO units.
    // Optionally this can be disabled when branching for release.
    RingDriverDiagnostics::CANMessageOrbitTimeDiagnostic.Enable();

    _canPorts.Add( _startPort );
    _canPorts.Add( _endPort );

    SetCANRegister( &_startPort.CANBase );
}

void STM32F4xxCANBridgedRingDriver::SetRingStatus( RingStatus status )
{
    // It should not change the status if its currently broken. Change of RingStatus from Broken
    //  only happens when the ring is healed.
    if ( Status() != RingStatus::Broken )
    {
        RingDriver::SetRingStatus( status );
    }
}

bool STM32F4xxCANBridgedRingDriver::SendOn( CANRegisters& canBase, const CANFrame& frame )
{
    SetCANRegister( &canBase );
    return STM32F4xxCANDriver::Send( frame );
}

bool STM32F4xxCANBridgedRingDriver::Send( const CANFrame& frame )
{
    // Save source address information. This will be used to detect ring fault
    //  The CANFrame Identifier is in 29-bit Identifier format.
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
    _mySourceAddresses.AppendAddress( isoCANFrame.Source() );

    // Rules for Sending CANFrames:
    //  1. All Except PO + Single: Send on SS + SE
    //  2. PO + Single: Send on SS
    //  3. PO + Single: Send to SS & SE when Network is Fault and SE is powered
    bool queued = AddFrameToTxQueue( _startPort, frame );
    SendPendingTxFrames( _startPort.PortIndex );

    // Consider sending to CAN2.
    if ( ( Status() == RingStatus::ForcedBreak || Status() == RingStatus::Broken ) && IsEndPortPowered() )
    {
        (void) AddFrameToTxQueue( _endPort, frame );
        SendPendingTxFrames( _endPort.PortIndex );
    }

    return queued;
}

bool STM32F4xxCANBridgedRingDriver::SendQueue( RawCANFrameQueue& queue, CANRegisters& canBase )
{
    bool allSentOK = true;
    while ( !queue.IsEmpty() && allSentOK )
    {
        CANFrame canFrame;
        RawCANFrame* prawFrame = queue.Tail();
        prawFrame->ConvertToCANFrame( canFrame );

        if ( this->SendOn( canBase, canFrame ) )
        {
            queue.Dequeue();
        }
        else
        {
            // Theres no point trying to send succeeding frames if this Send() fails.
            allSentOK = false;
        }
    }

    return allSentOK;
}

void STM32F4xxCANBridgedRingDriver::SendPendingTxFrames( STM32F4xxCANDriver::Port port )
{
    auto& canPort = ( port == _startPort.PortIndex )
                    ? _startPort
                    : _endPort;

    // HLDM #604: Low-latency on the Bridging is the highest priority.
    //            Try to empty the bridge queue first.
    if ( SendQueue( canPort.TxBridgeQueue, canPort.CANBase ) )
    {
        SendQueue( canPort.TxApplicationQueue, canPort.CANBase );
    }
}

/// FIFO0 Receive ISR Function.
/// Filters the frames received on each CAN port and adds valid ones to the
/// rx queue.
void STM32F4xxCANBridgedRingDriver::Rx0IsrFunc( STM32F4xxCANDriver::Port port )
{
    // Rules of Receiving CANMessages
    // 1. All except PO and Single, send/receive on SS + SE (i.e both socket)
    // 2. PO and Single: send/receive on SS only. (i.e _startPort and RingStatus::Working)
    // 3. PO and Single: send/receive on SS + SE when in NetworkFault and SE is powered

    CANRegisters* pcanBase = (CANRegisters*)static_cast<uint32_t>( port );

    if ( !_rxFrameQueue.IsFull() )
    {
        RawCANFrame* prxFrame = _rxFrameQueue.Head();
        ReadOutRawFrame( *prxFrame, pcanBase, false );
        prxFrame->ReceivedPortIndex = ( port == STM32F4xxCANDriver::Port::CAN1 ) ? 0 : 1;

        HamJet::Protocols::ISO11783Protocol::CANFrame isoCANFrame;
        isoCANFrame.SetIdentifier( IDREG32_TO_ID29( prxFrame->Identifier ) );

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

        // Add Frame to _rxFrameQueue in any of the following condition.
        //  1. When RingStatus is ForcedBreak ( This all P-lines except port outer and single jet ).
        //  2. Frames received from CAN1
        //  3. When its RingStatus is Broken (Port Outer or Single)
        if ( port == STM32F4xxCANDriver::Port::CAN1 ||
             Status() == RingStatus::ForcedBreak ||
             Status() == RingStatus::Broken )
        {
            _rxFrameQueue.Enqueue();
            ReceivedAndQueued++;
        }

        if ( BridgeThisFrame( port, isoCANFrame ) )
        {
            CANPort& otherPort = ( port == STM32F4xxCANDriver::Port::CAN1 ) ? _endPort : _startPort;

            // Try sending it out NOW!
            // PENDING: We might be able to just put this to the queue and
            //          try sending pending messages out from the queues on this port.
            //          See review comment on review 4046.
            //          I'm settling down with this for now. The message orbit time
            //          diagnostic should tell us how well this works.
            //          I've tested the method as described above. Worked OK, but I
            //          couldn't tell the difference from CANLogger.
            HamJet::Protocols::BaseProtocol::CANFrame frame;
            prxFrame->ConvertToCANFrame( frame );
            if ( SendOn( otherPort.CANBase, frame ) )
            {
                // SENT! Nothing else to do.
            }
            else if ( !otherPort.TxBridgeQueue.IsFull() )
            {
                // Queue it and send it out later.
                RawCANFrame* pframe = otherPort.TxBridgeQueue.Head();
                pframe->Identifier = prxFrame->Identifier;
                pframe->DataLengthAndTimeStamp = prxFrame->DataLengthAndTimeStamp;
                pframe->ReceivedPortIndex = prxFrame->ReceivedPortIndex;
                memcpy( pframe->Data, prxFrame->Data, CANFrame::DataCapacity );

                otherPort.TxBridgeQueue.Enqueue();
            }
            else
            {
                otherPort.DroppedBridgedMessageCount++;
            }
        }

        // Release the FIFO Output Mailbox
        pcanBase->RF0R = CAN_RF0R_RFOM0;

        ISettable::SafeSet(_prxEvent);
    }
    else
    {
        // We can't just leave the frame there as it will then keep
        // interrupting us - we have to discard it...
        // Release the FIFO Output Mailbox
        pcanBase->RF0R = CAN_RF0R_RFOM0;

        RxOverruns++;
    }
}

/// Transmit ISR Function.
/// Clears the appropriate TSR RQCPx bits and also sets the Tx Event
/// to allow more frames to be sent.
/// In this implementation, it also sends the pending TxFrames since its guaranteed that
///   mailbox becomes available.
void STM32F4xxCANBridgedRingDriver::TxIsrFunc(STM32F4xxCANDriver::Port port)
{
    STM32F4xxCANDriver::TxIsrFunc( port );

    //This is probably a good place to empty out the TxBuffer as there is a recently available mailbox.
    SendPendingTxFrames( port );
}

bool STM32F4xxCANBridgedRingDriver::AddFrameToTxQueue( CANPort& canPort, const CANFrame& frame )
{
    if ( !canPort.TxApplicationQueue.IsFull() )
    {
        RawCANFrame *ptxQueue = canPort.TxApplicationQueue.Head();
        ptxQueue->Identifier = frame.IsStandardIdentifier() ? ID11_TO_IDREG32(frame.Identifier())
                                                            : ID29_TO_IDREG32(frame.Identifier());
        ptxQueue->DataLengthAndTimeStamp = DLC_TO_DLCREG32( frame.DLC() ) | TIME_TO_DLCREG32( frame.TimeStamp() );
        memcpy( (uint8_t*)ptxQueue->Data, frame.PeekData(), CANFrame::DataCapacity );
        canPort.TxApplicationQueue.Enqueue();

        return true;
    }

    return false;
}

bool STM32F4xxCANBridgedRingDriver::BridgeThisFrame( STM32F4xxCANDriver::Port port, HamJet::Protocols::ISO11783Protocol::CANFrame& isoCANFrame ) const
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
            return ( port == Port::CAN1 ? IsEndPortPowered() : true );
        }
    }

    return false;
}

bool STM32F4xxCANBridgedRingDriver::IsEndPortPowered() const
{
    // PENDING: Add this to Code Gen. Pass GPIOS to constructor of this driver.
    //  May use variables -> GPIODriver* _pinputSTN_ONPortDriver; uint32_t _inputSTN_ON_Pin;
    //
    return true;
}

void STM32F4xxCANBridgedRingDriver::DumpCounters()
{
    STM32F4xxCANRingDriver::DumpCounters();
    Trace::WriteLine( "  CAN1 Dropped Bridge Msg     %u", _startPort.DroppedBridgedMessageCount );
    Trace::WriteLine( "  CAN2 Dropped Bridge Msg     %u", _endPort.DroppedBridgedMessageCount );
    Trace::WriteLine( "" );
}