/// Class providing access to population data for the xJUmain device.
/// The data is read from the xJUmainEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/xJUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class xJUmainPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If accessed before Init() default values are returned.
        /// Joystick Axis R
        static HamJet::RTE::Patterns::SmartType<bool, false> AxisRFitted;
        static HamJet::RTE::Patterns::SmartType<bool, false> AxisRSPIFitted;
        /// Joystick Axis X
        static HamJet::RTE::Patterns::SmartType<bool, false> AxisXFitted;
        static HamJet::RTE::Patterns::SmartType<bool, false> AxisXSPIFitted;
        /// Joystick Axis Y
        static HamJet::RTE::Patterns::SmartType<bool, false> AxisYFitted;
        static HamJet::RTE::Patterns::SmartType<bool, false> AxisYSPIFitted;

        /// Does the device have BTN Virtual Anchor Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTNVAFitted;
        /// Does the device have BTN Station Keeping Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTNSKFitted;
        /// Does the device have BTN Take Control Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTNTCFitted;
        /// Does the device have the dead-man switch Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> DMSWFitted;
        /// Does the device have the beeper Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BEEPFitted;

        /// MON48V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT,
                                                HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRHigh;
        /// MON48V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT,
                                                HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRLow;
        /// MON5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT,
                                                HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;
        /// MON5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT,
                                                HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;
        /// BUF5VC High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT,
                                                HamJet::Types::HJTypes::ResistanceHigh::Error> BUF5VCRHigh;
        /// BUF5VC Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT,
                                                HamJet::Types::HJTypes::ResistanceHigh::Error> BUF5VCRLow;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        xJUmainPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::xJUmainEnvironmentHardwareTable* _pxJUmainEnvironmentHardwareTable;

    };

}
}
}