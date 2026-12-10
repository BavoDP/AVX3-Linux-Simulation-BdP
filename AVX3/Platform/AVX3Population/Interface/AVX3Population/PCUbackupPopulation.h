/// Class providing access to population data for the PCUbackup device.
/// The data is read from the PCUbackupEnvironmentHardwareTable
///
/// @file   PCUbackupPopulation.h
/// @date   03/10/2016
///

#ifndef __PCUBACKUPPOPULATION__
#define __PCUBACKUPPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUbackupEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
class PCUbackupPopulation
{
public:

    static void Init();

    // Status - is the population data OK?
    static ErrorNo Status;

    /// Accessors to the population data. If called before Init() has been called, will return
    /// error values

    /// MON5VBK High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VBKRHigh;

    /// MON5VBK Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VBKRLow;

    /// MON48VBK High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VBKRHigh;

    /// MON48VBK Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VBKRLow;

    /// BACKUPBUS48V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> BACKUPBUS48VRShunt;

private:

    // Private constructor as this is a static class
    PCUbackupPopulation() = delete;

    static void UpdateFrom1v0();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::PCUbackupEnvironmentHardwareTable* _ppcubackupEnvironmentHardwareTable;

};// class PCUbackupPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __PCUBACKUPPOPULATION__
