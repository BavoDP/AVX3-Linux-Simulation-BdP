/// Class for reading an Absolute sensor (not referenced to anything but itself).
///

#pragma once

// Includes
#include <stdint.h>

#include "Sensor.h"
#include "Utilities.h"

#include "HamRTime/Utilities/MeanFilter.h"
#include "HJHAL/HAL.h"
#include "HJTypes/Types.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types
namespace AVX3
{
    // Interface for all types of Absolute Sensors
    class IAbsoluteSensor
    {
    public:
        virtual HamJet::Types::HJTypes::Voltage ReadAsVoltageSensor()
        {
            _DEBUG_ASSERT_(false);
            return HamJet::Types::HJTypes::Voltage::Error;
        }

        virtual HamJet::Types::HJTypes::Discrete ReadAsSwitchSensor()
        {
            _DEBUG_ASSERT_( false );
            return HamJet::Types::HJTypes::Discrete::Error;
        }

        virtual HamJet::Types::HJTypes::CurrentUltraLow ReadAsCurrentSensor()
        {
            _DEBUG_ASSERT_( false );
            return HamJet::Types::HJTypes::CurrentUltraLow::Error;
        }

        virtual HamJet::Types::HJTypes::ResistanceVeryLow ReadAsResistanceSensor()
        {
            _DEBUG_ASSERT_( false );
            return HamJet::Types::HJTypes::ResistanceVeryLow::Error;
        }
    };

    /// Abstract base class for Absolute Sensors.
    ///
    /// An Absolute Sensor is modeled as some signal, passing through
    /// some circuitry to convert it to a voltage, going to an ADC channel/
    /// The base class is responsible for reading the voltage at the ADC
    /// pin, and signal-specific subclasses are responsible for converting
    /// that voltage back to the input sign (e.g. Current, Voltage, Resistance).
    ///
    template<typename ValueT>
    class AbsoluteSensor : public IAbsoluteSensor, public Sensor<ValueT>
    {
    public:
        /// Constructor
        ///
        /// @param sensorChannel        The ADCChannel this sensor is on
        ///
        AbsoluteSensor( HamJet::Drivers::HWMap::ADCChannel sensorChannel );

        void Assign( HamJet::Drivers::HWMap::ADCChannel sensorChannel )
        {
            _sensorChannel = sensorChannel;
        }

        /// @see Sensor::Update
        ///
        void Update() override;

        /// @see Sensor::SensorState
        HamJet::Types::HJTypes::Discrete SensorState() const override;

    protected:
        /// Convert the pin voltage back to a signal of type SignalT
        ///
        virtual void ConvertADCPinVoltage( HamJet::Types::HJTypes::Voltage pinVoltage ) = 0;

        void Configure( HamJet::Types::HJTypes::Voltage vRef,
                        HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
                        HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted );

    private:

        /// Does the current pin voltage indicate that the sensor is unplugged?
        ///
        bool IsUnplugged() const;

        /// Update the raw ADC value for the sensor
        /// Returns false if no reading was obtained
        ///
        bool UpdateField();

        /// Number of samples to read before filtering
        static const uint32_t _NumSamples = 8;

        HamJet::Drivers::HWMap::ADCChannel _sensorChannel;
        HamJet::Types::HJTypes::Voltage _vRef;
        uint16_t _sensorField;
        HamJet::Types::HJTypes::Voltage _adcPinVoltage;
        HamJet::Types::HJTypes::Voltage _unpluggedVoltageThresholdLow;
        HamJet::Types::HJTypes::Voltage _unpluggedVoltageThresholdHigh;
    };

    /// An absolute sensor for reading voltages
    ///
    /// An Absolute Sensor Voltage is modeled as some input voltage, going
    /// through a voltage divider and an op-amp, into an ADCChannel.
    ///
    class AbsoluteSensorVoltage : public AbsoluteSensor<HamJet::Types::HJTypes::Voltage>
    {
    public:
        /// Create a new Absolute Sensor Voltage, optionally specifying the hardware set-up.
        ///
        /// If the hardware set-up is not specified now, Value will return Voltage::Error
        /// until Configure is called with appropriate values, and Update is called.
        ///
        /// To specify no voltage divider, specify a non-zero number for
        /// the low resistor and 0 for the high resistor.
        /// NOTE that the Resistor values are uint32_t so that you can use ANY resistance
        /// range your heart desires :-)
        /// Valid values are limited to Sensor::ResistorMax.
        ///
        /// @param sensorChannel                  The ADCChannel this sensor is on
        /// @param vRef                           The ADC Voltage Reference
        /// @param sensorResistorHigh             The "High" resistor in the voltage divider of the input to the sensor
        /// @param sensorResistorLow              The "Low" resistor in the voltage divider of the input to the sensor
        /// @param sensorGain                     The total gain of the Op-amp circuit
        /// @param unpluggedVoltageThresholdHigh  Pin voltage above which the sensor is deemed to be unplugged (may be Voltage::NotFitted)
        /// @param unpluggedVoltageThresholdLow   Pin voltage below which the sensor is deemed to be unplugged (may be Voltage::NotFitted)
        ///
        AbsoluteSensorVoltage( HamJet::Drivers::HWMap::ADCChannel sensorChannel = ( HamJet::Drivers::HWMap::ADCChannel )HamJet::Drivers::HWMap::ChannelNone,
            HamJet::Types::HJTypes::Voltage vRef = 0,
            uint32_t sensorResistorHigh = 0, uint32_t sensorResistorLow = 0,
            HamJet::Types::HJTypes::Gain sensorGain = 0,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted );

        /// Re-configure the Sensor hardware after construction.
        /// @see AbsoluteSensorVoltage::AbsoluteSensorVoltage
        ///
        void Configure( HamJet::Types::HJTypes::Voltage vRef,
            uint32_t sensorResistorHigh, uint32_t sensorResistorLow,
            HamJet::Types::HJTypes::Gain sensorGain,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted );

        /// Override to provide the actual reading method.
        HamJet::Types::HJTypes::Voltage ReadAsVoltageSensor() override;

    private:
        void ConvertADCPinVoltage( HamJet::Types::HJTypes::Voltage pinVoltage ) override;

        /// The 32-bit size is just more convenient for the maths they are used in.
        ///
        uint32_t _sensorResistorHigh;
        uint32_t _sensorResistorLow;
        HamJet::Types::HJTypes::Gain _sensorGain;
    };

    /// An absolute sensor for measuring discrete (On/Off) signals.
    ///
    /// An Absolute Sensor Voltage is modeled as some input voltage, going
    /// through a voltage divider and an op-amp, into an ADCChannel. The signal is
    /// deemed to be "On" if the input voltage is greater than onThreshold, and
    /// "Off" if the input voltage is below offThreshold. Voltages between offThreshold
    /// and onThreshold are considered to be a sensor fault. High and low unplugged
    /// sensor unplugged thresholds may also be specified.
    ///
    /// | 0V --- unpluggedVoltageThresholdLow --- offThreshold --- onThreshold --- unpluggedVoltageThresholdHigh --- Vmax |
    ///       ^                                ^                ^               ^                                 ^
    ///       |                                |                |               |                                 |
    ///     Error                             Off             Error             On                              Error
    ///
    /// (Note however that if op-amp gain / resistor divider are specified,
    ///  the unpluggedVoltages above are as measured at the pin, but offThreshold /
    ///  onThreshold are after correcting for the gain / resistor divider ).
    ///
    class AbsoluteSensorDiscrete : public AbsoluteSensor<HamJet::Types::HJTypes::Discrete>
    {
    public:
        /// Create a new Absolute Sensor Discrete, optionally specifying the hardware set-up.
        ///
        /// If the hardware set-up is not specified now, Value will return Discrete::Error
        /// until Configure is called with appropriate values, and Update is called.
        ///
        /// For simple switch sensors (as opposed to TTL-like sensors) set onThreshold = offThreshold.
        /// If onThreshold and offThreshold are specified in terms of the pin voltages (e.g.
        /// after the resistor divider and gain), set sensorGain to Gain::NotFitted,
        /// sensorResistorLow to 1 and sensorResistorHigh to 0,
        ///
        /// @param sensorChannel                  The ADCChannel this sensor is on
        /// @param vRef                           The ADC Voltage Reference
        /// @param onThreshold                    Voltage above which the signal is considered "On" (see above diagram)
        /// @param offThreshold                   Voltage below which the signal is considered "Off" (see above diagram)
        /// @param sensorResistorHigh             The "High" resistor in the voltage divider of the input to the sensor
        /// @param sensorResistorLow              The "Low" resistor in the voltage divider of the input to the sensor
        /// @param sensorGain                     The total gain of the Op-amp circuit
        /// @param unpluggedVoltageThresholdHigh  Pin voltage above which the sensor is deemed to be unplugged (may be Voltage::NotFitted)
        /// @param unpluggedVoltageThresholdLow   Pin voltage below which the sensor is deemed to be unplugged (may be Voltage::NotFitted)
        ///
        AbsoluteSensorDiscrete( HamJet::Drivers::HWMap::ADCChannel sensorChannel = ( HamJet::Drivers::HWMap::ADCChannel )HamJet::Drivers::HWMap::ChannelNone,
            HamJet::Types::HJTypes::Voltage vRef = 0,
            HamJet::Types::HJTypes::Voltage onThreshold = 0,
            HamJet::Types::HJTypes::Voltage offThreshold = 0,
            uint32_t sensorResistorHigh = 0,
            uint32_t sensorResistorLow = 1,
            HamJet::Types::HJTypes::Gain sensorGain = HamJet::Types::HJTypes::Gain::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted );

        /// Re-configure the Sensor hardware after construction.
        /// @see AbsoluteSensorDiscrete::AbsoluteSensorDiscrete
        ///
        void Configure( HamJet::Types::HJTypes::Voltage vRef,
            HamJet::Types::HJTypes::Voltage onThreshold,
            HamJet::Types::HJTypes::Voltage offThreshold,
            uint32_t sensorResistorHigh = 0,
            uint32_t sensorResistorLow = 1,
            HamJet::Types::HJTypes::Gain sensorGain = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted );

        /// Override to provide the actual reading method.
        HamJet::Types::HJTypes::Discrete ReadAsSwitchSensor() override;

    private:
        void ConvertADCPinVoltage( HamJet::Types::HJTypes::Voltage pinVoltage ) override;

        /// NOTE that the Resistor values are uint32_t so that you can use ANY resistance
        /// range your heart desires :-)
        /// The 32-bit size is just more convenient for the maths they are used in.
        /// Valid values are limited to Sensor::ResistorMax.
        ///
        uint32_t _sensorResistorHigh;
        uint32_t _sensorResistorLow;

        HamJet::Types::HJTypes::Voltage _onThreshold;
        HamJet::Types::HJTypes::Voltage _offThreshold;
        HamJet::Types::HJTypes::Gain _sensorGain;
    };

    /// An absolute sensor for reading current
    ///
    /// An Absolute Sensor Current is modeled as some input current being
    /// measured as the voltage across a shunt resistor. The voltage across
    /// the shunt resistor may go through a voltage divider and an op-amp, into an ADCChannel.
    ///
    class AbsoluteSensorCurrent : public AbsoluteSensor<HamJet::Types::HJTypes::CurrentUltraLow>
    {
    public:

        /// Create a new Absolute Sensor Current, optionally specifying the hardware set-up.
        ///
        /// If the hardware set-up is not specified now, Value will return Current::Error
        /// until Configure is called with appropriate values, and Update is called.
        ///
        /// To specify no voltage divider, specify a non-zero number for
        /// the low resistor and 0 for the high resistor.
        /// NOTE that the Resistor values are uint32_t so that you can use ANY resistance
        /// range your heart desires :-)
        /// Valid values are limited to Sensor::ResistorMax.
        ///
        /// @param sensorChannel                  The ADCChannel this sensor is on
        /// @param vRef                           The ADC Voltage Reference
        /// @param sensorResistorHigh             The "High" resistor in the voltage divider of the input to the sensor
        /// @param sensorResistorLow              The "Low" resistor in the voltage divider of the input to the sensor
        /// @param sensorGain                     The total gain of the Op-amp circuit
        /// @param sensorResistorShunt            Shunt resistor value.
        /// @param unpluggedVoltageThresholdHigh  Pin voltage above which the sensor is deemed to be unplugged (may be Voltage::NotFitted)
        /// @param unpluggedVoltageThresholdLow   Pin voltage below which the sensor is deemed to be unplugged (may be Voltage::NotFitted)
        ///
        AbsoluteSensorCurrent( HamJet::Drivers::HWMap::ADCChannel sensorChannel = ( HamJet::Drivers::HWMap::ADCChannel )HamJet::Drivers::HWMap::ChannelNone,
            HamJet::Types::HJTypes::Voltage vRef = 0,
            uint32_t sensorResistorHigh = 0, uint32_t sensorResistorLow = 0,
            HamJet::Types::HJTypes::Gain sensorGain = 0,
            HamJet::Types::HJTypes::ResistanceVeryLow sensorResistorShunt = 0,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted);

        /// Re-configure the Sensor hardware after construction.
        /// @see AbsoluteSensorCurrent::AbsoluteSensorCurrent
        ///
        void Configure( HamJet::Types::HJTypes::Voltage vRef,
            uint32_t sensorResistorHigh, uint32_t sensorResistorLow,
            HamJet::Types::HJTypes::Gain sensorGain,
            HamJet::Types::HJTypes::ResistanceVeryLow sensorResistorShunt,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted);

        /// Override to provide the actual reading method.
        HamJet::Types::HJTypes::CurrentUltraLow ReadAsCurrentSensor() override;

    private:
        void ConvertADCPinVoltage( HamJet::Types::HJTypes::Voltage pinVoltage ) override;

        /// NOTE that the high/ low Resistor values are uint32_t so that you can use ANY resistance
        /// range your heart desires :-)
        /// The 32-bit size is just more convenient for the maths they are used in.
        /// Valid values are limited to Sensor::ResistorMax.
        ///
        uint32_t _sensorResistorHigh;
        uint32_t _sensorResistorLow;

        /// The shunt resistor MUST be a HJ 'Resistance' Type, but can be *ANY* HJ 'Resistance' Type.
        ///
        HamJet::Types::HJTypes::ResistanceVeryLow _sensorResistorShunt;

        HamJet::Types::HJTypes::Gain _sensorGain;

        /// Software needs to be tolerant of real-world conditions. Real-world conditions mean that 4-20 mA Sensors
        /// measured via ADCs are unlikely to present values from 4.000000 - 20.000000 mA.
        /// Info from Aidan and Adam is that it is normal for 4 - 20 mA Sensors to only count anything outside 3 - 21 mA
        /// as a Sensor Fault.Clipping to 4 - 20 mA when within these bounds is fine.
        /// See Ticket #7397
        ///
        static constexpr auto _MinimumCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.003 );
        static constexpr auto _MaximumCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.021 );
        static constexpr auto _LowerClippedCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.004 );
        static constexpr auto _HigherClippedCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.020 );
    };

    /// An absolute sensor for reading resistance
    ///
    /// An Absolute Sensor Resistance is modeled as some input resistance being
    /// magically converted to a voltage which goes into an ADCChannel.
    /// The voltage at the ADC pin is converted back to a resistance by assuming
    /// a linear transfer function of the form R = m.V + c
    ///
    class AbsoluteSensorResistance : public AbsoluteSensor<HamJet::Types::HJTypes::ResistanceVeryLow>
    {
    public:

        /// Create a new Absolute Sensor Resistance, optionally specifying the hardware set-up.
        ///
        /// If the hardware set-up is not specified now, Value will return Resistance::Error
        /// until Configure is called with appropriate values, and Update is called.
        ///
        /// To specify no voltage divider, specify a non-zero number for
        /// the low resistor and 0 for the high resistor.
        /// NOTE that the Resistor values are uint32_t so that you can use ANY resistance
        /// range your heart desires :-)
        /// Valid values are limited to Sensor::ResistorMax.
        ///
        /// @param sensorChannel                        The ADCChannel this sensor is on
        /// @param vRef                                 The ADC Voltage Reference
        /// @param voltageToResistanceCoeffM            Transfer function "m" parameter (slope)
        /// @param voltageToResistanceCoeffC            Transfer function "c" parameter (offset)
        /// @param voltageToResistanceCoeffCIsPositive  Sign of the offset.
        /// @param unpluggedVoltageThresholdHigh        Pin voltage above which the sensor is deemed to be unplugged (may be Voltage::NotFitted)
        /// @param unpluggedVoltageThresholdLow         Pin voltage below which the sensor is deemed to be unplugged (may be Voltage::NotFitted)
        ///
        AbsoluteSensorResistance( HamJet::Drivers::HWMap::ADCChannel sensorChannel = ( HamJet::Drivers::HWMap::ADCChannel )HamJet::Drivers::HWMap::ChannelNone,
            HamJet::Types::HJTypes::Voltage vRef = 0,
            HamJet::Types::HJTypes::Gain voltageToResistanceCoeffM = 0,
            HamJet::Types::HJTypes::ResistanceVeryLow voltageToResistanceCoeffC = 0,
            HamJet::Types::HJTypes::Discrete voltageToResistanceCoeffCIsPositive = HamJet::Types::HJTypes::Discrete::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted );

        /// Re-configure the Sensor hardware after construction.
        /// @see AbsoluteSensorResistance::AbsoluteSensorResistance
        ///
        void Configure( HamJet::Types::HJTypes::Voltage vRef,
            HamJet::Types::HJTypes::Gain voltageToResistanceCoeffM,
            HamJet::Types::HJTypes::ResistanceVeryLow voltageToResistanceCoeffC,
            HamJet::Types::HJTypes::Discrete voltageToResistanceCoeffCIsPositive,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted,
            HamJet::Types::HJTypes::Voltage unpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted );

        /// Override to provide the actual reading method.
        HamJet::Types::HJTypes::ResistanceVeryLow ReadAsResistanceSensor() override;

    private:
        void ConvertADCPinVoltage( HamJet::Types::HJTypes::Voltage pinVoltage ) override;

        /// The sensor offset MUST be ResistanceVeryLow because the scale
        /// doesn't cancel out for this one.
        HamJet::Types::HJTypes::ResistanceVeryLow _voltageToResistanceOffset;
        HamJet::Types::HJTypes::Gain _voltageToResistanceGain;
        HamJet::Types::HJTypes::Discrete _voltageToResistanceOffsetIsPositive;
    };

}
