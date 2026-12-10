/// Stub of the Hardware Abstraction Layer interface.
/// Manages hardware initialisation and provides a generic interface to the
/// instantiated uP-specific hardware Drivers.
///
/// @file   HAL.stub.cpp
/// @date   16/05/2016
///

// Includes
#include <stdint.h>

#include "HJHAL/HAL.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE;
using namespace HamJet::Drivers;


// Defines & Macros

// Types

// External data

// Local data

// External Functions

// Local Functions

// Class Implementation

namespace HamJet {
namespace Drivers
{

//=========================================================================
// HAL::Init()
// The HAL::Init() function is not provided here. It is expected to be
// provided by the Application consuming this library (and is usually
// generated auto-magically.)
// It should initialise all the uP Hardware, and set up the HAL pointers
// to the Driver instances.
//=========================================================================


bool HAL::ReadPin( HWMap::InputPin pin, bool& reading, bool senseAware /*=false*/ )
{
    (void)pin;
    (void)senseAware;
    reading = false;
    return true;
}

bool HAL::WritePin( HWMap::OutputPin pin, bool active, bool senseAware /*=false*/ )
{
    (void)pin;
    (void)active;
    (void)senseAware;
    return true;
}

bool HAL::TogglePin( HWMap::OutputPin pin )
{
    (void)pin;
    return true;
}

bool HAL::EnableAAC( HWMap::AACChannel channel, bool enable )
{
    (void)channel;
    (void)enable;
    return true;
}

void HAL::FlushAllAACs()
{
}

bool HAL::ReadADCBurst( HWMap::ADCChannel channel, int32_t* preadings, uint16_t count )
{
    (void)channel;
    (void)preadings;
    (void)count;
    return false;
}

uint16_t HAL::DenormaliseADCReading( HWMap::ADCChannel channel, int32_t reading )
{
    (void)channel;
    return (uint16_t)reading;
}

bool HAL::SetPWMFrequency( HWMap::PWMChannel channel, uint32_t hertz )
{
    (void)channel;
    (void)hertz;
    return true;
}

bool HAL::SetPWMDutyCycle( HWMap::PWMChannel channel, uint16_t dutyCycle )
{
    (void)channel;
    (void)dutyCycle;
    return true;
}

bool HAL::EnablePWM( HWMap::PWMChannel channel, bool enable )
{
    (void)channel;
    (void)enable;
    return true;
}

bool HAL::SetConstantCurrent(HWMap::ConstantCurrentChannel channel, uint16_t milliamps)
{
    (void)channel;
    (void)milliamps;
    return true;
}

bool HAL::FlushAllPWMs()
{
    return true;
}

void HAL::FeedWatchdog()
{
}

void HAL::WritePinOnWarmReset( HWMap::OutputPin pin, bool active, bool senseAware /*=false*/ )
{
    (void)pin;
    (void)active;
    (void)senseAware;
}

HamJet::Drivers::GPIODriver* HAL::GPIOPort( HWMap::GPIOPort port )
{
    (void)port;
    return 0;
}

HamJet::Drivers::ADCDriver* HAL::ADCPort( HWMap::ADCPort port )
{
    (void)port;
    return nullptr;
}

HamJet::Drivers::CANDriver* HAL::CANPort( HWMap::CANPort port )
{
    (void)port;
    return nullptr;
}

HamJet::Drivers::USARTDriver* HAL::USARTPort( HWMap::USARTPort port )
{
    (void)port;
    return nullptr;
}

HamJet::Drivers::SPIMasterDriver* HAL::SPIPort( HWMap::SPIPort port )
{
    (void)port;
    return nullptr;
}

HamJet::Drivers::I2CMasterDriver* HAL::I2CPort( HWMap::I2CPort port )
{
    (void)port;
    return nullptr;
}

HamJet::Drivers::NILDriver* HAL::NILPort( HWMap::NILPort port )
{
    (void)port;
    return nullptr;
}

HamJet::Drivers::PWMDriver* HAL::PWMPort( HWMap::PWMPort port )
{
    (void)port;
    return nullptr;
}

HamJet::Drivers::ConstantCurrentDriver* HAL::ConstantCurrentDevice(HWMap::ConstantCurrentDevice device)
{
    (void)device;
    return nullptr;
}

void* HAL::FindPort( uint32_t port, const uint32_t& nports, void** pports )
{
    (void)port;
    (void)nports;
    (void)pports;
    return nullptr;
}

} // namespace Drivers
} // namespace HamJet
