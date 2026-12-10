/// HAL configuration for STM32F4xx processors
///
/// STM32F4xx HAL implementation for the main micro on LCU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-STM32F4xx.cpp.tmpl -o Source/Generated/HAL-STM32F4xx.cpp ../../Platform/HJHardwareDefinitions/LCUmainF405h100HAL.xml Source/LCUmainF405h100HALoverride.xml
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
#include "HJHAL/FT810GraphicsDriver.h"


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


const uint32_t HAL::_ncans = 2;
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


const uint32_t HAL::_npwms = 1;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 2;
SPIMasterDriver* HAL::_pSPI[HAL::_nspis];
const uint32_t HAL::_nusarts = 4;
USARTDriver* HAL::_pUSART[HAL::_nusarts];
const uint32_t HAL::_ngraphics = 1;
GraphicsDriver* HAL::_pGraphic[HAL::_ngraphics];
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


    }
    {
        // STM32F4xx SPI Drivers


        SPIMasterDriver::Config spi2Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxDMAedSPIMasterDriver spi2(STM32F4xxDMAedSPIMasterDriver::Port::SPI2, 18000000, spi2Config);
        // Schematic name L
        SPIMasterDriver::Config spi3Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxDMAedSPIMasterDriver spi3(STM32F4xxDMAedSPIMasterDriver::Port::SPI3, 4500000, spi3Config);
        _pSPI[(uint32_t)HWMap::SPIPort::MEM] = &spi2;
        _pSPI[(uint32_t)HWMap::SPIPort::LCD] = &spi3;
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
            // GPIOA0 = BTN13 (Astern button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA1 = BTN12 (Alarm button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA2 = BTN11 (Port button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA3 = BTN10 (Gearbox button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA4 = BTN9 (Starboard button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA5 = BTN6 (RPM + button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA6 = BTN5 (Local button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA7 = BTN3 (LCD esc button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA9 = TX_A
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA10 = RX_A
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullNone ),
            // GPIOA11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA13 = JTAG_TMS
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullUp ),
            // GPIOA14 = JTAG_TCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullDown ),
            // GPIOA15 = JTAG_TDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpioa(STM32F4xxGPIODriver::Port::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig));
        GPIODriver::Config gpiobConfig[] = {
            // GPIOB0 = BTN4 (LCD enter button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOB1 = BTN7 (LCD up arrow button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOB2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOB3 = JTAG_TDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullNone ),
            // GPIOB4 = JTAG_TRST
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullUp ),
            // GPIOB5
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB7 = DBG_GPIO
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOB8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB10 = MEM_HOLD
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOB11 = MEM_HOLD_WP
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOB12 = MEM_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOB13 = MEM_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOB14 = MEM_SDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullNone ),
            // GPIOB15 = MEM_SDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
        };
        static STM32F4xxGPIODriver gpiob(STM32F4xxGPIODriver::Port::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig));
        GPIODriver::Config gpiocConfig[] = {
            // GPIOC0 = MON_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC1 = MON_BKLIGHT
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC2 = MON_24V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC3 = BTN1 (LCD down arrow button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC4 = BTN8 (Ahead button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC5 = BTN2 (RPM - button)
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC6 = TX_B
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC7 = RX_B
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::PullUp ),
            // GPIOC8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOC9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOC10 = L_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC11 = L_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::PullNone ),
            // GPIOC12 = L_MOSI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC13 = BNOTA
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOC14 = LED_GREEN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOC15 = LED_RED
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static STM32F4xxGPIODriver gpioc(STM32F4xxGPIODriver::Port::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig));
        GPIODriver::Config gpiodConfig[] = {
            // GPIOD0 = L_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD3
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD5 = DBG_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD6 = DBG_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullUp ),
            // GPIOD7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD8 = LED_SDI_1
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD9 = LED_SDI_OUT
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullNone ),
            // GPIOD10 = LED_SCK_1
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD11 = LED_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpiod(STM32F4xxGPIODriver::Port::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig));
        GPIODriver::Config gpioeConfig[] = {
            // GPIOE0
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE1 = LCD_LD_E
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE3 = LCD_RST
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE4 = LCD_PWR_E
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE5 = LD_SHDN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE8 = BEEP_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE9 = LD_INT
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE13 = BKLIGHT_E
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE14 = 5V_GD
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
    // Need to do UART AFTER the GPIO as otherwise the peripheral can receive
    // false data due to a floating receive pin.
    {
        // STM32F4xx USART Drivers
        // Schematic name A
        USARTDriver::Config usart1Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart1RxBuffer;
        static Collections::ByteMinQueue<256> usart1TxBuffer;
        static STM32F4xxDMAedRxUSARTDriver usart1(STM32F4xxUSARTDriver::Port::USART1,
            1000000,
            usart1RxBuffer,
            usart1TxBuffer,
            usart1Config);
        static Blocking::Event usart2Rx = pEventGroup->MakeEvent();
        USARTDriver::Config usart2Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart2RxBuffer;
        static Collections::ByteMinQueue<256> usart2TxBuffer;
        static STM32F4xxUSARTDriver usart2(STM32F4xxUSARTDriver::Port::USART2,
            &usart2Rx,
            460800,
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
        static STM32F4xxUSARTDriver usart3(STM32F4xxUSARTDriver::Port::USART3,
            &usart3Rx,
            100000,
            usart3RxBuffer,
            usart3TxBuffer,
            usart3Config);
        // Schematic name B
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
        _pUSART[(uint32_t)HWMap::USARTPort::PCUMainAMicroLink] = &usart1;
        _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart2;
        _pUSART[(uint32_t)HWMap::USARTPort::LED] = &usart3;
        _pUSART[(uint32_t)HWMap::USARTPort::PCUMainBMicroLink] = &usart6;
    }
    {
        // NIL over USART Drivers


        static NILOverUSARTDriver nilOverUSART1(_pUSART[(uint32_t)HWMap::USARTPort::PCUMainAMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::PCUMainAMicroLink] = &nilOverUSART1;
        static NILOverUSARTDriver nilOverUSART6(_pUSART[(uint32_t)HWMap::USARTPort::PCUMainBMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::PCUMainBMicroLink] = &nilOverUSART6;
    }
    {
        // CAN over NIL Drivers


        static CANOverNILDriver canOverNIL1(_pNIL[(uint32_t)HWMap::NILPort::PCUMainAMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::PCUMainAMicroLink] = &canOverNIL1;
        static CANOverNILDriver canOverNIL2(_pNIL[(uint32_t)HWMap::NILPort::PCUMainBMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::PCUMainBMicroLink] = &canOverNIL2;
    }
    {
        // External Non-Volatile Storage Drivers


        static MB85RSxxxFRAMNVDriver framnv0(131072, *_pSPI[(uint32_t)HWMap::SPIPort::MEM],
            *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputMEM_CS)], GPIOGetPinNum(HWMap::OutputPin::OutputMEM_CS),
            *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputMEM_HOLD_WP)], GPIOGetPinNum(HWMap::OutputPin::OutputMEM_HOLD_WP));
        _pNV[(uint32_t)HWMap::NVPort::FRAM] = &framnv0;
    }
    {
        // External ADC Drivers


    }
    {
        // External Graphic Drivers


        if ( ( _pSPI[(uint32_t)HWMap::SPIPort::LCD] != nullptr ) &&
            ( _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputLCD_LD_E)] != nullptr ) &&
            ( _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputL_CS)] != nullptr ) &&
            ( _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputLD_SHDN)] != nullptr ) )
        {
            static FT810GraphicsDriver ft810GraphicsDriver0( *_pSPI[(uint32_t)HWMap::SPIPort::LCD],
                *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputLCD_LD_E)], GPIOGetPinNum(HWMap::OutputPin::OutputLCD_LD_E),
                *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputL_CS)], GPIOGetPinNum(HWMap::OutputPin::OutputL_CS),
                *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputLD_SHDN)], GPIOGetPinNum(HWMap::OutputPin::OutputLD_SHDN) );
            _pGraphic[(uint32_t)HWMap::GraphicPort::FT810] = &ft810GraphicsDriver0;
        }
    }
    {
        // External PWM Drivers


        static TLC5971PWMDriver leddriver(_pUSART[(uint32_t)HWMap::USARTPort::LED], _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputLED_EN)], GPIOGetPinNum(HWMap::OutputPin::OutputLED_EN), 2);
        _pPWM[(uint32_t)HWMap::PWMPort::LEDDriver] = &leddriver;
    }
}
