/// Class providing access to population data for the CIUmain device.
/// The data is read from the CIUmainEnvironmentHardwareTable
///
/// @file   CIUmainPopulation.h
/// @date   23/06/2016
///

#ifndef __CIUMAINPOPULATION__
#define __CIUMAINPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/CIUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class CIUmainPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If accessed before Init() default values are returned.

        /// Does the device have MLX1 fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> MLX1Fitted;
        /// Does the device have MLX2 fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> MLX2Fitted;

        /// Does the device have BTN1 Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTN1Fitted;
        /// Does the device have BTN2 Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTN2Fitted;
        /// Does the device have BTN3 Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTN3Fitted;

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

        /// Is the LED Driver fitted to this unit?
        static HamJet::RTE::Patterns::SmartType<bool, false> LEDDriverFitted;

        /// Is a Mux fitted to this unit?
        static HamJet::RTE::Patterns::SmartType<bool, false> MuxFitted;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        CIUmainPopulation() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::CIUmainEnvironmentHardwareTable* _pciumainEnvironmentHardwareTable;

    };// class CIUmainPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __CIUMAINPOPULATION__
