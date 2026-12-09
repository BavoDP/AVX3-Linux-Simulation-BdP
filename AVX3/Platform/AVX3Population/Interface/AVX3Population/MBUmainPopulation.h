/// Class providing access to population data for the MBUmain device.
/// The data is read from the MBUmainEnvironmentHardwareTable
///
/// @file   MBUmainPopulation.h
/// @date   11/05/2016
///

#ifndef __MBUMAINPOPULATION__
#define __MBUMAINPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/MBUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class MBUmainPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If accessed before Init() default values are returned.

        /// Does the device have BTN Virtual Anchor Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTNVAFitted;
        /// Does the device have BTN Station Keeping Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTNSKFitted;
        /// Does the device have BTN Take Control Fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> BTNTCFitted;

        /// MON48V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRHigh;
        /// MON48V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRLow;
        /// MON5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;
        /// MON5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;
        /// MON5V MouseBoat Base High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VMBRHigh;
        /// MON5V MouseBoat Base Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VMBRLow;
        /// MON5V MouseBoat Handle High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VMHRHigh;
        /// MON5V MouseBoat Handle Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VMHRLow;
        /// MON5V MouseBoat Sensors High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VMSRHigh;
        /// MON5V MouseBoat Sensors Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VMSRLow;


        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        MBUmainPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::MBUmainEnvironmentHardwareTable* _pmbumainEnvironmentHardwareTable;

    };// class MBUmainPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __MBUMAINPOPULATION__
