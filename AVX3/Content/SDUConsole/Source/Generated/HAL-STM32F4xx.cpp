/// HAL configuration for STM32F4xx processors
///
/// STM32F4xx HAL implementation for the main micro on SDU hardware.
///
/// Override:
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/HALGen/Source/HALGen.py
/// XML Model:
///     BuildTools/CodeGen/HALGen/Source/HALModel.py
/// Generator Command Line:
///     -t ../../Platform/HJHAL/Templates/HAL-STM32F4xx.cpp.tmpl -o Source/Generated/HAL-STM32F4xx.cpp ../../Platform/HJHardwareDefinitions/SDUmainF405h100HAL.xml Source/SDUmainF405h100HALoverride.xml
///


// Includes
#include <stdint.h>
#include "HWMap.h"
#include "HJDataUtilities/DataHelpers.h"


#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F4xxADCDriver.h"
#include "HJHAL/Extensions/STM32F4xxDMAedSPIMasterDriver.h"
#include "HJHAL/Extensions/STM32F4xxCANDriver.h"
#include "HJHAL/Extensions/STM32F4xxCANRingDriver.h"
#include "HJHAL/Extensions/STM32F4xxCANBridgedRingDriver.h"


#include "HJHAL/Extensions/STM32F4xxGPIODriver.h"
#include "HJHAL/Extensions/STM32F4xxPWMDriver.h"
#include "HJHAL/Extensions/STM32F4xxUSARTDriver.h"
#include "HJHAL/Extensions/STM32F4xxRTCDriver.h"
#include "HJHAL/Extensions/STM32F4xxDMAedRxUSARTDriver.h"


#include "HJHAL/AD514xPotentiometerDriver.h"
#include "HJHAL/AD575xAACDriver.h"
#include "HJHAL/AD5623RDACDriver.h"
#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "HJHAL/PCA9655EGPIODriver.h"
#include "HJHAL/TLC5971PWMDriver.h"
#include "HJHAL/FRAMNVDriver.h"
#include "HJHAL/MB85RSxxxFRAMNVDriver.h"


using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
// Defines and Macros
#ifdef DEBUG
#define ENABLE_DEBUG true
#else
#define ENABLE_DEBUG false
#endif
// Local Data


uPDriver* HAL::_puPBase;
const uint32_t HAL::_naacs = 0;
AACDriver* HAL::_pAAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nadcs = 2;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 3;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 0;
RingDriver* HAL::_pRing[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nCaptures = 0;
CaptureDriver* HAL::_pCapture[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nConstantCurrents = 0;
ConstantCurrentDriver* HAL::_pConstantCurrents[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ndacs = 0;
DACDriver* HAL::_pDAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nethernets = 0;
EthernetDriver* HAL::_pEthernet[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 5;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{
    0, // GPIOA
    1, // GPIOB
    2, // GPIOC
    3, // GPIOD
    4, // GPIOE
};
const uint32_t HAL::_ngpss = 0;
GPSDriver* HAL::_pGPS[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ni2cs = 0;
I2CMasterDriver* HAL::_pI2C[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nimus = 0;
IMUDriver* HAL::_pIMU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnils = 2;
NILDriver* HAL::_pNIL[HAL::_nnils];
const uint32_t HAL::_nnvs = 1;
NVDriver* HAL::_pNV[HAL::_nnvs];
const uint32_t HAL::_npotentiometers = 0;
PotentiometerDriver* HAL::_pPotentiometer[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npulseins = 0;
PulseInDriver* HAL::_pPulseIn[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npulseouts = 0;
PulseOutDriver* HAL::_pPulseOut[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npwms = 2;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 1;
SPIMasterDriver* HAL::_pSPI[HAL::_nspis];
const uint32_t HAL::_nusarts = 5;
USARTDriver* HAL::_pUSART[HAL::_nusarts];
const uint32_t HAL::_ngraphics = 0;
GraphicsDriver* HAL::_pGraphic[1];    // Really '0' but we can't have a zero-size array


// Global data


// External Functions


// Local Functions


// Class Implementation


/// HAL H/W Initialisation - Order is:
///     - uPClockDriver
///     - uPDriver
///     - uP Internal RTC
///     - uP Internal ADCs
///     - uP Internal PWMs
///     - uP Internal PulseIns
///     - uP Internal PulseOuts
///     - uP Internal SPIs
///     - uP Internal GPIOs
///     - uP Internal Captures
///     - uP Internal ExternalInterrupts
///     - uP Internal Ethernets
///     - uP Internal I2Cs
///     - uP Internal CANs
///     - CAN Over Rings (uses uP Internal CANs)
///     - uP Internal USARTs
///     - NIL Over USARTs
///     - CAN Over NILs
///     - External GPIOs
///     - External NVs
///     - External ADCs
///     - External VRUs
///     - External DACs
///     - External AACs
///     - External ConstantCurrents
///     - External PWMs
///     - External Potentiometers
///     - External GPSs
///
void HAL::Init( Blocking::EventGroup* pEventGroup )
{
    //                  SYSCLK,	HCLK,	PCLK1,	PCLK2,	ADCCLK
    uint32_t freqs[] = { 72000000, 72000000, 36000000, 72000000, 36000000 };
    static STM32F4xxuPClockDriver clockDriver(24000000, false, freqs, NUM_ELEMS(freqs));
    static STM32F4xxuPDriver uPBase( STM32F4xxuPDriver::Port::TIM2, ENABLE_DEBUG, Voltage::FromConstant( 3.3 ) );
    _puPBase = &uPBase;
    // Do the uP internal peripherals FIRST!!! BEFORE we connect their pins to them.
    // EXCEPT FOR THE CAN, USART, & I2C DRIVERS - there's a wee problem with them - ask WLF...
    // This way the pins get their initial state set by the peripheral we connect
    // them to. See the note below...


    static STM32F4xxRTCDriver rtc(24000000);
    _prtc = &rtc;
    {
        // STM32F4xx ADC Drivers


        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static STM32F4xxADCDriver adc1( STM32F4xxADCDriver::Port::ADC1, 13667 );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static STM32F4xxADCDriver adc2( STM32F4xxADCDriver::Port::ADC2, 13667 );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::ADC2] = &adc2;
    }
    {
        // STM32F4xx PWM Drivers


        static STM32F4xxPWMDriver tim4(STM32F4xxPWMDriver::Port::TIM4, 8, 0);
        _pPWM[(uint32_t)HWMap::PWMPort::TIM4] = &tim4;
    }
    {
        // STM32F4xx SPI Drivers


        SPIMasterDriver::Config spi3Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxDMAedSPIMasterDriver spi3(STM32F4xxDMAedSPIMasterDriver::Port::SPI3, 18000000, spi3Config);
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi3;
    }
    {
        // STM32F4xx GPIO Drivers
        // For the STM32F1xx, if software configured a GPIO pin as Alternate Function
        // Output, but the peripheral was not activated, the pin's output state was not
        // specified. We are assuming the same for the STM32F4xx - although the Reference
        // Manual does not state it directly.
        // So we do these AFTER all the micro's internal peripherals, BUT before
        // any External ones that may need working SPI/I2C etc...


        GPIODriver::Config gpioaConfig[] = {
            // GPIOA0 = U_API_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA1 = U_API_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::PullUp ),
            // GPIOA2 = BTN9
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA3 = BTN8
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA4 = BTN7
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA5 = BTN6
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA6 = BEEP_I
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA8 = MCO (Don't enable MCO by default, for testing only. When configured as MCO = Alternate; Pull-None; Push-Pull; High Speed)
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA11 = XBUS_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::PullNone ),
            // GPIOA12 = XBUS_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA13 = JTAG_TMS
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullUp ),
            // GPIOA14 = JTAG_TCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::PullDown ),
            // GPIOA15 = JTAG_TDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpioa(STM32F4xxGPIODriver::Port::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig));
        GPIODriver::Config gpiobConfig[] = {
            // GPIOB0 = MON_48V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOB1 = MON_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOB2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOB3 = JTAG_TDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullNone ),
            // GPIOB4 = JTAG_TRST
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::PullUp ),
            // GPIOB5 = DBG_GPIO
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOB6 = DBG_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB7 = DBG_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullNone ),
            // GPIOB8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpiob(STM32F4xxGPIODriver::Port::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig));
        GPIODriver::Config gpiocConfig[] = {
            // GPIOC0 = MON_5VS
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC1 = BTN3
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC2 = BTN1
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC3 = BTN2
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC4 = BTN5
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC5 = BTN4
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC6 = COM_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC7 = COM_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::PullUp ),
            // GPIOC8 = MEM_HOLD
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOC9 = MEM_WP
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC10 = MEM_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOC11 = MEM_SDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::PullUp ),
            // GPIOC12 = MEM_SDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOC13 = BNOTA
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOC14 = LED_GREEN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC15 = LED_RED
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
        };
        static STM32F4xxGPIODriver gpioc(STM32F4xxGPIODriver::Port::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig));
        GPIODriver::Config gpiodConfig[] = {
            // GPIOD0 = MEM_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD3
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD5 = LED_SDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD7 = LED_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD8 = MICRO_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD9 = MICRO_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD13 = BEEP_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD14 = BEEP_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD15 = BEEP_VOL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
        };
        static STM32F4xxGPIODriver gpiod(STM32F4xxGPIODriver::Port::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig));
        GPIODriver::Config gpioeConfig[] = {
            // GPIOE0
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE3
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE5
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE7 = LED_REQ
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE8 = LED_CTRL
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOE9 = LED_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpioe(STM32F4xxGPIODriver::Port::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig));
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
    }
    // Need to do CAN AFTER the GPIO as otherwise the peripheral can struggle
    // to initialise itself - apparently it needs the Rx Pin pre-configured so
    // it can properly sense the bus...
    {
        // STM32F4xx CAN Drivers


        // Schematic name XBUS
        static Blocking::Event can1Rx = pEventGroup->MakeEvent();
        static Blocking::Event can1Tx = pEventGroup->MakeEvent();
        CANDriver::Config can1Config = (CANDriver::Config)(CANDriver::Config::SendOrderPriority);
        static STM32F4xxCANDriver::RawCANFrameQueue<24> can1Queue;
        static STM32F4xxCANDriver can1(STM32F4xxCANDriver::Port::CAN1, &can1Rx, &can1Tx, 250000, can1Queue, can1Config);
        _pCAN[(uint32_t)HWMap::CANPort::Cross] = &can1;
    }
    // Need to do UART AFTER the GPIO as otherwise the peripheral can receive
    // false data due to a floating receive pin.
    {
        // STM32F4xx USART Drivers
        static Blocking::Event usart1Rx = pEventGroup->MakeEvent();
        USARTDriver::Config usart1Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart1RxBuffer;
        static Collections::ByteMinQueue<256> usart1TxBuffer;
        static STM32F4xxUSARTDriver usart1(STM32F4xxUSARTDriver::Port::USART1,
            &usart1Rx,
            460800,
            usart1RxBuffer,
            usart1TxBuffer,
            usart1Config);
        USARTDriver::Config usart2Config = (USARTDriver::Config)(USARTDriver::Config::SynchronousMode
            + USARTDriver::Config::TxOnlySimplex
            + USARTDriver::Config::ClockMode0
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::ClockLastBit
            + USARTDriver::Config::MSBitFirst);
        static Collections::ByteMinQueue<256> usart2RxBuffer;
        static Collections::ByteMinQueue<256> usart2TxBuffer;
        static STM32F4xxDMAedRxUSARTDriver usart2(STM32F4xxUSARTDriver::Port::USART2,
            1000000,
            usart2RxBuffer,
            usart2TxBuffer,
            usart2Config);
        // Schematic name MICRO
        static Blocking::Event usart3Rx = pEventGroup->MakeEvent();
        USARTDriver::Config usart3Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart3RxBuffer;
        static Collections::ByteMinQueue<256> usart3TxBuffer;
        static STM32F4xxUSARTDriver usart3(STM32F4xxUSARTDriver::Port::USART3,
            &usart3Rx,
            1000000,
            usart3RxBuffer,
            usart3TxBuffer,
            usart3Config);
        // Schematic name API
        USARTDriver::Config uart4Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> uart4RxBuffer;
        static Collections::ByteMinQueue<256> uart4TxBuffer;
        static STM32F4xxDMAedRxUSARTDriver uart4(STM32F4xxUSARTDriver::Port::UART4,
            1000000,
            uart4RxBuffer,
            uart4TxBuffer,
            uart4Config);
        // Schematic name COM
        USARTDriver::Config usart6Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart6RxBuffer;
        static Collections::ByteMinQueue<256> usart6TxBuffer;
        static STM32F4xxDMAedRxUSARTDriver usart6(STM32F4xxUSARTDriver::Port::USART6,
            1000000,
            usart6RxBuffer,
            usart6TxBuffer,
            usart6Config);
        _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart1;
        _pUSART[(uint32_t)HWMap::USARTPort::LED] = &usart2;
        _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart3;
        _pUSART[(uint32_t)HWMap::USARTPort::APIMicroLink] = &uart4;
        _pUSART[(uint32_t)HWMap::USARTPort::COMMicroLink] = &usart6;
    }
    {
        // NIL over USART Drivers


        static NILOverUSARTDriver nilOverUART4(_pUSART[(uint32_t)HWMap::USARTPort::APIMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::APIMicroLink] = &nilOverUART4;
        static NILOverUSARTDriver nilOverUSART6(_pUSART[(uint32_t)HWMap::USARTPort::COMMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::COMMicroLink] = &nilOverUSART6;
    }
    {
        // CAN over NIL Drivers


        static CANOverNILDriver canOverNIL1(_pNIL[(uint32_t)HWMap::NILPort::APIMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::APIMicroLink] = &canOverNIL1;
        static CANOverNILDriver canOverNIL2(_pNIL[(uint32_t)HWMap::NILPort::COMMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::COMMicroLink] = &canOverNIL2;
    }
    {
        // External Non-Volatile Storage Drivers


        static MB85RSxxxFRAMNVDriver framnv0(131072, *_pSPI[(uint32_t)HWMap::SPIPort::Mem],
            *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputMEM_CS)], GPIOGetPinNum(HWMap::OutputPin::OutputMEM_CS),
            *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputMEM_WP)], GPIOGetPinNum(HWMap::OutputPin::OutputMEM_WP));
        _pNV[(uint32_t)HWMap::NVPort::FRAM] = &framnv0;
    }
    {
        // External ADC Drivers


    }
    {
        // External PWM Drivers


        static TLC5971PWMDriver leddriver(_pUSART[(uint32_t)HWMap::USARTPort::LED], _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputLED_EN)], GPIOGetPinNum(HWMap::OutputPin::OutputLED_EN), 1);
        _pPWM[(uint32_t)HWMap::PWMPort::LEDDriver] = &leddriver;
    }
}
