/// Class providing access to population data for the SDUapi device.
/// The data is read from the SDUapiEnvironmentHardwareTable
///
/// @file   SDUapiPopulation.h
/// @date   25/11/2016
///

#ifndef __SDUAPIPOPULATION__
#define __SDUAPIPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/SDUapiEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class SDUapiPopulation
    {
    public:

        static void Init();

        // Status - is the population data OK?
        static ErrorNo Status;

        /// Accessors to the population data. If called before Init() has been called, will return
        /// error values

        /// MON48VC High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VCRHigh;

        /// MON48VC Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VCRLow;

        /// MON5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VCRHigh;

        /// MON5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VCRLow;

        /// MONp15VI High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONp15VIRHigh;

        /// MONp15VI Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONp15VIRLow;

        /// MONp15VI Gain
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> MONp15VIGain;

        /// MONm15VI High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONm15VIRHigh;

        /// MONm15VI Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONm15VIRLow;

        /// MONm15VI Gain
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> MONm15VIGain;

        /// VINA High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VINARHigh;

        /// VINA Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VINARLow;

        /// VINA Gain
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> VINAGain;

        /// VINB High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VINBRHigh;

        /// VINB Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VINBRLow;

        /// VINB Gain
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> VINBGain;

        /// MON3V3I High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3IRHigh;

        /// MON3V3I Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3IRLow;

        /// MON3V3I Gain
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> MON3V3IGain;

    private:

        // Private constructor as this is a static class
        SDUapiPopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::SDUapiEnvironmentHardwareTable* _psduapiEnvironmentHardwareTable;

    };// class SDUapiPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __SDUAPIPOPULATION__
