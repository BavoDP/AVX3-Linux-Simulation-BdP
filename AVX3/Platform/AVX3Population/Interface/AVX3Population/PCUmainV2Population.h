/// Class providing access to population data for the PCUmain-v2 device.
/// The data is read from the PCUmainV2EnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/PCUmainV2EnvironmentHardwareTable.h"

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/SmartType.h"

// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
class PCUmainV2Population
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

    /// MON3V3TC High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3TCRHigh;

    /// MON3V3TC Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3TCRLow;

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

    /// MON5VG High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VGRHigh;

    /// MON5VG Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VGRLow;

    /// MON3V3G High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3GRHigh;

    /// MON3V3G Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3GRLow;

    /// JETBUSA48V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> JETBUSA48VRShunt;

    /// JETBUSA24V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSA24VRHigh;

    /// JETBUSA24V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSA24VRLow;

    /// JETBUSA5V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSA5VRHigh;

    /// JETBUSA5V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSA5VRLow;

    /// JETBUSB48V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> JETBUSB48VRShunt;

    /// JETBUSB24V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSB24VRHigh;

    /// JETBUSB24V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSB24VRLow;

    /// JETBUSB5V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSB5VRHigh;

    /// JETBUSB5V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JETBUSB5VRLow;

    /// VESSELBUS48V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> VESSELBUS48VRShunt;

    /// VESSELBUS24V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VESSELBUS24VRHigh;

    /// VESSELBUS24V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> VESSELBUS24VRLow;

    /// PWRINA24V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> PWRINA24VRShunt;

    /// PWRINA24VS4 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> PWRINA24VS4RHigh;

    /// PWRINA24VS4 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> PWRINA24VS4RLow;

    /// PWRINA3V8PWR High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> PWRINA3V8PWRRHigh;

    /// PWRINA3V8PWR Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> PWRINA3V8PWRRLow;

    /// PWRINB24V Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> PWRINB24VRShunt;

    /// PWRINB24VS4 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> PWRINB24VS4RHigh;

    /// PWRINB24VS4 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> PWRINB24VS4RLow;

    /// PWRINB3V8PWR High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> PWRINB3V8PWRRHigh;

    /// PWRINB3V8PWR Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> PWRINB3V8PWRRLow;

    /// GBDRIVE Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBDRIVERShunt;

    /// GBDRIVE3V8GI High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBDRIVE3V8GIRHigh;

    /// GBDRIVE3V8GI Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBDRIVE3V8GIRLow;

    /// GBNEUTRAL Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBNEUTRALRShunt;

    /// GBNEUTRAL3V8GI High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBNEUTRAL3V8GIRHigh;

    /// GBNEUTRAL3V8GI Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBNEUTRAL3V8GIRLow;

    /// GBBACKFLUSH Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBBACKFLUSHRShunt;

    /// GBBACKFLUSH3V8GI High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBBACKFLUSH3V8GIRHigh;

    /// GBBACKFLUSH3V8GI Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBBACKFLUSH3V8GIRLow;

    /// GBPOWER24VINT Shunt resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> GBPOWER24VINTRShunt;

    /// GBPOWER24VE High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBPOWER24VERHigh;

    /// GBPOWER24VE Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> GBPOWER24VERLow;

    /// TPMON14V7 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMON14V7RHigh;

    /// TPMON14V7 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMON14V7RLow;

    /// TPMONBREF High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONBREFRHigh;

    /// TPMONBREF Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TPMONBREFRLow;

    /// TSMON14V7 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMON14V7RHigh;

    /// TSMON14V7 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMON14V7RLow;

    /// TSMONBREF High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONBREFRHigh;

    /// TSMONBREF Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> TSMONBREFRLow;

    /// Is the Bias Potentiometer Inverted?
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Discrete, HamJet::Types::HJTypes::Discrete::Error> BiasPotInversion;
    /// Total resistance in "wiper" of Bias Digital Pot (R271_A/B + Rw of AD5141 in schematic 117027B0)
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Resistance::BaseT, HamJet::Types::HJTypes::Resistance::Error> BiasPotWiperR;

    /// Current Throttle Monitoring Shunt resistor value (R131_A/B in schematic 117027E0)
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT, 10000> ThrottleMonitorRShunt;

private:

    // Private constructor as this is a static class
    PCUmainV2Population() = delete;

    static void UpdateFrom1v0();
    static void UpdateExtendedFrom1v1();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::PCUmainV2EnvironmentHardwareTable* _ppcumainEnvironmentHardwareTable;

};

}
}
}

