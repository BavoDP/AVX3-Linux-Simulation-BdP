/// Class providing access to population data for the XIUxi device.
/// The data is read from the XIUxiEnvironmentHardwareTable
///
/// @file   XIUxiPopulation.h
/// @date   03/10/2016
///

#ifndef __XIUXIPOPULATION__
#define __XIUXIPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/XIUxiEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class XIUxiPopulation
    {
    public:

        static void Init();

        // Status - is the population data OK?
        static ErrorNo Status;

        /// Accessors to the population data. If called before Init() has been called, will return
        /// error values

        /// MON5VAB High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VABRHigh;

        /// MON5VAB Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VABRLow;

        /// MON5VX High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VXRHigh;

        /// MON5VX Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VXRLow;

        /// ILLUMINATIONREF Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> ILLUMINATIONREFRShunt;

        /// ILLUMINATIONAIN Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> ILLUMINATIONAINRShunt;

        /// ILLUMINATIONAIN High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> ILLUMINATIONAINRHigh;

        /// ILLUMINATIONAIN Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> ILLUMINATIONAINRLow;


        /// ILLUMINATIONAIN Input resistor value
        // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> ILLUMINATIONAINRInput;


    private:

        // Private constructor as this is a static class
        XIUxiPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::XIUxiEnvironmentHardwareTable* _pxiuxiEnvironmentHardwareTable;

    };// class XIUxiPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __XIUXIPOPULATION__
