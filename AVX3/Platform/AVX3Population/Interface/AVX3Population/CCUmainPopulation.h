/// Class providing access to population data for the CCUmain device.
/// The data is read from the CCUmainEnvironmentHardwareTable.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/CCUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
class CCUmainPopulation
{
public:

    static void Init();

    /// Accessors to the population data. If accessed before Init() default values are returned.

    /// MON24V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON24VRHigh;
    /// MON24V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON24VRLow;

    /// MON5V High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;
    /// MON5V Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;

    /// MON13V2J High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON13V2JRHigh;
    /// MON13V2J Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON13V2JRLow;

    /// MON5VJ High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VJRHigh;
    /// MON5VJ Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VJRLow;

    /// MON3V3EG High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3EGRHigh;
    /// MON3V3EG Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3EGRLow;

    /// MON3V3J High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3JRHigh;
    /// MON3V3J Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON3V3JRLow;

    /// MONPOSPWR High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONPOSPWRRHigh;
    /// MONPOSPWR Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONPOSPWRRLow;
    /// STR High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> STRRHigh;
    /// STR Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> STRRLow;
    /// REV High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> REVRHigh;
    /// REV Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> REVRLow;

    /// SNS4TO20MA High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, 0> SNS4TO20MARHigh;
    /// SNS4TO20MA Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Maximum> SNS4TO20MARLow;
    /// SNS4TO20MA Sense resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT, HamJet::Types::HJTypes::ResistanceVeryLow::Error> SNS4TO20MARSense;

    /// SNS High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> SNSRHigh;
    /// SNS Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> SNSRLow;
    /// SNSPWRMON High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> SNSPWRMONRHigh;
    /// SNSPWRMON Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> SNSPWRMONRLow;
    /// SNSPT100 High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> SNSPT100RHigh;
    /// SNSPT100 Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> SNSPT100RLow;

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

    /// Is the Bias Potentiometer Inverted?
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Discrete, HamJet::Types::HJTypes::Discrete::Error> BiasPotInversion;
    /// Bias reference High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Resistance::BaseT, HamJet::Types::HJTypes::Resistance::Error> BiasRefRHigh;
    /// Total resistance of Bias Digital Pot
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Resistance::BaseT, HamJet::Types::HJTypes::Resistance::Error> BiasPotR;

    /// Current Throttle Monitoring Shunt resistor value (R131_A/B in schematic 117027E0)
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT, 10000> ThrottleMonitorRShunt;

    /// MON9VSTR High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON9VSTRRHigh;
    /// MON9VSTR Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON9VSTRRLow;
    /// MON9VREV High resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON9VREVRHigh;
    /// MON9VREV Low resistor value
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON9VREVRLow;

    // ===== Extension 1.1 =====
    /// Digital Pot Value to select Throttle Output in Voltage-driven Mode (Zero - Wiper is at point B : Max - Wiper is at point A)
    /// NOTE that default is set for CCUs already built, and is: Zero
    static HamJet::RTE::Patterns::SmartType<uint16_t, 0u> ThrottleActuatorVoltageModePotValue;
    /// Digital Pot Value to select Throttle Output in Current-driven Mode (Zero - Wiper is at point B : Max - Wiper is at point A)
    /// NOTE that default is set for CCUs already built, and is: FSD
    static HamJet::RTE::Patterns::SmartType<uint16_t, 65535u> ThrottleActuatorCurrentModePotValue;
    /// Maximum of Voltage range when Voltage Output Mode is selected (0V minimum is assumed)
    /// NOTE that default is set for CCUs already built, and is: 10.0 V
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, 10000u> ThrottleVoltageModeMax;
    /// Minimum of Current range when Current Output Mode is selected
    /// NOTE that default is set for CCUs already built, and is: 0.000 A
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::CurrentUltraLow::BaseT, 0u> ThrottleCurrentModeMin;
    /// Maximum of Current range when Current Output Mode is selected
    /// NOTE that default is set for CCUs already built, and is: 0.024 A
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::CurrentUltraLow::BaseT, 24000u> ThrottleCurrentModeMax;

    // Status - is the Population data OK?
    static ErrorNo Status;

private:

    // Private constructor as this is a static class
    CCUmainPopulation() = delete;

    static void UpdateFrom1v0();
    static void UpdateExtendedFrom1v1();


    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::CCUmainEnvironmentHardwareTable* _phardwareTable;

};

}
}
}
// namespace HamJet::Characteristics::Population
