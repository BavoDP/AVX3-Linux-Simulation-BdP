/// A NIL (NIL Isn't LIN) driver that sends and receives full NIL frames via
/// a USARTDriver.
///

// Includes
#include "BaseProtocol/NIL.h"
#include "NILDriver.h"
#include "HJHAL/USARTDriver.h"
#include "HamRTime/Collections/MinQueue.h"
#include "HamRTime/Utilities/LeakyBucket.h"

// Defines

// Types

class TestNILOverUSARTDriver;

namespace HamJet {
namespace Drivers
{
    /// A NIL (NIL Isn't LIN) driver that sends and receives full NIL frames via
    /// a USARTDriver.
    ///
    class NILOverUSARTDriver : public NILDriver
    {
    public:

        /// NILOverUSART Constructor
        ///
        NILOverUSARTDriver(HamJet::Drivers::USARTDriver* pusart);

        /// @see NILDriver::Write
        ///
        bool Write( const HamJet::Protocols::BaseProtocol::NILFrame& frame ) override;

        /// @see NILDriver::Read
        ///
        bool Read( HamJet::Protocols::BaseProtocol::NILFrame& into, TunnelType tunnel = NIL::TunnelAll ) override;

        /// @see NILDriver::HasFramesToRead
        ///
        bool HasFramesToRead() override;

        /// Read and decode a NIL frame and tunnel type from the underlying NILDriver.
        ///
        /// @param into           NIL frame that the received data is stored in.
        ///
        /// @param pframeTunnel   Tunnel type of the frame is stored here.
        ///
        /// @return               Returns true if a frame was read, false otherwise.
        ///
        bool GetFrameAndTunnel( HamJet::Protocols::BaseProtocol::NILFrame& into, TunnelType* pframeTunnel = nullptr );

        /// @see NILDriver::DumpCounters
        ///
        void DumpCounters() override;

        /// @see NILOverUSARTDriver::HasFault
        bool HasFault() const;

    private:
        // PENDING:(NE:) These numbers are pretty arbitrary but were
        // chosen so that the leaky bucket will fault if the error occurs
        // more than one in ten frames on average
        static constexpr uint32_t _LeakyBucketIncrement = 20;
        static constexpr uint32_t _LeakyBucketDecrement = 2;

        // Called by HasFramesToRead to read bytes from the UART
        // May or may not result in a frame being available to be read
        bool ReadUART();

        HamJet::Drivers::USARTDriver* _puart;
        // PENDING: What size does this need to be
        HamJet::RTE::Collections::MinQueue<HamJet::Protocols::BaseProtocol::NILFrame, 1> _tunnelAFrames;
        // PENDING: What size does this need to be
        HamJet::RTE::Collections::MinQueue<HamJet::Protocols::BaseProtocol::NILFrame, 1> _tunnelBFrames;

        bool _haveFrame;

        uint16_t _sequenceNumber;

        HamJet::RTE::Utilities::SimpleLeakyBucket _sendErrorBucket;
        HamJet::RTE::Utilities::SimpleLeakyBucket _receiveErrorBucket;

        // Let the test cases get deep access
        friend class ::TestNILOverUSARTDriver;
    };

}
}
