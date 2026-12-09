/// Class providing access to population data for the ACUac device.
/// The data is read from the ACUacEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/ACUacEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class ACUacPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If accessed before Init() default values are returned.

        /// MON48VC High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VCRHigh;
        /// MON48VC Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VCRLow;

        /// MON5VC High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VCRHigh;
        /// MON5VC Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VCRLow;

        // IMPORTANT: MON5VM Default values are targeted to units without extended tables
        /// MON5VM High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::NotFitted> MON5VMRHigh;
        /// MON5VM Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::NotFitted> MON5VMRLow;

        /// MONNMEA2K12VN2 Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> MONNMEA2K12VN2RShunt;

        /// MONNMEA2K12VN High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONNMEA2K12VNRHigh;
        /// MONNMEA2K12VN Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONNMEA2K12VNRLow;

        /// MONNMEA2K5VN High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONNMEA2K5VNRHigh;
        /// MONNMEA2K5VN Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONNMEA2K5VNRLow;
        /// MONNMEA2K5VN Input resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONNMEA2K5VNRInput;

        /// MONSER12VS2 Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> MONSER12VS2RShunt;

        /// MONSER12VS High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSER12VSRHigh;
        /// MONSER12VS Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSER12VSRLow;

        /// MONSER5VS High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSER5VSRHigh;
        /// MONSER5VS Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSER5VSRLow;
        /// MONSER5VS Input resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSER5VSRInput;

        /// Does the device have CHIMU fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> CHIMUFitted;

        /// Does the device have XSENS fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> XSENSFitted;

        /// Does the device have INVENSENSE1 Version1 fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> INVENSENSE1Version1Fitted;

        /// Does the device have INVENSENSE2 Version1 fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> INVENSENSE2Version1Fitted;

        /// Does the device have INVENSENSE1 Version2 fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> INVENSENSE1Version2Fitted;

        /// Does the device have INVENSENSE2 Version2 fitted?
        static HamJet::RTE::Patterns::SmartType<bool, false> INVENSENSE2Version2Fitted;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        ACUacPopulation() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();
        static void UpdateExtendedFrom1v2();
        static void UpdateExtendedFrom1v3();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::ACUacEnvironmentHardwareTable* _pacuacEnvironmentHardwareTable;

    };

}
}
}
