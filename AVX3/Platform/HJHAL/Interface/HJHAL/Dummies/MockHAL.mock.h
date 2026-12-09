/// Mock the variables for HAL interface.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJHAL/HAL.h"


namespace MockHAL
{
    // Mock HAL ADC Channel Interface
    const int ADCChannelCount = 8;
    extern int32_t ADCChannelReadings[ADCChannelCount];
    extern bool ADCChannelReadSuccess[ADCChannelCount];
    extern HamJet::Types::HJTypes::VoltageBipolarLong ADCChannelFullScaleVoltages[ADCChannelCount];
    extern bool ADCDriverIsBipolar;
    extern uint16_t ADCDriverFSD;
    extern uint8_t ADCSignBitPosition;

    inline void ResetADC()
    {
        for ( int iChannel = 0; iChannel < ADCChannelCount; iChannel++ )
        {
            ADCChannelReadings[iChannel] = 0xFFFF;
            ADCChannelReadSuccess[iChannel] = true;
            ADCChannelFullScaleVoltages[iChannel] = HamJet::Types::HJTypes::VoltageBipolarLong::FromConstant( 3.3f );
        }
        ADCDriverIsBipolar = false;
    }
    // Mock HAL Capture Channel Interface

    // Size of test buffer of counts
    const int CaptureCountBufferCapacity = 50;
    // Number of intervals per revolution the RPM sensor tests are designed for
    const int NumStandardIntervals = 3;
    // Number of counts per interval the RPM sensor uses in one calculation
    const int NumCountsPerInterval = 3;
    // Number of counts the RPM sensor generally uses in one calculation
    const int NumStandardCounts = NumCountsPerInterval * NumStandardIntervals;
    // Total counts received
    extern uint32_t TotalCaptureCounts;

    const uint32_t CaptureChannelFrequency = 100000;

    // Number of counts available for reading
    extern uint32_t NumCaptureCounts;
    extern uint16_t CaptureCounts[CaptureCountBufferCapacity];

    // Mock HAL GPIO Pin Interface
    const uint32_t GPIOPinsCount = 10;
    extern bool InputPins[GPIOPinsCount];
    extern bool OutputPins[GPIOPinsCount];
    extern bool FailGPIORead[GPIOPinsCount];
    extern bool FailGPIOWrite[GPIOPinsCount];


    // Mock HAL DAC Interface
    // "Last Set" values
    extern bool DACSet;
    extern uint16_t DACValue;
    // Individual Channel values
    const int DACChannelCount = 8;
    extern uint16_t DACValues[DACChannelCount];
    extern bool DACIsSet[DACChannelCount];

    inline void ResetDAC()
    {
        DACSet = false;
        DACValue = 0xFFFF;
        for ( auto& isSet : DACIsSet )
        {
            isSet = false;
        }
        for ( auto& value : DACValues )
        {
            value = 0xFFFF;
        }
    }


    // Mock HAL AAC Interface (assuming only one channel tested at a time)
    extern bool AACEnabled;
    enum class AACConfiguration
    {
        Unconfigured = 0,
        ZeroToFiveVolts,
        ZeroToTenVolts,
        FourToTwentyMilliAmps,
        PlusMinusFiveVolts,
    };
    extern enum AACConfiguration AACConfiguration;
    extern enum AACConfiguration DriverAACConfiguration;

    inline void ResetAAC()
    {
        AACEnabled = false;
        DriverAACConfiguration = AACConfiguration;
        AACConfiguration = AACConfiguration::Unconfigured;
    }


    // Mock HAL PWM Interface
    constexpr uint32_t PWMChannelCount = 4;
    extern bool PWMEnabled[PWMChannelCount];
    extern uint16_t PWMDutyCycle[PWMChannelCount];
    extern uint32_t PWMFrequency[PWMChannelCount];

    inline void ResetPWM()
    {
        for ( int i = 0; i < PWMChannelCount; i++ )
        {
            PWMEnabled[i] = false;
            PWMDutyCycle[i] = 0u;
            PWMFrequency[i] = 0uL;
        }
    }

    // Mock HAL Pulse In Interface
    constexpr uint32_t PulseInChannelCount = 4;
    extern uint16_t PulseInDutyCycle[PulseInChannelCount];
    extern uint32_t PulseInFrequency[PulseInChannelCount];

    inline void ResetPulseIn()
    {
        for ( int i = 0; i < PulseInChannelCount; i++ )
        {
            PulseInDutyCycle[i] = 0u;
            PulseInFrequency[i] = 0uL;
        }
    }

    // Mock HAL Potentiometer Interface
    constexpr uint32_t PotentiometerChannelCount = 4;
    extern uint16_t PotentiometerRDACValue[PotentiometerChannelCount];
    extern uint16_t PotentiometerEEPROMValue[PotentiometerChannelCount];

    inline void ResetPotentiometer()
    {
        for ( int i = 0; i < PotentiometerChannelCount; i++ )
        {
            PotentiometerRDACValue[i] = 0;
            PotentiometerEEPROMValue[i] = 0;
        }
    }

    // Mock RTCDriver Interface
    extern HamJet::Drivers::RTCDriver* pRTCDriver;

    inline void SetMockRTCDriver( HamJet::Drivers::RTCDriver& rtcDriver )
    {
        pRTCDriver = &rtcDriver;
    }

    // Mock HAL Constant-Current Channel Interface
    constexpr uint32_t ConstantCurrentChannelCount = 4;
    extern uint16_t ConstantCurrents[ConstantCurrentChannelCount];

    inline void ResetConstantCurrents()
    {
        for ( auto& channel : ConstantCurrents )
        {
            channel = 0u;
        }
    }

}
// namespace MockHAL
