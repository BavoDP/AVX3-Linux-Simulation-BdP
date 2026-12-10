///
/// An interface to the Parameter Group Triggers required for HJNetworkComms
/// internal classes.
///
/// Call these triggers whenever you want HJNetworkComms to process
///
/// @file   PeriodicTriggerInterop.h
/// @date   02/03/2016
///

#ifndef __PGTRIGGERINTEROP_H__
#define __PGTRIGGERINTEROP_H__

// Includes
#include <stdint.h>
#include "ISO11783Comms/PDUBuffer.h"

// Defines

// Global data

// Macros

// Functions

namespace HamJet {
namespace Comms {
namespace Network
{
    // Types

    class PGTriggerInterop
    {
    public:
        static bool MainPGTriggerHandles( const HamJet::Comms::ISO11783::PDU& pdu );

        /// @attribute Trigger(MainPG, PG)
        ///
        static void MainPGTrigger( const HamJet::Comms::ISO11783::PDU& pdu );


        static bool CommandPGTriggerHandles( const HamJet::Comms::ISO11783::PDU& pdu );

        /// @attribute Trigger(CommandPG, PG)
        ///
        static void CommandPGTrigger( const HamJet::Comms::ISO11783::PDU& pdu );


        /// @attribute Trigger(Request, PGRequest)
        ///
        static void RequestTrigger( const HamJet::Comms::ISO11783::PDU& pdu );

        /// @attribute Trigger(ComplexRequest, PGComplexRequest)
        ///
        static void ComplexRequestTrigger( const HamJet::Comms::ISO11783::PDU& pdu );

        /// @attribute Trigger(ComplexCommand, PGCommand)
        ///
        static void ComplexCommandTrigger( const HamJet::Comms::ISO11783::PDU& pdu );

    private:
        /// Private constructor as this is a static class
        PGTriggerInterop() = default;
        ~PGTriggerInterop() = default;

    };

} // namespace Network
} // namespace Comms
} // namespace HamJet

#endif // __PGTRIGGERINTERFACE_H__