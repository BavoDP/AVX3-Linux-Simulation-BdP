/// Class providing access to population data for the NTUmain device.
/// The data is read from the NTUmainEnvironmentHardwareTable
///
/// @file   NTUmainPopulation.h
/// @date   05/08/2016
///

#ifndef __NTUMAINPOPULATION__
#define __NTUMAINPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/NTUmainEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class NTUmainPopulation
    {
    public:

        static void Init();

        // Status - is the population data OK?
        static ErrorNo Status;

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

        /// MONSTNIN48V Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> MONSTNIN48VRShunt;

        /// MONSTNOUT48V Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> MONSTNOUT48VRShunt;

        /// MONSTNOUT5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSTNOUT5VRHigh;

        /// MONSTNOUT5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSTNOUT5VRLow;

        /// MONSTNOUT5V Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> MONSTNOUT5VRShunt;

        /// MONSTNOUT5V Input resistor value
        // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSTNOUT5VRInput;

    private:

        // Private constructor as this is a static class
        NTUmainPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::NTUmainEnvironmentHardwareTable* _pntumainEnvironmentHardwareTable;

    };// class NTUmainPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __NTUMAINPOPULATION__
