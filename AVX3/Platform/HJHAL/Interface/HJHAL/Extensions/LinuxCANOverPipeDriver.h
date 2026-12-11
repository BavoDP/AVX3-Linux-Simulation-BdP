///
/// Provides encoding and decoding between CAN and Named Pipes.
///
#pragma once

// Includes
#include <stdint.h>
#include <thread>

#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Collections/List.h"

#include "HamRTime/Extensions/Blocking/LinuxReactor.h"

#include "HJHAL/CANDriver.h"
#include "HJHAL/Extensions/LinuxFormattedPipeDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{

    /// Provides encoding and decoding between CAN and Named Pipes.
    ///
    class CANOverPipeDriver : public CANDriver, public HamJet::RTE::Comms::DataHandler
    {
    public:
        /// CANOverPipeDriver Constructor
        ///
        /// @param  ppipeName   Name of pipe to use as a transport for the CAN frames
        /// @param  prxEvent    Event used to signal that CAN frames are available to be fetched
        /// @param  ptxEvent    Event used to signal that there is capacity to send more CAN frames - may be 'nullptr'
        /// @param  pupEvent    Event used to signal that the CAN is connected and up and running - may be 'nullptr'
        ///
        CANOverPipeDriver( const char* ppipeName,
            HamJet::RTE::Blocking::ISettable* prxEvent,
            HamJet::RTE::Blocking::ISettable* ptxEvent,
            HamJet::RTE::Blocking::ISettable* pupEvent );

        /// CANOverPipeDriver Constructor without pipe initialisation
        /// Used in extenstions based on this driver that will initialise
        /// pipes and the reactor themselves.
        ///
        /// @param  ptxEvent    Event used to signal that there is capacity to send more CAN frames - may be 'nullptr'
        CANOverPipeDriver(HamJet::RTE::Blocking::ISettable* ptxEvent);

        virtual ~CANOverPipeDriver();

        /// @see    CANDriver::Send()
        bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see    CANDriver::Fetch()
        bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

        /// @see    CANDriver::HasDataToFetch()
        bool HasFramesToFetch() override;

        /// @see    CANDriver::DumpCounters()
        void DumpCounters() override;

        /// @see    CANDriver::ApplyFilter()
        void ApplyFilter( CANFrameFilter filter ) override;

        /// @see    DataHandler::Dispatch()
        bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

        /// Called when the pipe is connected
        /// No need to do anything
        ///
        /// @see DataHandler::Connected
        ///
        void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override {}

    protected:

        /// Read size bytes into pinto from PipeDriver
        void CANMessageToFrame(HamJet::Protocols::BaseProtocol::CANFrame& to,
            const HamJet::Protocols::IPCProtocol::CANMessage& from);

        void StartReactor();

        FormattedPipeDriver<HamJet::Protocols::IPCProtocol::CANMessage>* _ppipeDriver;
        HamJet::RTE::Blocking::Reactor * _preactor;

    private:
        /// Filter implementation that determines whether the identifier matches
        /// the filter or not.
        ///
        /// @param  identifier  CAN frame identifier
        ///
        /// @return Returns true if the identifier matches a filter, false otherwise.
        ///
        bool FilterIdentifier(uint32_t identifier);

        // Size of 28 chosen to match the number of filters the STM32F3xx and STM32F4xx have.
        static const uint32_t FilterListLength = 28;
        HamJet::RTE::Collections::FixedSizeList<CANFrameFilter, FilterListLength> _filters;

        std::thread _reactorThread;
        bool _notConnected;
    };

}
}
