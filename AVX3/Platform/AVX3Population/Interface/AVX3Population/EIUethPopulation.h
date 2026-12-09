/// Class providing access to population data for the EIUeth device.
/// The data is read from the EIUethEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/EIUethEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class EIUethPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If accessed before Init() default values are returned.

        /// MON5VE High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::NotFitted> MON5VERHigh;
        /// MON5VE Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::NotFitted> MON5VERLow;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        EIUethPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::EIUethEnvironmentHardwareTable* _peiuethEnvironmentHardwareTable;

    };

}
}
}
