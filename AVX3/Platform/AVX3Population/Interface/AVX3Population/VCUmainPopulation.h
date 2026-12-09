/// Class providing access to population data for the VCUmain device.
/// The data is read from the VCUmainEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/VCUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class VCUmainPopulation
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

        /// MONSTN48V Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> MONSTN48VRShunt;

        /// MONSTN5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSTN5VRHigh;
        /// MONSTN5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSTN5VRLow;
        /// MONSTN5V Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> MONSTN5VRShunt;
        /// MONSTN5V Input resistor value
        /// PENDING: This is always set to the working default value and is not actually backed by anything in the HWTable.
        /// We hope to resolve this technical debt before we actually need it.
        /// See http://hamctl/trac/ticket/6686
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSTN5VRInput;

        /// MONEXT48V Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> MONEXT48VRShunt;

        /// Does the device have INVENSENSE Version1 fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> INVENSENSEVersion1Fitted;

        /// Does the device have INVENSENSE Version2 fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> INVENSENSEVersion2Fitted;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        VCUmainPopulation() = delete;

        static void UpdateFrom1v0();

        static void UpdateExtendedFrom1v1();

        static void Default1v1Extensions();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::VCUmainEnvironmentHardwareTable* _pvcumainEnvironmentHardwareTable;

    };

}
}
}
