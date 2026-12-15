/// A CAN over NIL Driver which sends and receives CAN frames using the
/// NIL protocol.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/CANDriver.h"
#include "HJHAL/NILDriver.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Utilities/LeakyBucket.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Provides encoding and decoding between CAN and UART.
    ///
    class CANOverNILDriver : public CANDriver, HamJet::Protocols::BaseProtocol::NIL
    {
    public:
        /// Create a new CANOverNILDriver
        ///
        CANOverNILDriver(NILDriver* pnil, NIL::TunnelType tunnel = NIL::TunnelAll);

        /// @see CANDriver::Fetch
        ///
        bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see CANDriver::Send
        ///
        bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see CANDriver::HasFramesToFetch
        ///
        bool HasFramesToFetch() override;

        /// Print the counters for testing purposes
        ///
        void DumpCounters() override;

        /// @see CANDriver::ApplyFilter
        ///
        void ApplyFilter( CANFrameFilter filter ) override;

        /// @see CANDriverDiagnostics::HasFault
        bool HasFault() const override;

    private:
        // PENDING:(NE:) These numbers are pretty arbitrary but were
        // chosen so that the leaky bucket will fault if the error occurs
        // more than one in ten frames on average
        static constexpr uint32_t _LeakyBucketIncrement = 20;
        static constexpr uint32_t _LeakyBucketDecrement = 2;

        /// Filter implementation that determines whether the identifier matches
        /// the filter or not.
        ///
        /// @param  identifier  CAN frame identifier
        ///
        /// @return true if the identifier matches a filter, false otherwise.
        ///
        bool FilterIdentifier(uint32_t identifier);

        NILDriver* _pnil;
        NIL::TunnelType _tunnel;
        uint8_t _flag;
        uint16_t _sequenceNumber;

        // Size of 28 chosen to match the number of filters the STM32F3xx and STM32F4xx have.
        static const uint32_t FilterListLength = 28;
        HamJet::RTE::Collections::FixedSizeList<CANFrameFilter, FilterListLength> _filters;

        HamJet::RTE::Utilities::SimpleLeakyBucket _transmitErrorBucket;
        HamJet::RTE::Utilities::SimpleLeakyBucket _receiveErrorBucket;

    };

}
}
