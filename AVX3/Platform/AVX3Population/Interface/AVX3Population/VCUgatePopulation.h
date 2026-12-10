/// Class providing access to population data for the VCUgate device.
/// The data is read from the VCUgateEnvironmentHardwareTable
///
/// @file   VCUgatePopulation.h
/// @date   03/10/2016
///

#ifndef __VCUGATEPOPULATION__
#define __VCUGATEPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/VCUgateEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class VCUgatePopulation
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


    private:

        // Private constructor as this is a static class
        VCUgatePopulation() = delete;

        static void UpdateFrom1v0();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::VCUgateEnvironmentHardwareTable* _pvcugateEnvironmentHardwareTable;

    };// class VCUgatePopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __VCUGATEPOPULATION__
