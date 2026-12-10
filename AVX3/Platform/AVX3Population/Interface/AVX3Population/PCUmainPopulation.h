/// Class providing access to population data for the PCUmain device.
/// The data is read from the PCUmainEnvironmentHardwareTable
///
/// @file   PCUmainPopulation.h
/// @date   03/10/2016
///

#ifndef __PCUMAINPOPULATION__
#define __PCUMAINPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUmainEnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
class PCUmainPopulation
{
public:

    static void Init();

    // Status - is the population data OK?
    static ErrorNo Status;

    /// Accessors to the population data. If called before Init() has been called, will return
    /// error values

    /// MON5V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;

    /// MON5V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;

    /// MON5VS High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VSRHigh;

    /// MON5VS Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VSRLow;

    /// MON5VIA High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VIARHigh;

    /// MON5VIA Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VIARLow;

    /// MON5VIB High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VIBRHigh;

    /// MON5VIB Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VIBRLow;

    /// MON5VM High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VMRHigh;

    /// MON5VM Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VMRLow;

    /// MON3V3M High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3MRHigh;

    /// MON3V3M Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3MRLow;

    /// JETBUSA48V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> JETBUSA48VRShunt;

    /// JETBUSA24V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSA24VRHigh;

    /// JETBUSA24V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSA24VRLow;

    /// JETBUSA24V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> JETBUSA24VRShunt;

    /// JETBUSA24V Input resistor value
    // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSA24VRInput;

    /// JETBUSB48V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> JETBUSB48VRShunt;

    /// JETBUSB24V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSB24VRHigh;

    /// JETBUSB24V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSB24VRLow;

    /// JETBUSB24V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> JETBUSB24VRShunt;

    /// JETBUSB24V Input resistor value
    // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSB24VRInput;

    /// VESSELBUS48V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> VESSELBUS48VRShunt;

    /// VESSELBUS24V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VESSELBUS24VRHigh;

    /// VESSELBUS24V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VESSELBUS24VRLow;

    /// VESSELBUS24V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> VESSELBUS24VRShunt;

    /// VESSELBUS24V Input resistor value
    // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VESSELBUS24VRInput;

    /// PWRINA24V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> PWRINA24VRShunt;

    /// PWRINB24V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> PWRINB24VRShunt;

    /// GBDRIVE Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBDRIVERShunt;

    /// GBNEUTRAL Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBNEUTRALRShunt;

    /// GBBACKFLUSH Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBBACKFLUSHRShunt;

    /// GBPOWER24VINT Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBPOWER24VINTRShunt;

    /// GBPOWER24VE High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBPOWER24VERHigh;

    /// GBPOWER24VE Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBPOWER24VERLow;

    /// GBPOWER24VE Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBPOWER24VERShunt;

    /// GBPOWER24VE Input resistor value
    // IMPORTANT: Value is targeted to 1st production units shipped without extended tables
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBPOWER24VERInput;

    /// TPMONREF High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONREFRHigh;

    /// TPMONREF Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONREFRLow;

    /// TPMONIOUTDRV High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONIOUTDRVRHigh;

    /// TPMONIOUTDRV Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONIOUTDRVRLow;

    /// TPMONVOUTDRV High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONVOUTDRVRHigh;

    /// TPMONVOUTDRV Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONVOUTDRVRLow;

    /// TPMON3V4 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMON3V4RHigh;

    /// TPMON3V4 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMON3V4RLow;

    /// TPMON4V5 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMON4V5RHigh;

    /// TPMON4V5 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMON4V5RLow;

    /// TPMON14V7 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMON14V7RHigh;

    /// TPMON14V7 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMON14V7RLow;

    /// TPMONBIAS High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONBIASRHigh;

    /// TPMONBIAS Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONBIASRLow;

    /// TPMONBREF High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONBREFRHigh;

    /// TPMONBREF Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONBREFRLow;

    /// Throttle P Bias Output Digital Pot resistance value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPBIASDIGITALPOTR;

    /// TSMONREF High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONREFRHigh;

    /// TSMONREF Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONREFRLow;

    /// TSMONIOUTDRV High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONIOUTDRVRHigh;

    /// TSMONIOUTDRV Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONIOUTDRVRLow;

    /// TSMONVOUTDRV High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONVOUTDRVRHigh;

    /// TSMONVOUTDRV Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONVOUTDRVRLow;

    /// TSMON3V4 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMON3V4RHigh;

    /// TSMON3V4 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMON3V4RLow;

    /// TSMON4V5 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMON4V5RHigh;

    /// TSMON4V5 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMON4V5RLow;

    /// TSMON14V7 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMON14V7RHigh;

    /// TSMON14V7 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMON14V7RLow;

    /// TSMONBIAS High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONBIASRHigh;

    /// TSMONBIAS Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONBIASRLow;

    /// TSMONBREF High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONBREFRHigh;

    /// TSMONBREF Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONBREFRLow;

    /// Throttle S Bias Output Digital Pot resistance value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSBIASDIGITALPOTR;

    // IMPORTANT: Default values are targeted to production units shipped without extended tables
    /// Is the Bias Potentiometer Inverted?
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Discrete, HamJet::Types::HJTypes::Discrete::On> BiasPotInversion;
    /// Total resistance in "wiper" of Bias Digital Pot (R155_A/B + Rw of AD5141 in schematic 117020B)
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Resistance::BaseT, 1055> BiasPotWiperR;

private:

    // Private constructor as this is a static class
    PCUmainPopulation() = delete;

    static void UpdateFrom1v0();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::PCUmainEnvironmentHardwareTable* _ppcumainEnvironmentHardwareTable;

};// class PCUmainPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __PCUMAINPOPULATION__
