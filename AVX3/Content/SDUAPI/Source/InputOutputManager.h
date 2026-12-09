/// A static class that controls (for now, only some of) the I/O Functions of the SDU API.
/// This includes for now only a single Digital In channel.
/// The behaviour of this class is only activated if the API is set up to provide a VesselIOExpander,
/// and NOT if the API is set up as an AutopilotInterface, because the Digital In channel it uses
/// clashes with the Autopilot implementation.
///

#pragma once

#include <stdint.h>
#include "BurstOnChangeSender.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "AVX3Protocol/Protocol.h"

namespace AVX3
{
    class InputOutputManager
    {
    public:
        /// Update the inputs every 50ms.
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void Tick();
        static const uint32_t TickPeriod = 50;

    private:
        static BurstOnChangeSender _digitalInputSender;
        static HamJet::RTE::Utilities::ChangeDetector<HamJet::Protocols::AVX3Protocol::VesselExtendedDigitalInput> _digitalInput;
    };
}