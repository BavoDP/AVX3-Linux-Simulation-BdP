/// Class providing access to population data for the BIUmain device.
/// The data is read from the BIUmainEnvironmentHardwareTable
///
/// @file   BIUmainPopulation.h
/// @date   05/08/2016
///

#ifndef __BIUMAINPOPULATION__
#define __BIUMAINPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/BIUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class BIUmainPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If accessed before Init() default values are returned.

        /// MON48V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRHigh;
        /// MON48V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRLow;
        /// MON5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;
        /// MON5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;
        /// MON5VEXT High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VEXTRHigh;
        /// MON5VEXT Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VEXTRLow;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        BIUmainPopulation() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();
        static void UpdateExtendedFrom1v2();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::BIUmainEnvironmentHardwareTable* _pbiumainEnvironmentHardwareTable;

    };// class BIUmainPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __BIUMAINPOPULATION__
