/// Class providing access to calibration data for the JCUmain device.
/// The data is read from the JCUmainEnvironmentHardwareTable
///
/// @file   JCUmainCalibration.h
/// @date   01/12/2016
///

#ifndef __JCUMAINCALIBRATION__
#define __JCUMAINCALIBRATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/JCUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJDataUtilities/Convert.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Calibration
{
    class JCUmainCalibration
    {
    public:

        static void Init();

        /// Accessors to the calibration data. If accessed before Init() default values are returned.

        /// Reference voltage for internal ADCs
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::Error> InternalADCVREF;

        // IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
        //
        // For JCU 117022A Schematic "117022A_AVX3_JCU_SensorsJHPU.SchDoc"
        //  - Off (OPEN - Oil OK) = 1.96V
        //  - On (CLOSED - Oil Low Warning) = 2.77V
        //  - Unplugged/Fault = 3.3V
        // These values also apply to ALL versions of 117019 Schematic (I believe).
        //
        // For JCU 117022B0/C0 Schematic "117022B/C0_AVX3_JCU_ChannelIsolation.SchDoc"
        //  - Off (OPEN - Oil OK) = 1.70V
        //  - Unplugged/Fault = 2.25V
        //  - On (CLOSED - Oil Low Warning) = 3.3V
        //
        // NOTE: The 117019 amd 117022A Hardware does not work as intended, and the "On"
        // (CLOSED - Oil Low Warning) state also produces 3.3V at the ADC. These boards
        // cannot distinguish between Oil LOW and Sensor Unplugged.
        //
        // Due to the closeness of the 117019/117022A 'Off' Level (1.96V) and the 117022B/C
        // 'Fault' Level (2.25V), we cannot use Thresholds that will safely distinguish these
        // states for ALL versions of PCBA. Therefore these must now come from Environment
        // Hardware Tables.
        // The original code used 2.4V as the Threshold between 'Off' (No Fault) and 'On'
        // (Faulty) - with no distinction possible between "Oil LOW" and "Sensor Unplugged".
        // These thresholds should both default to that.
        //
        /// 'ON' Threshold voltages for TTL-based Switch Absolute Sensors ( Threshold < V = ON)
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>(2.4)> TTLSwitchOnThreshold;
        // As stated above, early hardware cannot distinguish between "Oil LOW" and "Sensor
        // and we support this by setting the On and Off Thresholds to the same level -
        // effectively removing the 'Error' band in the middle. Early hardware will therefore
        // either be 'Off' (Oil OK) or 'On' (Oil LOW).
        /// 'OFF' Threshold voltages for TTL-based Switch Absolute Sensors ( V < Threshold = OFF)
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>(2.4)> TTLSwitchOffThreshold;


        // IMPORTANT: Default values are targeted to JCU 117022 C0
        //
        /// FLEXRES Voltage to Resistance transfer function parameters.
        /// The transfer is assumed to be of the form
        ///   Resistance = M * Voltage + C
        ///   See "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2016-04 Schematic Reviews\Work\JCU-117022-C0-20180116\HW Tables And Sensor Transfer Functions.xlsx"
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT,
                                                HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Gain>(1.544)> FLEXRESVoltageToResistanceCoefficientM;

        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT,
                                                HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::ResistanceVeryLow>(90.42)> FLEXRESVoltageToResistanceCoefficientC;


        /// 'OFF' Threshold voltages for Simple (Open/Closed) Switch Absolute Sensors
        /// ( V < Threshold = OFF, V >= Threshold = On )
        /// Default to values for 117022C
        /// Off / unplugged voltage is 24 mV, so set threshold at 100 mV
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>(0.100)> SimpleSwitchOffThreshold;

        /// FLEX4TO20MA Unplugged thresholds. May legitimately be NotFitted
        /// V <= FLEX4TO20MAUnpluggedThresholdLow: Unplugged
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>(0.12)> FLEX4TO20MAUnpluggedThresholdLow;
        /// V >= FLEX4TO20MAUnpluggedThresholdHigh: Unplugged
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::NotFitted>  FLEX4TO20MAUnpluggedThresholdHigh;

        /// FLEXRES Unplugged thresholds. May legitimately be NotFitted
        /// V <= FLEXRESUnpluggedThresholdLow: Unplugged
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT, HamJet::Types::HJTypes::Voltage::NotFitted>  FLEXRESUnpluggedThresholdLow;
        /// V >= FLEXRESUnpluggedThresholdHigh: Unplugged
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Voltage::BaseT,
                                                HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>(3.29)>  FLEXRESUnpluggedThresholdHigh;

        // Status - is the calibration data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        JCUmainCalibration() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v2();
        static void UpdateExtendedFrom1v3();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::JCUmainEnvironmentHardwareTable* _pjcumainEnvironmentHardwareTable;

    }; // class JCUmainCalibration

} // namespace Calibration
} // namespace Characteristics
} // namespace HamJet

#endif // __JCUMAINCALIBRATION__
