/// Class providing access to population data for the SDUmain device.
/// The data is read from the SDUmainEnvironmentHardwareTable
///
/// @file   SDUmainPopulation.h
/// @date   25/11/2016
///

#ifndef __SDUMAINPOPULATION__
#define __SDUMAINPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/SDUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class SDUmainPopulation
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
        /// MON5VS High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VSRHigh;
        /// MON5VS Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VSRLow;
        /// BEEP I RShunt Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT, HamJet::Types::HJTypes::ResistanceVeryLow::Error> BEEPIRShunt;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        SDUmainPopulation() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::SDUmainEnvironmentHardwareTable* _psdumainEnvironmentHardwareTable;

    };// class SDUmainPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __SDUMAINPOPULATION__
