//////////////////////////////////////////////////////////////////////////////////////////////
///
/// CAN Tunnel Driver
///
/// This file implements the routines for the CANTunnelDriver class.
///
/// @file   CANTunnelDriver.cpp
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdint.h>
#include <stdio.h>

#include "CANTunnelDriverLog.h"
#include "CANTunnelDriver.h"
#include "SystemAccess/CANTunnelServiceAPI.h"
#include "SystemAccess/SystemAccessLogAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Macro Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
//  Type Definitions
//
using namespace HamJet::Drivers;
using namespace HamJet::Protocols::BaseProtocol;

namespace HamJet {
namespace SystemAccess {
namespace AVX3
{
    //////////////////////////////////////////////////////////////////////////////////////////////
    //  Private Routine Declarations
    //

    //////////////////////////////////////////////////////////////////////////////////////////////
    //  Private Data
    //

    //////////////////////////////////////////////////////////////////////////////////////////////
    //  CANTunnelDriver Class Routines
    //////////////////////////////////////////////////////////////////////////////////////////////

    /// CANTunnelDriver Constructor
    ///
    CANTunnelDriver::CANTunnelDriver( int instance, char* logFolderName, char* userId ) :
        CANDriver( nullptr, nullptr ),
        _rxEnabled(true),
        _txEnabled(true),
        _instance(instance)
    {
        int index = 0;

        NILBundlesReceived = 0;
        NILBundleReceiveErrors = 0;
        NILFramesReceived = 0;
        NILFramesSent = 0;
        InvalidCANFrames = 0;
        InvalidNILFrames = 0;

        _loggingEnabled = false;

        _nilBundleDataPt = _nilBundle;
        _bytesReceived = 0;
        _nilFrameCount = 0;
        _sequenceNumber = 0;

        _rxCount = 0;

        _pencoderDecoder = new NILEncoderDecoder();

        for ( index = 0; index < MAXIMUM_NILFRAMES_PER_NILBUNDLE; index++ )
        {
            NILFramesPerNILBuffer[index] = 0;
        }

        CANTunnelDriverLogOpen( instance, logFolderName, userId );
    }

    /// CANTunnelDriver Destructor
    ///
    CANTunnelDriver::~CANTunnelDriver()
    {
        CANTunnelDriverLogClose( _instance );
    }

    void CANTunnelDriver::EnableLogging()
    {
        _loggingEnabled = true;
    }

    void CANTunnelDriver::DisableLogging()
    {
        _loggingEnabled = false;
    }

    /// Send a single CAN frame via the CAN Tunnel.
    /// @see    CANDriver::Send()
    ///
    bool CANTunnelDriver::Send( const CANFrame& canFrame )
    {
        bool sent = false;

        // Frames are sent out straight away
        if ( _txEnabled )
        {
            uint32_t totalLength;

            NILFrame nilFrame;

            NIL::ConvertCANFrameToNILFrame( canFrame, nilFrame, _sequenceNumber++, TunnelType::TunnelAll );

            uint8_t nilFrameData[NIL::MaxCANPacketLength];

            NILEncoderDecoder::EncodeFrame( nilFrame, nilFrameData, totalLength );

            if ( totalLength > 0 )
            {
                if ( SendToCANTunnel( _instance, (unsigned char *)nilFrameData, totalLength ) == totalLength )
                {
                    Transmitted++;
                    NILFramesSent++;
                    sent = true;

                    if ( _loggingEnabled )
                    {
                        // Dump frame to traffic log
                        CANTunnelDriverLogRecordEntry( _instance, "TX", canFrame );
                    }
                }
                else
                {
                    TransmitErrors++;
                }
            }
            else
            {
                InvalidCANFrames++;
            }
        }

        return sent;
    }

    /// Read a single CAN frame from the CAN Device's receive queue.
    /// @see    CANDriver::Fetch()
    ///
    bool CANTunnelDriver::Fetch(CANFrame& canFrame)
    {
        bool readOk = false;

        // NOTE:
        // _nilBundle points to the start of the NIL frame bundle
        // _nilBundleDataPt points to the next byte in the NIL frame in the bundle

        NILFrame nilFrame;

        if ( ( _nilBundleDataPt - _nilBundle ) >= _bytesReceived )
        {
            // All NIL frames in NIL frame bundle have been processed - need to get another bundle

            // Record the number of frames in the previous bundle
            if ( _nilFrameCount > 0 )
            {
                NILFramesPerNILBuffer[_nilFrameCount - 1]++;
            }

            // Get a new bundle of NIL frames
            _bytesReceived = ReceiveFromCANTunnel( _instance, _nilBundle, sizeof(_nilBundle) );

            _rxCount++;

            if ( _bytesReceived > 0 )
            {
                NILBundlesReceived++;

                _nilBundleDataPt = _nilBundle;
                _nilFrameCount = 0;

                // Extract next NIL frame from the NIL frame bundle
                if ( ExtractNextNILFrame( nilFrame ) )
                {
                    _nilFrameCount++;

                    if ( ConvertNILFrameToCANFrame( nilFrame, canFrame ) )
                    {
                        readOk = true;
                    }
                    else
                    {
                        InvalidNILFrames++;
                        ReceiveErrors++;
                    }
                }
                else
                {
                    // Unable to extract a NIL frame
                }
            }
            else
            {
                NILBundleReceiveErrors++;
            }
        }
        else
        {
            // Extract next NIL frame from the NIL frame bundle
            if ( ExtractNextNILFrame( nilFrame ) )
            {
                _nilFrameCount++;

                if ( ConvertNILFrameToCANFrame( nilFrame, canFrame ) )
                {
                    readOk = true;
                }
                else
                {
                    InvalidNILFrames++;
                    ReceiveErrors++;
                }
            }
            else
            {
                // Unable to extract a NIL frame
            }
        }

        if ( readOk && _loggingEnabled )
        {
            // Dump frame to traffic log
            CANTunnelDriverLogRecordEntry( _instance, "RX", canFrame );
        }

        return readOk;

    } // Fetch


    bool CANTunnelDriver::HasFramesToFetch()
    {
        return false;
    }

    void CANTunnelDriver::DumpCounters()
    {

    }

    void CANTunnelDriver::ApplyFilter( CANFrameFilter filter )
    {
        (void)filter;
    }

    bool CANTunnelDriver::ExtractNextNILFrame( NILFrame& nilFrame )
    {
        bool frameExtracted = false;

        bool frameDecoded = false;

        // Process NIL bundle one byte at a time until we read a frame successfully
        // or run out of data
        while ( ( !frameDecoded ) &&
            ( ( _nilBundleDataPt - _nilBundle ) < _bytesReceived ) )

        {
            if ( _pencoderDecoder->DecodeByte( *_nilBundleDataPt, ReceiveErrors ) )
            {
                frameDecoded = true;
            }
            else
            {
                // Not a complete frame yet, keep reading..
                _nilBundleDataPt++;
            }
        }

        if ( _pencoderDecoder->FetchFrame( nilFrame ) )
        {
            // Got a complete frame
            ReceivedAndQueued++;

            frameExtracted = true;
        }
        else
        {
            // No decoded frame
        }

        return frameExtracted;

    } // ExtractNextNILFrame

} // namespace AVX3
} // namespace SystemAccess
} // namespace HamJet
