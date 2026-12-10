/// HAL configuration for STM32F4xx processors
///
/// STM32F4xx HAL implementation for the main micro on GPIU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-STM32F4xx.cpp.tmpl -o Interface/GPIUCommon/Generated/HAL-STM32F4xx.cpp ../../Platform/HJHardwareDefinitions/GPIUmainF405h100HAL.xml Source/GPIUmainF405h100HALoverride.xml
///


// Includes
#include <stdint.h>
#include "HWMap.h"
#include "HJDataUtilities/DataHelpers.h"


#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F4xxADCDriver.h"
#include "HJHAL/Extensions/STM32F4xxI2CMasterDriver.h"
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
#include "HJHAL/AD7327ADCDriver.h"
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
const uint32_t HAL::_naacs = 2;
AACDriver* HAL::_pAAC[HAL::_naacs];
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
const uint32_t HAL::_nConstantCurrents = 0;
ConstantCurrentDriver* HAL::_pConstantCurrents[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ndacs = 2;
DACDriver* HAL::_pDAC[HAL::_ndacs];
const uint32_t HAL::_nethernets = 0;
EthernetDriver* HAL::_pEthernet[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 8;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{
    0, // GPIOA
    1, // GPIOB
    2, // GPIOC
    3, // GPIOD
    4, // GPIOE
    5, // GPIOF
    UINT8_MAX, // GPIOD1
    UINT8_MAX, // GPIOD2
};
const uint32_t HAL::_ngpss = 0;
GPSDriver* HAL::_pGPS[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ni2cs = 2;
I2CMasterDriver* HAL::_pI2C[HAL::_ni2cs];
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


const uint32_t HAL::_npwms = 2;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 3;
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
    static STM32F4xxuPDriver uPBase( STM32F4xxuPDriver::Port::TIM5, ENABLE_DEBUG, Voltage::FromConstant( 3.3 ) );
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
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
    }
    {
        // STM32F4xx PWM Drivers


        static STM32F4xxPWMDriver aio_a_pwm(STM32F4xxPWMDriver::Port::TIM1, 1, 0);
        static STM32F4xxPWMDriver aio_b_pwm(STM32F4xxPWMDriver::Port::TIM9, 1, 0);
        _pPWM[(uint32_t)HWMap::PWMPort::AIO_A_PWM] = &aio_a_pwm;
        _pPWM[(uint32_t)HWMap::PWMPort::AIO_B_PWM] = &aio_b_pwm;
    }
    {
        // STM32F4xx SPI Drivers


        SPIMasterDriver::Config spi1Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxDMAedSPIMasterDriver spi1(STM32F4xxDMAedSPIMasterDriver::Port::SPI1, 18000000, spi1Config);
        SPIMasterDriver::Config spi2Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode2
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxBlockingSPIMasterDriver spi2(STM32F4xxBlockingSPIMasterDriver::Port::SPI2, 4500000, spi2Config);
        SPIMasterDriver::Config spi3Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode2
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxBlockingSPIMasterDriver spi3(STM32F4xxBlockingSPIMasterDriver::Port::SPI3, 4500000, spi3Config);
        _pSPI[(uint32_t)HWMap::SPIPort::MEM] = &spi1;
        _pSPI[(uint32_t)HWMap::SPIPort::AIO_A] = &spi2;
        _pSPI[(uint32_t)HWMap::SPIPort::AIO_B] = &spi3;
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
            // GPIOA0 = IPWR_ISON_A
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOA1 = IPWR_ISON_B
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOA2 = MEM_HOLD
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOA3 = MEM_WP
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOA4 = MEM_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOA5 = MEM_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOA6 = MEM_SDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullUp ),
            // GPIOA7 = MEM_SDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOA8 = D1_SCL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA10 = PWR_GD
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOA11 = XBUS_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::PullUp ),
            // GPIOA12 = XBUS_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA13 = JTAG_TMS
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullUp ),
            // GPIOA14 = JTAG_TCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::PullDown ),
            // GPIOA15 = JTAG_TDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpioa(STM32F4xxGPIODriver::Port::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig));
        GPIODriver::Config gpiobConfig[] = {
            // GPIOB0 = UNUSED2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB1 = IPWR_EN_A
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOB2 = BOOT1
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
            // GPIOB8 = PULSE_IN
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 + GPIODriver::Config::PullUp ),
            // GPIOB9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB10 = D2_SCL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB11 = D2_SDA
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB12 = AIO_A_IN_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOB13 = AIO_A_SCLK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB14 = AIO_A_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullNone ),
            // GPIOB15 = AIO_A_MOSI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
        };
        static STM32F4xxGPIODriver gpiob(STM32F4xxGPIODriver::Port::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig));
        GPIODriver::Config gpiocConfig[] = {
            // GPIOC0 = MON_48V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC1 = MON_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC1 = UNUSED_ADC
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC3 = MON_3V3_M
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC4 = IPWR_EN_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOC5 = UNUSED1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOC6 = MICRO_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC7 = MICRO_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOC8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOC9 = D1_SDA
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::PullUp ),
            // GPIOC10 = AIO_A_SCLK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC11 = AIO_A_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::PullNone ),
            // GPIOC12 = AIO_A_MOSI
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
            // GPIOD0
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD2 = AIO_B_IN_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD3 = AIO_B_OUT_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD4 = AIO_B_DAC_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD5 = DBG_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD6 = DBG_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullNone ),
            // GPIOD7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD8 = LED_4_GRN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD9 = LED_4_RED
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD10 = LED_3_GRN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD11 = LED_3_RED
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD13 = MUX_IS_REQ
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD14 = MUX_MON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD15 = MUX_REQ
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
        };
        static STM32F4xxGPIODriver gpiod(STM32F4xxGPIODriver::Port::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig));
        GPIODriver::Config gpioeConfig[] = {
            // GPIOE0 = AIO_B_OUT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE1 = AIO_B_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE2 = AIO_B_IN2_CRNT
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE3 = AIO_B_IN1_CRNT
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE4 = AIO_B_ADC_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE5 = AIO_B_DAC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE6 = AIO_B_BRKDET
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE7 = AIO_A_IN1_CRNT
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE8 = AIO_A_IN2_CRNT
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE9 = AIO_A_DAC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE10 = AIO_A_ADC_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE11 = AIO_A_BRKDET
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE12 = AIO_A_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE13 = AIO_A_OUT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE14 = AIO_A_DAC_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE15 = AIO_A_OUT_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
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


        // PULSE IN Capture
        // TIM4 Enabled channels: CH3 (bit 2)
        // TIM4 Inverted channels: CH3 (bit 2)
        static STM32F4xxCaptureDriver captureTIM4(STM32F4xxCaptureDriver::Port::TIM4, 0x4, 0x0);
        _pCapture[(uint32_t)HWMap::CapturePort::TIM4] = &captureTIM4;
    }
    // Need to do I2C AFTER the GPIO as otherwise the peripheral can struggle
    // to initialise itself - it may see the bus as 'BUSY'...
    {
        // STM32F4xx I2C Drivers


        I2CMasterDriver::Config i2c3Config = (I2CMasterDriver::Config)(I2CMasterDriver::Normal);
        static STM32F4xxI2CMasterDriver i2c3(STM32F4xxI2CMasterDriver::Port::I2C3, 100000, i2c3Config,false);
        I2CMasterDriver::Config i2c2Config = (I2CMasterDriver::Config)(I2CMasterDriver::Normal);
        static STM32F4xxI2CMasterDriver i2c2(STM32F4xxI2CMasterDriver::Port::I2C2, 100000, i2c2Config,false);
        _pI2C[(uint32_t)HWMap::I2CPort::D1] = &i2c3;
        _pI2C[(uint32_t)HWMap::I2CPort::D2] = &i2c2;
    }
    // Need to do CAN AFTER the GPIO as otherwise the peripheral can struggle
    // to initialise itself - apparently it needs the Rx Pin pre-configured so
    // it can properly sense the bus...
    {
        // STM32F4xx CAN Drivers


        // Schematic name CAN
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
        // Schematic name MICRO
        static Blocking::Event usart6Rx = pEventGroup->MakeEvent();
        USARTDriver::Config usart6Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart6RxBuffer;
        static Collections::ByteMinQueue<256> usart6TxBuffer;
        static STM32F4xxUSARTDriver usart6(STM32F4xxUSARTDriver::Port::USART6,
            &usart6Rx,
            1000000,
            usart6RxBuffer,
            usart6TxBuffer,
            usart6Config);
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
        _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart6;
        _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart2;
    }
    {
        // External GPIO Drivers


        GPIODriver::Config gpiod1Config[] = {
            // GPIOD10 = DIO_DIR_A
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD11 = DIO_OUT_A
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD12 = DIO_DIR_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD13 = DIO_OUT_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD14 = DIO_DIR_C
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD15 = DIO_OUT_C
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD16 = DIO_DIR_D
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD17 = DIO_OUT_D
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD18 = DIO_DIR_E
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD19 = DIO_OUT_E
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD110 = DIO_DIR_F
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD111 = DIO_OUT_F
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD112 = DIO_DIR_G
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD113 = DIO_OUT_G
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD114 = DIO_DIR_H
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD115 = DIO_OUT_H
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static PCA9655EGPIODriver gpiod1( *_pI2C[(uint32_t)HWMap::I2CPort::D1], HWMap::I2CAddress::I2CD1, gpiod1Config, NUM_ELEMS(gpiod1Config) );
        GPIODriver::Config gpiod2Config[] = {
            // GPIOD20 = DIO_DIR_I
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD21 = DIO_OUT_I
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD22 = DIO_DIR_J
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD23 = DIO_OUT_J
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD24
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD25
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD26 = DIO_IN_A
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD27 = DIO_IN_B
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD28 = DIO_IN_C
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD29 = DIO_IN_D
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD210 = DIO_IN_E
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD211 = DIO_IN_F
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD212 = DIO_IN_G
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD213 = DIO_IN_H
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD214 = DIO_IN_I
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD215 = DIO_IN_J
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static PCA9655EGPIODriver gpiod2( *_pI2C[(uint32_t)HWMap::I2CPort::D2], HWMap::I2CAddress::I2CD2, gpiod2Config, NUM_ELEMS(gpiod2Config) );
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD1] = &gpiod1;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD2] = &gpiod2;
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


        static AD7327ADCDriver ad7327adc1( *_pSPI[(uint32_t)HWMap::SPIPort::AIO_A], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputAIO_A_ADC_CS )],
            GPIOGetPinNum( HWMap::OutputPin::OutputAIO_A_ADC_CS ), Voltage::FromConstant( 10.0 ) );
        static AD7327ADCDriver ad7327adc2( *_pSPI[(uint32_t)HWMap::SPIPort::AIO_B], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputAIO_B_ADC_CS )],
            GPIOGetPinNum( HWMap::OutputPin::OutputAIO_B_ADC_CS ), Voltage::FromConstant( 10.0 ) );
        _pADC[(uint32_t)HWMap::ADCPort::AIO_A_ADC] = &ad7327adc1;
        _pADC[(uint32_t)HWMap::ADCPort::AIO_B_ADC] = &ad7327adc2;
    }
    {
        // External DAC Drivers


        // AIO_A_DAC
        AD5623RDACDriver::Config aio_a_dacConfig = (AD5623RDACDriver::Config)(AD5623RDACDriver::Config::ExternalReference + AD5623RDACDriver::Config::SynchronousMode);
        static AD5623RDACDriver aio_a_dacDriver(aio_a_dacConfig, _pSPI[(uint32_t)HWMap::SPIPort::AIO_A], _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputAIO_A_DAC_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputAIO_A_DAC_SYNC));
        // AIO_B_DAC
        AD5623RDACDriver::Config aio_b_dacConfig = (AD5623RDACDriver::Config)(AD5623RDACDriver::Config::ExternalReference + AD5623RDACDriver::Config::SynchronousMode);
        static AD5623RDACDriver aio_b_dacDriver(aio_b_dacConfig, _pSPI[(uint32_t)HWMap::SPIPort::AIO_B], _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputAIO_B_DAC_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputAIO_B_DAC_SYNC));
        _pDAC[(uint32_t)HWMap::DACPort::AIO_A_DAC] = &aio_a_dacDriver;
        _pDAC[(uint32_t)HWMap::DACPort::AIO_B_DAC] = &aio_b_dacDriver;
    }
    {
        // External AAC Drivers


        // AIO_A_OUT
        AD575xAACDriver::Config aio_a_xout_driveConfig = (AD575xAACDriver::Config)(AD575xAACDriver::Config::Output0to5V + AD575xAACDriver::Config::InitialDisabled );
        static AD575xAACDriver aio_a_outDriver( 0, *_pSPI[(uint32_t)HWMap::SPIPort::AIO_A], *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputAIO_A_OUT_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputAIO_A_OUT_SYNC ), aio_a_xout_driveConfig );
        // AIO_B_OUT
        AD575xAACDriver::Config aio_b_xout_driveConfig = (AD575xAACDriver::Config)(AD575xAACDriver::Config::Output0to5V + AD575xAACDriver::Config::InitialDisabled );
        static AD575xAACDriver aio_b_outDriver( 0, *_pSPI[(uint32_t)HWMap::SPIPort::AIO_B], *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputAIO_B_OUT_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputAIO_B_OUT_SYNC ), aio_b_xout_driveConfig );
        _pAAC[(uint32_t)HWMap::AACPort::AIO_A_OUT] = &aio_a_outDriver;
        _pAAC[(uint32_t)HWMap::AACPort::AIO_B_OUT] = &aio_b_outDriver;
    }
}
