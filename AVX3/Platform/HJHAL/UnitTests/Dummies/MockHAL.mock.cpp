/// Mock the Drivers for unit testing purposes
///

// Includes
#include <stdint.h>
#include "HJHAL/HAL.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

using namespace HamJet::Types::HJTypes;


// Mock HAL ADC Channel Variables
int32_t MockHAL::ADCChannelReadings[MockHAL::ADCChannelCount] = { 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF };
bool MockHAL::ADCChannelReadSuccess[MockHAL::ADCChannelCount] = { true, true, true, true, true, true, true, true };
VoltageBipolarLong MockHAL::ADCChannelFullScaleVoltages[MockHAL::ADCChannelCount] = { VoltageBipolarLong::FromConstant( 3.3f ),
                                                                                      VoltageBipolarLong::FromConstant( 3.3f ),
                                                                                      VoltageBipolarLong::FromConstant( 3.3f ),
                                                                                      VoltageBipolarLong::FromConstant( 3.3f ),
                                                                                      VoltageBipolarLong::FromConstant( 3.3f ),
                                                                                      VoltageBipolarLong::FromConstant( 3.3f ),
                                                                                      VoltageBipolarLong::FromConstant( 3.3f ),
                                                                                      VoltageBipolarLong::FromConstant( 3.3f ) };
bool MockHAL::ADCDriverIsBipolar = false;
uint16_t MockHAL::ADCDriverFSD = HamJet::Drivers::ADCDriver::BaseFSD;
uint8_t MockHAL::ADCSignBitPosition = 0;

// Mock HAL Capture Channel Variables
uint32_t MockHAL::TotalCaptureCounts = 0;
uint32_t MockHAL::NumCaptureCounts = 0;
uint16_t MockHAL::CaptureCounts[MockHAL::CaptureCountBufferCapacity];

// Mock HAL GPIO Pins Variables
bool MockHAL::InputPins[MockHAL::GPIOPinsCount] = { false, false, false, false, false, false, false, false, false, false };
bool MockHAL::OutputPins[MockHAL::GPIOPinsCount] = { false, false, false, false, false, false, false, false, false, false };
bool MockHAL::FailGPIORead[MockHAL::GPIOPinsCount] = { false, false, false, false, false, false, false, false, false, false };
bool MockHAL::FailGPIOWrite[MockHAL::GPIOPinsCount] = { false, false, false, false, false, false, false, false, false, false };

// Mock HAL DAC Variables
// "Last Set" values
bool MockHAL::DACSet = false;
uint16_t MockHAL::DACValue = 0xFFFF;
// Individual Channel variables
uint16_t MockHAL::DACValues[MockHAL::DACChannelCount] = { 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF };
bool MockHAL::DACIsSet[MockHAL::DACChannelCount] = { false, false, false, false, false, false, false, false };

// Mock HAL AAC Variables
bool MockHAL::AACEnabled = false;
enum MockHAL::AACConfiguration MockHAL::AACConfiguration = MockHAL::AACConfiguration::Unconfigured;
enum MockHAL::AACConfiguration MockHAL::DriverAACConfiguration = MockHAL::AACConfiguration::Unconfigured;

// Mock HAL PWM Variables
bool MockHAL::PWMEnabled[MockHAL::PWMChannelCount];
uint16_t MockHAL::PWMDutyCycle[MockHAL::PWMChannelCount];
uint32_t MockHAL::PWMFrequency[MockHAL::PWMChannelCount];

// Mock HAL Pulse In Variables
uint16_t MockHAL::PulseInDutyCycle[MockHAL::PulseInChannelCount];
uint32_t MockHAL::PulseInFrequency[MockHAL::PulseInChannelCount];

// Mock HAL Potentiometer Variables
uint16_t MockHAL::PotentiometerEEPROMValue[MockHAL::PotentiometerChannelCount];
uint16_t MockHAL::PotentiometerRDACValue[MockHAL::PotentiometerChannelCount];

// Mock RTC Driver
HamJet::Drivers::RTCDriver* MockHAL::pRTCDriver = nullptr;

// Mock Constant-Current Channels
uint16_t MockHAL::ConstantCurrents[ConstantCurrentChannelCount];


namespace HamJet::Drivers
{
    // Mock HAL::ReadADC
    bool HAL::ReadADC( HWMap::ADCChannel channel, int32_t& reading )
    {
        int iChannel = static_cast<int>( channel );
        bool readSuccess = false;

        if ( iChannel < MockHAL::ADCChannelCount )
        {
            reading = MockHAL::ADCChannelReadings[iChannel];
            readSuccess = MockHAL::ADCChannelReadSuccess[iChannel];
        }
        return readSuccess;
    }

    bool HAL::ReadADC( HWMap::ADCChannel channel, VoltageBipolarLong& reading )
    {
        int iChannel = static_cast<int>( channel );
        bool readSuccess = false;

        if ( iChannel < MockHAL::ADCChannelCount )
        {
            reading = (int32_t)HamJet::RTE::Math::Divide<int64_t>( (int64_t)MockHAL::ADCChannelReadings[iChannel] * MockHAL::ADCChannelFullScaleVoltages[iChannel],
                                                                    MockHAL::ADCDriverIsBipolar && MockHAL::ADCDriverFSD != ADCDriver::BaseFSD ? (int64_t)ADCDriver::BaseFSD / 2
                                                                                                                                               : (int64_t)ADCDriver::BaseFSD );
            readSuccess = MockHAL::ADCChannelReadSuccess[iChannel];
        }
        return readSuccess;
    }

    bool HAL::ReadMultipleADCsOnDriver( uint16_t driverNum, const uint16_t* pchannelNums,
                                        int32_t* preadings, uint32_t count )
    {
        (void)driverNum;
        bool readOK = true;
        for ( uint32_t i = 0; i < count; i++ )
        {
            readOK = readOK && ReadADC( (HWMap::ADCChannel)pchannelNums[i], preadings[i] );
        }
        return readOK;
    }

    VoltageBipolarLong HAL::FullScaleVoltage( HWMap::ADCChannel channel )
    {
        int iChannel = static_cast<int>(channel);

        if ( iChannel < MockHAL::ADCChannelCount )
        {
            return MockHAL::ADCChannelFullScaleVoltages[iChannel];
        }
        return VoltageBipolarLong::Error;
    }

    bool HAL::ReadADCAsync( HWMap::ADCChannel channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback )
    {
        int32_t reading;
        auto readSuccess = ReadADC( channel, reading );
        callback( readSuccess, reading );
        return readSuccess;
    }

    // Mock HAL::ReadADCBurst
    bool HAL::ReadADCBurst( HWMap::ADCChannel channel, int32_t* preadings, uint16_t count )
    {
        int32_t reading;
        bool read = ReadADC( channel, reading );

        if ( read )
        {
            for ( int i = 0; i < count; i++ )
            {
                preadings[i] = reading;
            }
        }
        return read;
    }

    /// This is pretty much a copy of the real deal in ADCDriver.cpp but it uses mocked driver FSD and IsBipolar.
    /// Set the mocked driver FSD and IsBipolar to match the ADCDriver under test.
    ///
    int32_t HAL::DenormaliseADCReading( HWMap::ADCChannel channel, int32_t reading )
    {
        if ( static_cast<int>(channel) < MockHAL::ADCChannelCount )
        {
            if ( MockHAL::ADCDriverFSD == ADCDriver::BaseFSD )
            {
                // The VERY simple case
                return reading;
            }
            if ( !MockHAL::ADCDriverIsBipolar )
            {
                // The simple case...
                return reading * MockHAL::ADCDriverFSD / ADCDriver::BaseFSD;
            }
            // The problem child...
            const bool isNegative = MockHAL::ADCDriverIsBipolar && (reading < 0);
            static constexpr int32_t BipolarBaseFSD = (ADCDriver::BaseFSD / 2);

            return reading * (isNegative ? (MockHAL::ADCDriverFSD + 1) : MockHAL::ADCDriverFSD) /
                             (isNegative ? (BipolarBaseFSD + 1) : BipolarBaseFSD);
        }
        return 0;
    }


    // Mock HAL::ReadCapture
    uint_fast8_t HAL::ReadCapture( HWMap::CaptureChannel channel, uint16_t* presults, uint_fast8_t count )
    {
        ( void )channel;
        _DEBUG_ASSERT_( count <= MockHAL::NumCaptureCounts );
        _DEBUG_ASSERT_( count <= MockHAL::CaptureCountBufferCapacity );
        for ( uint32_t i = 0; i < count; i++ )
        {
            presults[i] = MockHAL::CaptureCounts[i];
        }
        return count;
    }

    // Mock HAL::GetCaptureReceived
    uint32_t HAL::GetCaptureReceived( HWMap::CaptureChannel channel )
    {
        return MockHAL::TotalCaptureCounts;
    }


    // Mock HAL::ReadPin
    bool HAL::ReadPin( HWMap::InputPin pin, bool &reading, bool senseAware )
    {
        if ( ( pin < MockHAL::GPIOPinsCount ) && !MockHAL::FailGPIORead[pin] )
        {
            reading = MockHAL::InputPins[pin];
            return true;
        }
        else
        {
            return false;
        }
    }

    // Mock HAL::WritePin
    bool HAL::WritePin( HWMap::OutputPin pin, bool active, bool senseAware )
    {
        if ( ( pin < MockHAL::GPIOPinsCount ) && !MockHAL::FailGPIOWrite[pin] )
        {
            MockHAL::OutputPins[pin] = active;
            return true;
        }
        else
        {
            return false;
        }
    }

    // Mock HAL::WriteMultiplePinsOnDriver
    bool HAL::WriteMultiplePinsOnDriver( const Output* poutputs, uint32_t pinCount, uint32_t startIndex,
                                         bool senseAware, HamJet::RTE::Collections::BitArray32& pending,
                                         uint32_t* ppinNumbers, bool* pstates )
    {
        // We don't need to actually batch the writes, so we don't need the working memory we've been so generously given
        (void)ppinNumbers;
        (void)pstates;

        // Just make sure this is equivalent to calling WritePin on all pins given
        bool success = true;
        for ( uint32_t i = startIndex; i < pinCount; i++ )
        {
            // No short circuit
            success = HAL::WritePin( poutputs[i].Pin, poutputs[i].Active, senseAware ) && success;
            pending.Set( i, false );
        }
        return success;
    }


    // Mock HAL::SetDAC
    void HAL::SetDAC( HWMap::DACChannel channel, uint16_t value )
    {
        int index = static_cast<int>( channel );
        if ( index < MockHAL::DACChannelCount )
        {
            MockHAL::DACValue = value;
            MockHAL::DACSet = true;
            MockHAL::DACValues[index] = value;
            MockHAL::DACIsSet[index] = true;
        }
    }


    // Stub HAL::EnablePWM
    bool HAL::EnablePWM( HWMap::PWMChannel channel, bool enable )
    {
        if ( (int)channel < MockHAL::PWMChannelCount )
        {
            MockHAL::PWMEnabled[channel] = enable;
            return true;
        }
        return false;
    }

    // Stub HAL::FlushAllPWMs
    bool HAL::FlushAllPWMs()
    {
        return true;
    }

    // Stub HAL::SetPWMDutyCycle
    bool HAL::SetPWMDutyCycle( HWMap::PWMChannel channel, uint16_t value )
    {
        if ( (int)channel < MockHAL::PWMChannelCount )
        {
            MockHAL::PWMDutyCycle[channel] = value;
            return true;
        }
        return false;
    }

    // Stub HAL::SetPWMFrequency
    bool HAL::SetPWMFrequency( HWMap::PWMChannel channel, uint32_t hertz )
    {
        if ( (int)channel < MockHAL::PWMChannelCount )
        {
            MockHAL::PWMFrequency[channel] = hertz;
            return true;
        }
        return false;
    }

    // Stub HAL::ReadPWMDutyCycle
    bool HAL::ReadPWMDutyCycle( HWMap::PWMChannel channel, uint16_t& dutyCycle )
    {
        if ( (int)channel < MockHAL::PWMChannelCount )
        {
            dutyCycle = MockHAL::PWMDutyCycle[channel];
            return true;
        }
        return false;
    }

    // Stub HAL::ReadPWMFrequency
    bool HAL::ReadPWMFrequency( HWMap::PWMChannel channel, uint32_t& hertz )
    {
        if ( (int)channel < MockHAL::PWMChannelCount )
        {
            hertz = MockHAL::PWMFrequency[channel];
            return true;
        }
        return false;
    }

    // Stub HAL::PWMMaximumFrequency
    uint32_t HAL::PWMMaximumFrequency( HWMap::PWMChannel channel )
    {
        (void)channel;
        // Chosen at random
        return 1000000uL;
    }

    // Stub HAL::ReadPulseInDutyCycle
    bool HAL::ReadPulseInDutyCycle( HWMap::PulseInChannel channel, uint16_t& dutyCycle )
    {
        if ( (int)channel < MockHAL::PulseInChannelCount )
        {
            dutyCycle = MockHAL::PulseInDutyCycle[channel];
            return true;
        }
        return false;
    }

    // Stub HAL::ReadPulseInFrequency
    bool HAL::ReadPulseInFrequency( HWMap::PulseInChannel channel, uint32_t& hertz )
    {
        if ( (int)channel < MockHAL::PulseInChannelCount )
        {
            hertz = MockHAL::PulseInFrequency[channel];
            return true;
        }
        return false;
    }

    // Stub HAL::SetPulseOutFrequency
    bool HAL::SetPulseOutFrequency(HWMap::PulseOutPort port, int32_t milliHertz )
    {
        return true;
    }

    // Stub HAL::SetPulseOutSequence
    bool HAL::SetPulseOutSequence(HWMap::PulseOutPort port, const uint16_t * psequence, uint_fast8_t seqLength)
    {
        return true;
    }


    // Stub HAL::EnableAAC
    bool HAL::EnableAAC( HWMap::AACChannel channel, bool enabled )
    {
        (void)channel;
        MockHAL::AACConfiguration = MockHAL::DriverAACConfiguration;
        MockHAL::AACEnabled = (MockHAL::AACConfiguration != MockHAL::AACConfiguration::Unconfigured) ? enabled : false;
        return (MockHAL::AACConfiguration != MockHAL::AACConfiguration::Unconfigured);
    }

    // Stub HAL::ConfigureAACOutput
    bool HAL::ConfigureAACOutput( HWMap::AACChannel channel,
            HamJet::Types::HJTypes::Voltage& maxVoltage,
            bool isBipolar /*=false*/ )
    {
        (void)channel;
        if ( maxVoltage <= HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5 ) )
        {
            maxVoltage = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5 );
            MockHAL::AACConfiguration = MockHAL::DriverAACConfiguration = isBipolar ?
                                        MockHAL::AACConfiguration::PlusMinusFiveVolts : MockHAL::AACConfiguration::ZeroToFiveVolts;
        }
        else if ( !isBipolar && (maxVoltage <= HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 10 )) )
        {
            maxVoltage = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 10 );
            MockHAL::AACConfiguration = MockHAL::DriverAACConfiguration = MockHAL::AACConfiguration::ZeroToTenVolts;
        }
        else
        {
            maxVoltage = HamJet::Types::HJTypes::Voltage::Error;
            MockHAL::AACConfiguration = MockHAL::DriverAACConfiguration = MockHAL::AACConfiguration::Unconfigured;
        }
        return (MockHAL::AACConfiguration != MockHAL::AACConfiguration::Unconfigured);
    }

    // Stub HAL::ConfigureAACOutput
    bool HAL::ConfigureAACOutput( HWMap::AACChannel channel,
            HamJet::Types::HJTypes::CurrentUltraLow& minCurrent,
            HamJet::Types::HJTypes::CurrentUltraLow& maxCurrent )
    {
        (void)channel;
        if ( (HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.004 ) <= minCurrent) &&
                (maxCurrent <= HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.020 )) )
        {
            minCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.004 );
            maxCurrent = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.020 );
            MockHAL::AACConfiguration = MockHAL::DriverAACConfiguration = MockHAL::AACConfiguration::FourToTwentyMilliAmps;
        }
        else
        {
            minCurrent = maxCurrent = HamJet::Types::HJTypes::CurrentUltraLow::Error;
            MockHAL::AACConfiguration = MockHAL::DriverAACConfiguration = MockHAL::AACConfiguration::Unconfigured;
        }
        return (MockHAL::AACConfiguration != MockHAL::AACConfiguration::Unconfigured);
    }

    // Stub HAL::AACMaximumVoltage
    HamJet::Types::HJTypes::Voltage HAL::AACMaximumVoltage( HWMap::AACChannel channel )
    {
        (void)channel;
        return HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 10 );
    }

    // Stub HAL::AACMaximumCurrent
    HamJet::Types::HJTypes::CurrentUltraLow HAL::AACMaximumCurrent( HWMap::AACChannel channel )
    {
        (void)channel;
        return HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.020 );
    }


    // Stub HAL::SetPotentiometer
    bool HAL::SetPotentiometer( HWMap::PotentiometerChannel channel, uint16_t value )
    {
        if ( channel < MockHAL::PotentiometerChannelCount )
        {
            MockHAL::PotentiometerRDACValue[channel] = value;
            return true;
        }
        return false;
    }

    // Stub HAL::CommitPotentiometer
    bool HAL::CommitPotentiometer( HWMap::PotentiometerChannel channel, uint16_t value )
    {
        if ( channel < MockHAL::PotentiometerChannelCount )
        {
            MockHAL::PotentiometerRDACValue[channel] = value;
            MockHAL::PotentiometerEEPROMValue[channel] = value;
            return true;
        }
        return false;
    }


    bool HAL::Time( UnixTime& currentTime, CentiSeconds& currentCentiSeconds )
    {
        if ( MockHAL::pRTCDriver == nullptr )
        {
            return false;
        }
        return MockHAL::pRTCDriver->Time( currentTime, currentCentiSeconds );
    }

    bool HAL::SetTime( UnixTime currentTime, CentiSeconds currentCentiSeconds )
    {
        if ( MockHAL::pRTCDriver == nullptr )
        {
            return false;
        }
        return MockHAL::pRTCDriver->SetTime( currentTime, currentCentiSeconds );
    }

    bool HAL::TimeIsValid()
    {
        if ( MockHAL::pRTCDriver == nullptr )
        {
            return false;
        }
        return MockHAL::pRTCDriver->Status() == ErrorOK;
    }


    // Stub HAL::SetConstantCurrent
    bool HAL::SetConstantCurrent( HWMap::ConstantCurrentChannel channel, uint16_t currentmA )
    {
        if ( channel < MockHAL::ConstantCurrentChannelCount )
        {
            MockHAL::ConstantCurrents[channel] = currentmA;
            return true;
        }
        return false;
    }

    // Needs an instantiated uPDriver - this can be achieved by adding 'MockuPDriver.mock.cpp' to your Unit Test Project
    void HAL::Reset( HamJet::Types::HJTypes::ResetType resetType)
    {
        if ( auto* puP = uPDriver::GetInstance();
             puP != nullptr )
        {
            puP->Reset( resetType );
        }
    }

}
// namespace HamJet::Drivers
