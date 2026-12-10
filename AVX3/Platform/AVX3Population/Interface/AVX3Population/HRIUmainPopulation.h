/// Class providing access to population data for the HRIUmain device.
/// The data is read from the HRIUmainEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/HRIUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class HRIUmainPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If accessed before Init() default values are returned.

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
        /// MONVOUT High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT,
                                                HamJet::Types::HJTypes::ResistanceHigh::Error> MONVOUTRHigh;
        /// MONVOUT Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT,
                                                HamJet::Types::HJTypes::ResistanceHigh::Error> MONVOUTRLow;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        HRIUmainPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::HRIUmainEnvironmentHardwareTable* _phriumainEnvironmentHardwareTable;

    };

}
}
}
