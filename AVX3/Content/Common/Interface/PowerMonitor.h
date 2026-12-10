/// Monitors power supplies.
///

#pragma once

#include "HamRTime/ErrorNo.h"
#include "HJHAL/HAL.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"
#include "MonitoredReading.h"

namespace AVX3
{

    class PowerMonitor
    {
    public:
        /// Initialise the Power Monitor with the ADC Channel for the internal microprocessor temperature (VTS).
        /// Everything has one of these even if they don't have a special Power Monitor implementation.
        /// The exception is the SDUDisplay, but there's a ticket to address that. http://hamctl/trac/ticket/6528
        /// In the case this is uninitialised, it will not attempt to read and the Diagnostic will report NotFitted.
        ///
        static void Init( HamJet::Drivers::HWMap::ADCChannel vtsChannel );

        /// Tick to update the internal microprocessor temperature diagnostic.
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

        /// Get the microprocessor temperature
        ///
        static HamJet::RTE::Diagnostics::LevelDiagnostic& MicroprocessorTemperatureDiagnostic() { return _uPTemperatureDiagnostic; }


        /// Read a voltage directly from an ADC, via a resistor divider (if fitted) and input impedance (if required).
        /// If input impedance is specified it will be considered to be in parallel with the "low" resistor.
        ///
        /// Default is for "No Resistor Divider".
        /// If "Not Fitted" is specified for *EITHER* high or low resistors the result will be 'Voltage::NotFitted'.
        ///
        static HamJet::Types::HJTypes::Voltage ReadVoltage( HamJet::Drivers::HWMap::ADCChannel channel,
                                                            HamJet::Types::HJTypes::ResistanceHigh high = HamJet::Types::HJTypes::ResistanceHigh::Minimum,
                                                            HamJet::Types::HJTypes::ResistanceHigh low = HamJet::Types::HJTypes::ResistanceHigh::Maximum,
                                                            HamJet::Types::HJTypes::ResistanceHigh inputImpedance = HamJet::Types::HJTypes::ResistanceHigh::NotFitted );

        /// Read a voltage directly from an ADC and convert it into a current based upon a configured shunt resistor.
        ///
        static HamJet::Types::HJTypes::CurrentBipolar ReadCurrent( HamJet::Drivers::HWMap::ADCChannel channel,
                                                                   HamJet::Types::HJTypes::ResistanceSuperLow shunt );

        /// Calculate the voltage for a given ADC reading, taking into account a voltage divider and optionally some input impedance.
        /// If either of the resistor divider values are set to NotFitted, assume that this monitoring channel is NotFitted, and return NotFitted.
        ///
        static HamJet::Types::HJTypes::Voltage CalculateVoltage( HamJet::Types::HJTypes::VoltageBipolarLong reading,
                                                                 HamJet::Types::HJTypes::ResistanceHigh high,
                                                                 HamJet::Types::HJTypes::ResistanceHigh low,
                                                                 HamJet::Types::HJTypes::ResistanceHigh inputImpedance = HamJet::Types::HJTypes::ResistanceHigh::NotFitted );

        /// Determine whether a voltage reading is OK, too low, or in error
        ///
        /// Discrete::On = OK
        /// Discrete::Off = Not OK
        /// Discrete::NotFitted = Unknown (e.g. we didn't have control of the Mux last time we polled)
        /// Discrete::Error = An error occurred while reading.
        ///
        static HamJet::Types::HJTypes::Discrete VoltageOK( HamJet::Types::HJTypes::Voltage voltage,
                                                           HamJet::Types::HJTypes::Voltage voltageLowLimit,
                                                           HamJet::Types::HJTypes::Voltage voltageHighLimit = HamJet::Types::HJTypes::Voltage::Maximum );

        /// 0.1 V hysteresis for ALL voltage faults
        ///
        static constexpr auto VoltageFaultHysteresis = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 0.1 );

        /// Maximum number of consecutive reads that can return Error before a fault is raised.
        /// This applies to ALL monitored power supplies, whether read by ADC or ISL, unless
        /// there is a good reason to allow more.
        static const uint32_t MaxPermittedReadErrors = 1;

        /// Some ADCs must be read on the Main Thread ONLY!
        /// This structure provides a way of storing the result of those Readings for consumption by other Threads.
        struct ADCResult
        {
            bool Success;
            HamJet::Types::HJTypes::VoltageBipolarLong Reading;
        };

    private:
        // Private & deleted constructor & destructor as this is a static class
        PowerMonitor() = delete;
        ~PowerMonitor() = delete;

        static HamJet::Drivers::HWMap::ADCChannel _vtsChannel;
        static TemperatureReading _uPTemperature;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _uPTemperatureDiagnostic;

    };

}
