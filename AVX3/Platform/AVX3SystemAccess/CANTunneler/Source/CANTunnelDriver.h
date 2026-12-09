//////////////////////////////////////////////////////////////////////////////////////////////
///
/// CAN Tunnel Driver
///
/// This file defines the CANTunnelDriver class.
///
/// @file   CANTunnelDriver.h
///

#ifndef __CANTUNNELDRIVER_H__
#define __CANTUNNELDRIVER_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include <stdint.h>

#include "BaseProtocol/CANFrame.h"
#include "BaseProtocol/NIL.h"
#include "HJHAL/CANDriver.h"
#include "HJHAL/CANOverNILDriver.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  CAN Tunnel Driver Macro Definitions
//////////////////////////////////////////////////////////////////////////////////////////////
#define MAXIMUM_NILFRAMES_PER_NILBUNDLE 35
#define NILBUNDLE_SIZE 200

//////////////////////////////////////////////////////////////////////////////////////////////
//  CAN Tunnel Driver Class Definition
//////////////////////////////////////////////////////////////////////////////////////////////

namespace HamJet {
namespace SystemAccess {
namespace AVX3
{
    /// CAN Tunnel Driver interface implementation.
    ///
    class CANTunnelDriver : public HamJet::Drivers::CANDriver, HamJet::Protocols::BaseProtocol::NIL
    {
    public:
        /// CANTunnelDriver Constructor
        ///
        /// @param  instance    CAN instance (used for determining which CAN side to connect to)
        ///
        CANTunnelDriver( int instance, char* logFolderName, char * userId );

        virtual ~CANTunnelDriver();

        /// @see CANDriver::Fetch
        ///
        bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& canFrame ) override;

        /// @see CANDriver::Send
        ///
        bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& canFrame ) override;

        /// @see CANDriver::HasFramesToFetch
        ///
        bool HasFramesToFetch() override;

        /// Print the counters for testing purposes
        ///
        void DumpCounters() override;

        /// @see CANDriver::ApplyFilter
        ///
        void ApplyFilter( CANFrameFilter filter ) override;

        virtual void EnableLogging(void);
        virtual void DisableLogging(void);

        void SetRxEnabled(bool enabled) { _rxEnabled = enabled; }
        void SetTxEnabled(bool enabled) { _txEnabled = enabled; }
        void SetInstance(int instance)  { _instance = instance; }

        // Counters
        int NILBundlesReceived;
        int NILBundleReceiveErrors;
        int NILFramesReceived;
        int NILFramesSent;
        int InvalidCANFrames;
        int InvalidNILFrames;

        int NILFramesPerNILBuffer[MAXIMUM_NILFRAMES_PER_NILBUNDLE];

    private:
        bool _rxEnabled;
        bool _txEnabled;
        int  _instance;

        bool _loggingEnabled;

        uint8_t _nilBundle[NILBUNDLE_SIZE];
        uint8_t * _nilBundleDataPt;
        int _nilFrameCount;
        int _rxCount;
        int _bytesReceived;
        uint16_t _sequenceNumber;

        HamJet::Protocols::BaseProtocol::NILEncoderDecoder * _pencoderDecoder;

        bool ExtractNextNILFrame( HamJet::Protocols::BaseProtocol::NILFrame& nilFrame );
        bool NILFrameIsValid( uint8_t * nilFrame );
        uint8_t* FindNextNILFrame();

    };

} // namespace AVX3
} // namespace SystemAccess
} // namespace HamJet

#endif // __CANTUNNELDRIVER_H__
