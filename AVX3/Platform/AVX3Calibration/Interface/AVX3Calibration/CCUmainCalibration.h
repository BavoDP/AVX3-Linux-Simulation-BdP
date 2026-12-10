/// Class providing access to calibration data for the CCU main device.
/// The data is read from the CCUmainEnvironmentHardwareTable
///

#pragma once

// Includes
#include <stdint.h>

// PENDING:(WLF:) MAKE THIS CODE-GEN'ED!!!
#include "AVX3MemoryStructures/CCUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
class CCUmainCalibration
{
public:

    static void Init();

    /// Accessors to the calibration data. If accessed before Init() default values are returned.

    /// Reference voltage for internal ADCs
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                            HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

    /// 'ON' Threshold voltages for TTL-based Switch Absolute Sensors ( Threshold < V = ON)
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
        HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 2.4 )> TTLSwitchOnThreshold;
    /// 'OFF' Threshold voltages for TTL-based Switch Absolute Sensors ( V < Threshold = OFF)
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
        HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 2.4 )> TTLSwitchOffThreshold;

    /// SNS Voltage to Resistance transfer function parameters.
    /// The transfer is assumed to be of the form
    ///   Resistance = M * Voltage + C
    ///   See "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2020-04 CCU\Work\Sensor Calibration\HW Tables And Sensor Transfer Functions.xlsx"
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT,
        HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Gain>( 6.4903 )> SNSVoltageToResistanceCoefficientM;
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT,
        HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::ResistanceVeryLow>( 3.7592 )> SNSVoltageToResistanceCoefficientC;
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Discrete,
        HamJet::Types::HJTypes::Discrete::Error> SNSVoltageToResistanceCoefficientCIsPositive;

    /// 'OFF' Threshold voltages for Simple (Open/Closed) Switch Absolute Sensors
    /// ( V < Threshold = OFF, V >= Threshold = On )
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
        HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 0.100 )> SimpleSwitchOffThreshold;

    /// SNS4TO20MA Unplugged thresholds. May legitimately be NotFitted
    /// V <= SNSUnpluggedThresholdLow: Unplugged
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
        HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 0.12 )> SNSUnpluggedThresholdLow;
    /// V >= SNSUnpluggedThresholdHigh: Unplugged
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::NotFitted> SNSUnpluggedThresholdHigh;

    /// SNSRES Unplugged thresholds. May legitimately be NotFitted
    /// V <= PT100UnpluggedThresholdLow: Unplugged
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::NotFitted> PT100UnpluggedThresholdLow;
    /// V >= PT100UnpluggedThresholdHigh: Unplugged
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
        HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.29 )> PT100UnpluggedThresholdHigh;

    /// Reference voltage for Bias potentiometer
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> BiasVREF;

    /// Reference voltage for Throttle Actuator
    static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> ThrottleActuatorVREF;


    // Status - is the calibration data OK?
    static ErrorNo Status;

private:

    // Private constructor as this is a static class
    CCUmainCalibration() = delete;

    static void UpdateFrom1v0();
    static void UpdateExtendedFrom1v1();

    static void LockInterface();

    // Pointer to the underlying data structure
    static const HamJet::Structures::AVX3MemoryStructures::CCUmainEnvironmentHardwareTable* _phardwareTable;

};

}
}
}
// namespace HamJet::Characteristics::Calibration
