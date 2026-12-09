/// Class providing access to population data for the PCUbackup-v2 device.
/// The data is read from the PCUbackupV2EnvironmentHardwareTable
///
/// @file   PCUbackupV2Population.h
/// @date   11/12/2018
///

#ifndef __PCUBACKUPV2POPULATION__
#define __PCUBACKUPV2POPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUbackupV2EnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
class PCUbackupV2Population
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

    /// MON5VIA High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VIARHigh;

    /// MON5VIA Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VIARLow;

    /// MON5VIB High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VIBRHigh;

    /// MON5VIB Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VIBRLow;

    /// BACKUPBUS48V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> BACKUPBUS48VRShunt;

    /// BACKUPBUS5VBKI High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> BACKUPBUS5VBKIRHigh;

    /// BACKUPBUS5VBKI Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> BACKUPBUS5VBKIRLow;

private:

    // Private constructor as this is a static class
    PCUbackupV2Population() = delete;

    static void UpdateFrom1v0();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::PCUbackupV2EnvironmentHardwareTable* _ppcubackupEnvironmentHardwareTable;

};// class PCUbackupV2Population

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __PCUBACKUPV2POPULATION__
