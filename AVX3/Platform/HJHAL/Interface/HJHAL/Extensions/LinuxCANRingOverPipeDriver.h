///
/// Linux CAN driver for the ring bus using pipes
///
/// @file   LinuxCANRingOverPipeDriver.h
/// @date   12/04/2016
///

#ifndef __LinuxCANRINGOVERPIPEDRIVER_H__
#define __LinuxCANRINGOVERPIPEDRIVER_H__

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/ISettable.h"
#include "HJHAL/RingDriver.h"
#include "HJHAL/Extensions/LinuxFormattedPipeDriver.h"
#include "HJHAL/Extensions/LinuxCANOverPipeDriver.h"

// Defines
class TestCANRingOverPipeDriver;

// Types

namespace HamJet {
namespace Drivers
{
    /// Linux CAN driver for the ring bus using pipes
    ///
    /// The Linux version of this driver does not work well with CANBusEmulator due to timing and sequencing not being as
    /// tight as that on the hardware. We do not need to test the logic of the CANRingDriver in Linux, only that the simulated
    /// system as a whole works correctly in different Ring Bus states. Incorrect detection of breaks causes leaks in the driver
    /// which have undesirable consequences in a simulated system.
    ///
    /// Therefore the temporary solution is for the LinuxCANRingOverPipeDriver to never be broken.
    /// In future when the simulated system needs to be tested we will need a CANRingEmulator which will serve the two pipes this
    /// driver connects to and connect to another Bus CAN Pipe. It will ensure that the timing and sequence work with the logic in this
    /// driver. Sections that have been commented out to ensure that the driver will never detect a broken ring have been commented with
    /// PENDING: CANRingEmulator, see LinuxCANRingOverPipeDriver.h
    ///
    class CANRingOverPipeDriver : public CANOverPipeDriver, public RingDriver
    {
    public:

        /// CANRingOverPipeDriver Constructor
        ///
        /// @param  ppipe1Name  Name of pipe to use as a transport for the CAN frames on end 1 of the ring
        /// @param  ppipe2Name  Name of pipe to use as a transport for the CAN frames on end 2 of the ring
        /// @param  prxEvent    Event used to signal that CAN frames are available to be fetched
        /// @param  ptxEvent    Event used to signal that there is capacity to send more CAN frames - may be 'nullptr'
        /// @param  pup1Event   Event used to signal that the CAN pipe1 is connected and up and running - may be 'nullptr'
        /// @param  pup2Event   Event used to signal that the CAN pipe2 is connected and up and running - may be 'nullptr'
        ///
        CANRingOverPipeDriver( const char* ppipe1Name, 
            const char* ppipe2Name,
            HamJet::RTE::Blocking::ISettable* prxEvent, 
            HamJet::RTE::Blocking::ISettable* ptxEvent,
            HamJet::RTE::Blocking::ISettable* pup1Event,
            HamJet::RTE::Blocking::ISettable* pup2Event );

        virtual ~CANRingOverPipeDriver();

        /// @see    CANDriver::Send()
        virtual bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see    CANDriver::Fetch()
        virtual bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see    CANDriver::HasDataToFetch()
        virtual bool HasFramesToFetch() override;

        /// @see    CANDriver::DumpCounters()
        virtual void DumpCounters() override;

        /// @see    DataHandler::Dispatch()
        virtual bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

    protected:
        FormattedPipeDriver<HamJet::Protocols::IPCProtocol::CANMessage>* _ppipeDriver1;
        FormattedPipeDriver<HamJet::Protocols::IPCProtocol::CANMessage>* _ppipeDriver2;

    private:
        // PENDING: This needs to be tuned to ensure CANMessages aren't dropped
        static const uint8_t _pipeDriverQueueCapacity = 50;

        // Queue for incoming messages - needs to be thread safe.
        HamJet::RTE::Collections::MinQueue<HamJet::Protocols::IPCProtocol::CANMessage, _pipeDriverQueueCapacity> _items;

        enum class MessageType : bool
        {
            NewMessage = false,
            DuplicateMessage = true
        };

        // Stuff for figuring out ring status
        MessageType _lastMsgType;
        uint32_t _txTimeStamp;
        uint32_t _txIdentifier;

        bool _txd;

        HamJet::RTE::Blocking::ISettable* _prxEvent;
        HamJet::RTE::Comms::Pipe* _plastPipe;

        /// True to turn debug messages on
        const bool Trace = false;

        // Let unit tests see our privates
        friend class ::TestCANRingOverPipeDriver;


    };

    // Global data

    // Macros

    // Functions

} // namespace Drivers
} // namespace HamJet

#endif // __LinuxCANRINGOVERPIPEDRIVER_H__
