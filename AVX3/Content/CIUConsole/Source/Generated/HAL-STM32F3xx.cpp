/// HAL configuration for STM32F3xx processors
///
/// STM32F3xx HAL implementation for the main micro on CIU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-STM32F3xx.cpp.tmpl -o Source/Generated/HAL-STM32F3xx.cpp ../../Platform/HJHardwareDefinitions/CIUmainF303h100HAL.xml Source/CIUmainF303h100HALoverride.xml
///


// Includes
#include <stdint.h>
#include "HWMap.h"
#include "HJDataUtilities/DataHelpers.h"


#include "HJHAL/Extensions/STM32F3xxuPDriver.h"
#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F3xxADCDriver.h"
#include "HJHAL/Extensions/STM32F3xxBlockingI2CMasterDriver.h"
#include "HJHAL/Extensions/STM32F3xxDMAedSPIMasterDriver.h"
#include "HJHAL/Extensions/STM32F3xxBlockingSPIMasterDriver.h"
#include "HJHAL/Extensions/STM32F3xxCANDriver.h"
#include "HJHAL/Extensions/STM32F3xxGPIODriver.h"
#include "HJHAL/Extensions/STM32F3xxPulseOutDriver.h"
#include "HJHAL/Extensions/STM32F3xxPWMDriver.h"
#include "HJHAL/Extensions/STM32F3xxUSARTDriver.h"
#include "HJHAL/Extensions/STM32F3xxRTCDriver.h"


#include "HJHAL/AD514xPotentiometerDriver.h"
#include "HJHAL/AD575xAACDriver.h"
#include "HJHAL/AD5623RDACDriver.h"
#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "HJHAL/PCA9655EGPIODriver.h"
#include "HJHAL/TLC5971PWMDriver.h"
#include "HJHAL/MLX90316ADCDriver.h"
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
const uint32_t HAL::_naacs =  0;
AACDriver* HAL::_pAAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nadcs =  4;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 1;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 0;
RingDriver* HAL::_pRing[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ndacs =  0;
DACDriver* HAL::_pDAC[1];    // Really '0' but we can't have a zero-size array


// There is no STM32F3xx EthernetDriver yet - implement as needed...
const uint32_t HAL::_nethernets = 0;
EthernetDriver* HAL::_pEthernet[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 5;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{
    0, // GPIOA
    1, // GPIOB
    2, // GPIOC
    3, // GPIOD
    5, // GPIOF
};
const uint32_t HAL::_ngpss = 0;
GPSDriver* HAL::_pGPS[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ni2cs = 0;
I2CMasterDriver* HAL::_pI2C[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nimus = 0;
IMUDriver* HAL::_pIMU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnils = 0;
NILDriver* HAL::_pNIL[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnvs = 1;
NVDriver* HAL::_pNV[HAL::_nnvs];
const uint32_t HAL::_npotentiometers = 0;
PotentiometerDriver* HAL::_pPotentiometer[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npulseins = 0;
PulseInDriver* HAL::_pPulseIn[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npulseouts = 0;
PulseOutDriver* HAL::_pPulseOut[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npwms = 1;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc = nullptr;
const uint32_t HAL::_nspis = 3;
SPIMasterDriver* HAL::_pSPI[HAL::_nspis];
const uint32_t HAL::_nusarts = 3;
USARTDriver* HAL::_pUSART[HAL::_nusarts];
const uint32_t HAL::_ngraphics = 0;
GraphicsDriver* HAL::_pGraphic[1];    // Really '0' but we can't have a zero-size array


// Class Implementation


/// HAL H/W Initialisation - Order is:
///     - uPClockDriver
///     - uPDriver
///     - uP Internal RTC
///     - uP Internal ADCs
///     - uP Internal PWMs
///     - uP Internal PulseOuts
///     - uP Internal PulseIns
///     - uP Internal SPIs
///     - uP Internal GPIOs
///     - uP Internal Captures
///     - uP Internal ExternalInterrupts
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
    //                  SYSCLK,	HCLK,	PCLK1,	PCLK2,	ADC12CLK,	ADC34CLK
    uint32_t freqs[] = { 72000000, 72000000, 36000000, 72000000, 72000000, 72000000 };
    static STM32F3xxuPClockDriver clockDriver(24000000, false, freqs, NUM_ELEMS(freqs));
    static STM32F3xxuPDriver uPBase( STM32F3xxuPDriver::Port::TIM2, ENABLE_DEBUG, Voltage::FromConstant( 3.3 ) );
    _puPBase = &uPBase;
    static STM32F3xxRTCDriver rtc(24000000);
    _prtc = &rtc;
    // Do the uP internal peripherals FIRST!!! BEFORE we connect their pins to them.
    // EXCEPT FOR THE CAN, USART, & I2C DRIVERS - there's a wee problem with them - ask WLF...
    // This way the pins get their initial state set by the peripheral we connect
    // them to. See the note below...
    {
        // STM32F3xx ADC Drivers


        // Sampling time: 72 MHz, 614 prescale: 614/72000000 = 0.000008528
        static STM32F3xxADCDriver adc1( STM32F3xxADCDriver::Port::ADC1, 8528 );
        // Sampling time: 72 MHz, 614 prescale: 614/72000000 = 0.000008528
        static STM32F3xxADCDriver adc2( STM32F3xxADCDriver::Port::ADC2, 8528 );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::ADC2] = &adc2;
    }
    {
        // STM32F3xx PWM Drivers


    }
    {
        // STM32F3xx SPI Drivers


        SPIMasterDriver::Config spi1Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode1
            + SPIMasterDriver::Config::HalfDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F3xxBlockingSPIMasterDriver spi1(STM32F3xxBlockingSPIMasterDriver::Port::SPI1, 281250, spi1Config);
        SPIMasterDriver::Config spi2Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode1
            + SPIMasterDriver::Config::HalfDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F3xxBlockingSPIMasterDriver spi2(STM32F3xxBlockingSPIMasterDriver::Port::SPI2, 281250, spi2Config);
        SPIMasterDriver::Config spi3Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F3xxDMAedSPIMasterDriver spi3(STM32F3xxDMAedSPIMasterDriver::Port::SPI3, 18000000, spi3Config);
        _pSPI[(uint32_t)HWMap::SPIPort::Mag1] = &spi1;
        _pSPI[(uint32_t)HWMap::SPIPort::Mag2] = &spi2;
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi3;
    }
    {
        // STM32F3xx GPIO Drivers
        // For the STM32F1xx, if software configured a GPIO pin as Alternate Function
        // Output, but the peripheral was not activated, the pin's output state was not
        // specified. We are assuming the same for the STM32F3xx - although the Reference
        // Manual does not state it directly.
        // So we do these AFTER all the micro's internal peripherals, BUT before
        // any External ones that may need working SPI/I2C etc...


        GPIODriver::Config gpioaConfig[] = {
            // GPIOA0 = MICRO_CTS
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOA1 = MICRO_RTS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOA2 = MICRO_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA3 = MICRO_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullUp + GPIODriver::Config::InitialLow ),
            // GPIOA4 = MAG1_SS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOA5 = MAG1_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA7 = MAG1_SDIO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA8 = MCO (Don't enable MCO by default, for testing only. When configured as MCO = Alternate; Pull-None; Push-Pull; High Speed)
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA11 = XBUS_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::PullUp ),
            // GPIOA12 = XBUS_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA13 = JTAG_TMS
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullUp ),
            // GPIOA14 = JTAG_TCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::PullDown ),
            // GPIOA15 = JTAG_TDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::PullUp ),
        };
        static STM32F3xxGPIODriver gpioa(STM32F3xxGPIODriver::Port::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig));
        GPIODriver::Config gpiobConfig[] = {
            // GPIOB0 = LED_CTRL
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOB1 = LED_REQ
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOB2 = PWR_STAT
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
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullUp ),
            // GPIOB8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB10 = LED_SDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB11 = LED_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOB12 = LED_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB13 = MAG2_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB14 = MAG2_SS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOB15 = MAG2_SDIO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
        };
        static STM32F3xxGPIODriver gpiob(STM32F3xxGPIODriver::Port::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig));
        GPIODriver::Config gpiocConfig[] = {
            // GPIOC0 = MON_48V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC1 = MON_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC2 = MON_5VS
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC3 = BTN3
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC4 = BTN1
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC5 = BTN2
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOC7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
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
        static STM32F3xxGPIODriver gpioc(STM32F3xxGPIODriver::Port::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig));
        GPIODriver::Config gpiodConfig[] = {
            // GPIOD0
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD2 = MEM_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD3
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD5
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static STM32F3xxGPIODriver gpiod(STM32F3xxGPIODriver::Port::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig));
        GPIODriver::Config gpiofConfig[] = {
            // GPIOF0 = OSC_IN
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOF1 = OSC_OUT
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF3
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF5
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static STM32F3xxGPIODriver gpiof(STM32F3xxGPIODriver::Port::GPIOF, gpiofConfig, NUM_ELEMS(gpiofConfig));
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOF] = &gpiof;
    }
    // Need to do CAN AFTER the GPIO as otherwise the peripheral can struggle
    // to initialise itself - apparently it needs the Rx Pin pre-configured so
    // it can properly sense the bus...
    {
        // STM32F3xx CAN Drivers


        // Schematic name XBUS
        static Blocking::Event canRx = pEventGroup->MakeEvent();
        static Blocking::Event canTx = pEventGroup->MakeEvent();
        CANDriver::Config canConfig = (CANDriver::Config)(CANDriver::Config::SendOrderPriority);
        static STM32F3xxCANDriver::RawCANFrameQueue<24> canQueue;
        static STM32F3xxCANDriver can(&canRx, &canTx, 250000, canQueue, canConfig);
        _pCAN[(uint32_t)HWMap::CANPort::Cross] = &can;
    }
    // Need to do UART AFTER the GPIO as otherwise the peripheral can receive
    // false data due to a floating receive pin.
    {
        // STM32F3xx USART Drivers
        static Blocking::Event usart1Rx = pEventGroup->MakeEvent();
        USARTDriver::Config usart1Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart1RxBuffer;
        static Collections::ByteMinQueue<256> usart1TxBuffer;
        static STM32F3xxUSARTDriver usart1(STM32F3xxUSARTDriver::Port::USART1,
            &usart1Rx,
            460800,
            usart1RxBuffer,
            usart1TxBuffer,
            usart1Config);
        // Schematic name MICRO
        static Blocking::Event usart2Rx = pEventGroup->MakeEvent();
        USARTDriver::Config usart2Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart2RxBuffer;
        static Collections::ByteMinQueue<256> usart2TxBuffer;
        static STM32F3xxUSARTDriver usart2(STM32F3xxUSARTDriver::Port::USART2,
            &usart2Rx,
            1000000,
            usart2RxBuffer,
            usart2TxBuffer,
            usart2Config);
        static Blocking::Event usart3Rx = pEventGroup->MakeEvent();
        USARTDriver::Config usart3Config = (USARTDriver::Config)(USARTDriver::Config::SynchronousMode
            + USARTDriver::Config::TxOnlySimplex
            + USARTDriver::Config::ClockMode0
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::ClockLastBit
            + USARTDriver::Config::MSBitFirst);
        static Collections::ByteMinQueue<256> usart3RxBuffer;
        static Collections::ByteMinQueue<256> usart3TxBuffer;
        static STM32F3xxUSARTDriver usart3(STM32F3xxUSARTDriver::Port::USART3,
            &usart3Rx,
            100000,
            usart3RxBuffer,
            usart3TxBuffer,
            usart3Config);
        _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart1;
        _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart2;
        _pUSART[(uint32_t)HWMap::USARTPort::LED] = &usart3;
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


        static MLX90316ADCDriver mlx90316adc2( *_pSPI[(uint32_t)HWMap::SPIPort::Mag1], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputMAG1_SS )],
            GPIOGetPinNum( HWMap::OutputPin::OutputMAG1_SS ) );
        static MLX90316ADCDriver mlx90316adc3( *_pSPI[(uint32_t)HWMap::SPIPort::Mag2], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputMAG2_SS )],
            GPIOGetPinNum( HWMap::OutputPin::OutputMAG2_SS ) );
        _pADC[(uint32_t)HWMap::ADCPort::MagADC0] = &mlx90316adc2;
        _pADC[(uint32_t)HWMap::ADCPort::MagADC1] = &mlx90316adc3;
    }
    {
        // External PWM Drivers


        static TLC5971PWMDriver leddriver(_pUSART[(uint32_t)HWMap::USARTPort::LED], _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputLED_EN)], GPIOGetPinNum(HWMap::OutputPin::OutputLED_EN), 1);
        _pPWM[(uint32_t)HWMap::PWMPort::LEDDriver] = &leddriver;
    }
}
