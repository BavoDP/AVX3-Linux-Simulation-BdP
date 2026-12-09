/// Class providing access to population data for the GPIUmain device.
/// The data is read from the GPIUmainEnvironmentHardwareTable.
///
#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/GPIUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"
#include "HJTypes/Types.h"


// Types

namespace HamJet::Characteristics::Population
{
    class GPIUmainPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If called before Init() has been called, will return
        /// error values

        /// MON_48V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRHigh;
        /// MON_48V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRLow;
        /// MON_5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;
        /// MON_5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;
        /// MON_3V3_M High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3MRHigh;
        /// MON_3V3_M Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3MRLow;

        /// AIO I_MON_14V7 High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> AIOMON14V7RHigh;
        /// AIO I_MON_14V7 Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> AIOMON14V7RLow;

        /// AIN1 Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT, HamJet::Types::HJTypes::ResistanceVeryLow::Error> AIN1RShunt;
        /// AIN2 Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT, HamJet::Types::HJTypes::ResistanceVeryLow::Error> AIN2RShunt;

        /// AIO Current Output Monitoring Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT, HamJet::Types::HJTypes::ResistanceVeryLow::Error> AIOMonitorRShunt;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        GPIUmainPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::GPIUmainEnvironmentHardwareTable* _ptableData;

    };

}
// namespace HamJet::Characteristics::Population
