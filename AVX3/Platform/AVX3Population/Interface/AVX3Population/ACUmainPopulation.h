/// Class providing access to population data for the ACUmain device.
/// The data is read from the ACUmainEnvironmentHardwareTable
///
/// @file   ACUmainPopulation.h
/// @date   08/01/2018
///

#ifndef __ACUMAINPOPULATION__
#define __ACUMAINPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/ACUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class ACUmainPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If called before Init() has been called, will return
        /// error values

        /// MON48V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRHigh;
        /// MON48V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRLow;
        /// MON5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;
        /// MON5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        ACUmainPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::ACUmainEnvironmentHardwareTable* _pacumainEnvironmentHardwareTable;

    };// class ACUmainPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __ACUMAINPOPULATION__
