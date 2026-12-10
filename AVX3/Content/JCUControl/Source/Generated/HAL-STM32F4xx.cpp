/// HAL configuration for STM32F4xx processors
///
/// STM32F4xx HAL implementation for the main micro on JCU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-STM32F4xx.cpp.tmpl -o Source/Generated/HAL-STM32F4xx.cpp ../../Platform/HJHardwareDefinitions/JCUmainF405h100HAL.xml Source/JCUmainF405h100HALoverride.xml
///


// Includes
#include <stdint.h>
#include "HWMap.h"
#include "HJDataUtilities/DataHelpers.h"


#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F4xxADCDriver.h"
#include "HJHAL/Extensions/STM32F4xxBlockingSPIMasterDriver.h"
#include "HJHAL/Extensions/STM32F4xxDMAedSPIMasterDriver.h"
#include "HJHAL/Extensions/STM32F4xxCANDriver.h"
#include "HJHAL/Extensions/STM32F4xxCANRingDriver.h"
#include "HJHAL/Extensions/STM32F4xxCANBridgedRingDriver.h"


#include "HJHAL/Extensions/STM32F4xxCaptureDriver.h"
#include "HJHAL/Extensions/STM32F4xxGPIODriver.h"
#include "HJHAL/Extensions/STM32F4xxPWMDriver.h"
#include "HJHAL/Extensions/STM32F4xxUSARTDriver.h"
#include "HJHAL/Extensions/STM32F4xxRTCDriver.h"


#include "HJHAL/AD514xPotentiometerDriver.h"
#include "HJHAL/AD575xAACDriver.h"
#include "HJHAL/AD5623RDACDriver.h"
#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "HJHAL/PCA9655EGPIODriver.h"
#include "HJHAL/TLC5971PWMDriver.h"
#include "HJHAL/FRAMNVDriver.h"
#include "HJHAL/MB85RSxxxFRAMNVDriver.h"
#include "HJHAL/TLE7242ConstantCurrentDriver.h"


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


const uint32_t HAL::_nadcs = 3;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 1;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 0;
RingDriver* HAL::_pRing[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nCaptures = 1;
CaptureDriver* HAL::_pCapture[HAL::_nCaptures];
const uint32_t HAL::_nConstantCurrents = 1;
ConstantCurrentDriver* HAL::_pConstantCurrents[HAL::_nConstantCurrents];
const uint32_t HAL::_ndacs = 0;
DACDriver* HAL::_pDAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nethernets = 0;
EthernetDriver* HAL::_pEthernet[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 6;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{
    0, // GPIOA
    1, // GPIOB
    2, // GPIOC
    3, // GPIOD
    4, // GPIOE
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


const uint32_t HAL::_npwms = 0;
PWMDriver* HAL::_pPWM[1];    // Really '0' but we can't have a zero-size array
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 2;
SPIMasterDriver* HAL::_pSPI[HAL::_nspis];
const uint32_t HAL::_nusarts = 2;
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
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static STM32F4xxADCDriver adc3( STM32F4xxADCDriver::Port::ADC3, 13667 );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::ADC2] = &adc2;
        _pADC[(uint32_t)HWMap::ADCPort::ADC3] = &adc3;
    }
    {
        // STM32F4xx SPI Drivers


        SPIMasterDriver::Config spi2Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxDMAedSPIMasterDriver spi2(STM32F4xxDMAedSPIMasterDriver::Port::SPI2, 18000000, spi2Config);
        SPIMasterDriver::Config spi3Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxBlockingSPIMasterDriver spi3(STM32F4xxBlockingSPIMasterDriver::Port::SPI3, 2250000, spi3Config);
        _pSPI[(uint32_t)HWMap::SPIPort::MEM] = &spi2;
        _pSPI[(uint32_t)HWMap::SPIPort::SOL] = &spi3;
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
            // GPIOA0 = MON_POS_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA1 = MON_SNS_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA2 = STR
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA3 = REV
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA4 = MON_48V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA5 = MON_JHPU_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA6 = MON_FLEX_12V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA7 = MON_RPM_12V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA9 = MICRO_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOA10 = MICRO_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOA11 = BUS_JET_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::PullNone ),
            // GPIOA12 = BUS_JET_TX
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
            // GPIOB0 = MON_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOB1 = MON_13V6
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOB2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOB3 = JTAG_TDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullNone ),
            // GPIOB4 = JTAG_TRST
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::PullUp ),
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
            // GPIOB11 = MEM_WP
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOB12 = MEM_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOB13 = MEM_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOB14 = MEM_SDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullUp ),
            // GPIOB15 = MEM_SDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
        };
        static STM32F4xxGPIODriver gpiob(STM32F4xxGPIODriver::Port::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig));
        GPIODriver::Config gpiocConfig[] = {
            // GPIOC0 = MON_12V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC1 = FLEX_RES
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC2 = JHPU_TEMP
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC3 = JHPU_LVL
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC4 = BRNG_LVL
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC5 = FLEX_4TO20MA
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC6 = OUTLEDWHITE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC7 = OUTLEDBLUE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC8 = INLEDWHITE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC9 = INLEDBLUE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC10 = SOL_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC11 = SOL_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::PullNone ),
            // GPIOC12 = SOL_MOSI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC13 = BNOTA
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOC14 = LED_GRN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOC15 = LED_RED
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static STM32F4xxGPIODriver gpioc(STM32F4xxGPIODriver::Port::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig));
        GPIODriver::Config gpiodConfig[] = {
            // GPIOD0 = SOL_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD1 = SOL_FAULT
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD2 = SOL_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD3 = SOL_PHASE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD4 = SOL_RESET
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD5 = DBG_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD6 = DBG_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullNone ),
            // GPIOD7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD8 = SOL_PWR_SHDN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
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
        static STM32F4xxGPIODriver gpiod(STM32F4xxGPIODriver::Port::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig));
        GPIODriver::Config gpioeConfig[] = {
            // GPIOE0
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE2 = MUX_REQ
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE3 = MUX_NOREQ
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOE4 = MUX_MON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOE5
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE9 = RPM_PRSR
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 + GPIODriver::Config::PullUp ),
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
        static STM32F4xxGPIODriver gpiof(STM32F4xxGPIODriver::Port::GPIOF, gpiofConfig, NUM_ELEMS(gpiofConfig));
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOF] = &gpiof;
    }
    {
        // STM32F4xx Capture Drivers


        // RPM_PRESSURE Sensor Capture
        // TIM1 Enabled channels: CH1 (bit 0)
        // TIM1 Inverted channels: CH1 (bit 0)
        static STM32F4xxCaptureDriver captureTIM1(STM32F4xxCaptureDriver::Port::TIM1, 0x1, 0x0);
        _pCapture[(uint32_t)HWMap::CapturePort::TIM1] = &captureTIM1;
    }
    // Need to do CAN AFTER the GPIO as otherwise the peripheral can struggle
    // to initialise itself - apparently it needs the Rx Pin pre-configured so
    // it can properly sense the bus...
    {
        // STM32F4xx CAN Drivers


        // Schematic name TBC
        static Blocking::Event can1Rx = pEventGroup->MakeEvent();
        static Blocking::Event can1Tx = pEventGroup->MakeEvent();
        CANDriver::Config can1Config = (CANDriver::Config)(CANDriver::Config::SendOrderPriority);
        static STM32F4xxCANDriver::RawCANFrameQueue<24> can1Queue;
        static STM32F4xxCANDriver can1(STM32F4xxCANDriver::Port::CAN1, &can1Rx, &can1Tx, 250000, can1Queue, can1Config);
        _pCAN[(uint32_t)HWMap::CANPort::PropulsionLine] = &can1;
    }
    // Need to do UART AFTER the GPIO as otherwise the peripheral can receive
    // false data due to a floating receive pin.
    {
        // STM32F4xx USART Drivers
        // Schematic name MICRO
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
        _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart1;
        _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart2;
    }
    {
        // External Non-Volatile Storage Drivers


        static MB85RSxxxFRAMNVDriver framnv0(131072, *_pSPI[(uint32_t)HWMap::SPIPort::MEM],
            *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputMEM_CS)], GPIOGetPinNum(HWMap::OutputPin::OutputMEM_CS),
            *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputMEM_WP)], GPIOGetPinNum(HWMap::OutputPin::OutputMEM_WP));
        _pNV[(uint32_t)HWMap::NVPort::FRAM] = &framnv0;
    }
    {
        // External ADC Drivers


    }
    {
        // External Constant Current Drivers


        // TLE7242 Constant Current Control IC
        static TLE7242ConstantCurrentDriver ccDrv0( *_pSPI[(uint32_t)HWMap::SPIPort::SOL],
            *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputSOL_CS )], GPIOGetPinNum(HWMap::OutputPin::OutputSOL_CS),
            *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputSOL_EN )], GPIOGetPinNum(HWMap::OutputPin::OutputSOL_EN),
            *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputSOL_RESET )], GPIOGetPinNum(HWMap::OutputPin::OutputSOL_RESET),
            *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputSOL_PHASE )], GPIOGetPinNum(HWMap::OutputPin::OutputSOL_PHASE),
            100,
            24000000 );
        _pConstantCurrents[(uint32_t)HWMap::ConstantCurrentDevice::SOL] = &ccDrv0;
    }
}
