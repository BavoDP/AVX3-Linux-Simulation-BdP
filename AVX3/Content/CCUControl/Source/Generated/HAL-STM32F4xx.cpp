/// HAL configuration for STM32F4xx processors
///
/// STM32F4xx HAL implementation for the main micro on CCU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-STM32F4xx.cpp.tmpl -o Source/Generated/HAL-STM32F4xx.cpp ../../Platform/HJHardwareDefinitions/CCUmainF469h100HAL.xml Source/CCUmainF469h100HALoverride.xml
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
#include "HJHAL/Extensions/STM32F4xxPulseInDriver.h"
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
#include "HJHAL/AD7327ADCDriver.h"
#include "HJHAL/ISL28023ADCDriver.h"
#include "HJHAL/PGA116ADCDriver.h"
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


const uint32_t HAL::_nadcs = 13;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 3;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 1;
RingDriver* HAL::_pRing[HAL::_nRings];
const uint32_t HAL::_nCaptures = 1;
CaptureDriver* HAL::_pCapture[HAL::_nCaptures];
const uint32_t HAL::_nConstantCurrents = 1;
ConstantCurrentDriver* HAL::_pConstantCurrents[HAL::_nConstantCurrents];
const uint32_t HAL::_ndacs = 2;
DACDriver* HAL::_pDAC[HAL::_ndacs];
const uint32_t HAL::_nethernets = 0;
EthernetDriver* HAL::_pEthernet[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 11;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{
    0, // GPIOA
    1, // GPIOB
    2, // GPIOC
    3, // GPIOD
    4, // GPIOE
    5, // GPIOF
    6, // GPIOG
    7, // GPIOH
    8, // GPIOI
    UINT8_MAX, // GPIOSNS
    UINT8_MAX, // GPIOEG
};
const uint32_t HAL::_ngpss = 0;
GPSDriver* HAL::_pGPS[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ni2cs = 3;
I2CMasterDriver* HAL::_pI2C[HAL::_ni2cs];
const uint32_t HAL::_nimus = 0;
IMUDriver* HAL::_pIMU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnils = 1;
NILDriver* HAL::_pNIL[HAL::_nnils];
const uint32_t HAL::_nnvs = 1;
NVDriver* HAL::_pNV[HAL::_nnvs];
const uint32_t HAL::_npotentiometers = 4;
PotentiometerDriver* HAL::_pPotentiometer[HAL::_npotentiometers];
const uint32_t HAL::_npulseins = 2;
PulseInDriver* HAL::_pPulseIn[HAL::_npulseins];
const uint32_t HAL::_npulseouts = 0;
PulseOutDriver* HAL::_pPulseOut[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npwms = 2;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 5;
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
    uint32_t freqs[] = { 144000000, 144000000, 36000000, 72000000, 36000000 };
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
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static STM32F4xxADCDriver adc2( STM32F4xxADCDriver::Port::ADC2, 13667 );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static STM32F4xxADCDriver adc3( STM32F4xxADCDriver::Port::ADC3, 13667 );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::ADC2] = &adc2;
        _pADC[(uint32_t)HWMap::ADCPort::ADC3] = &adc3;
    }
    {
        // STM32F4xx PWM Drivers


        static STM32F4xxPWMDriver t_p_pwm(STM32F4xxPWMDriver::Port::TIM2, 8, 0);
        static STM32F4xxPWMDriver t_s_pwm(STM32F4xxPWMDriver::Port::TIM12, 1, 0);
        _pPWM[(uint32_t)HWMap::PWMPort::T_P_PWM] = &t_p_pwm;
        _pPWM[(uint32_t)HWMap::PWMPort::T_S_PWM] = &t_s_pwm;
    }
    {
        // STM32F4xx PulseIn Drivers


        static STM32F4xxPulseInDriver throttlemonitor_p(STM32F4xxPulseInDriver::Port::TIM1, 1, 0);
        static STM32F4xxPulseInDriver throttlemonitor_s(STM32F4xxPulseInDriver::Port::TIM4, 1, 0);
        _pPulseIn[(uint32_t)HWMap::PulseInPort::ThrottleMonitor_P] = &throttlemonitor_p;
        _pPulseIn[(uint32_t)HWMap::PulseInPort::ThrottleMonitor_S] = &throttlemonitor_s;
    }
    {
        // STM32F4xx SPI Drivers


        SPIMasterDriver::Config spi2Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode2
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxBlockingSPIMasterDriver spi2(STM32F4xxBlockingSPIMasterDriver::Port::SPI2, 4500000, spi2Config);
        SPIMasterDriver::Config spi3Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxBlockingSPIMasterDriver spi3(STM32F4xxBlockingSPIMasterDriver::Port::SPI3, 4500000, spi3Config);
        SPIMasterDriver::Config spi4Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode2
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxBlockingSPIMasterDriver spi4(STM32F4xxBlockingSPIMasterDriver::Port::SPI4, 4500000, spi4Config);
        SPIMasterDriver::Config spi5Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits8
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxDMAedSPIMasterDriver spi5(STM32F4xxDMAedSPIMasterDriver::Port::SPI5, 18000000, spi5Config);
        SPIMasterDriver::Config spi6Config = (SPIMasterDriver::Config)(SPIMasterDriver::Config::ClockMode0
            + SPIMasterDriver::Config::FullDuplex
            + SPIMasterDriver::Config::DataBits16
            + SPIMasterDriver::Config::MSBitFirst
            + SPIMasterDriver::Config::CRCDisabled);
        static STM32F4xxBlockingSPIMasterDriver spi6(STM32F4xxBlockingSPIMasterDriver::Port::SPI6, 4500000, spi6Config);
        _pSPI[(uint32_t)HWMap::SPIPort::T_S] = &spi2;
        _pSPI[(uint32_t)HWMap::SPIPort::SOL] = &spi3;
        _pSPI[(uint32_t)HWMap::SPIPort::T_P] = &spi4;
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi5;
        _pSPI[(uint32_t)HWMap::SPIPort::SNS] = &spi6;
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
            // GPIOA0 = MON_24V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA1 = SNS_VOUT
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA2 = MICRO_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA3 = MICRO_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullUp ),
            // GPIOA4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA5
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA6 = MON_9V_REV
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA7 = MON_9V_STR
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOA8 = EG_SCL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOA12 = ENG_START_FB
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOA13 = JTAG_TMS
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullUp ),
            // GPIOA14 = JTAG_TCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullDown ),
            // GPIOA15 = JTAG_TDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpioa(STM32F4xxGPIODriver::Port::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig));
        GPIODriver::Config gpiobConfig[] = {
            // GPIOB0 = MON_3V3_J
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOB1 = MON_3V3_EG
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOB2 = BOOT1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOB3 = JTAG_TDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullNone ),
            // GPIOB4 = JTAG_TRST
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullUp ),
            // GPIOB5 = DBG_GPIO
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB6 = SNS_SCL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB7 = SNS_SDA
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOB10 = T_S_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB11 = T_P_DAC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB12 = BUS_SE_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::PullNone ),
            // GPIOB13 = BUS_SE_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB14 = T_S_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullNone ),
            // GPIOB15 = T_S_MOSI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
        };
        static STM32F4xxGPIODriver gpiob(STM32F4xxGPIODriver::Port::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig));
        GPIODriver::Config gpiocConfig[] = {
            // GPIOC0 = MON_POS_PWR
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC1 = STR
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC2 = REV
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC3 = MON_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC4 = MON_13V2_J
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC5 = MON_5V_J
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOC7 = SPWR_STR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC8 = SPWR_REV_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC9 = EG_SDA
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC10 = SOL_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC11 = SOL_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::PullNone ),
            // GPIOC12 = SOL_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOC13 = BNOTA
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOC14 = IMU_INT
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOC15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpioc(STM32F4xxGPIODriver::Port::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig));
        GPIODriver::Config gpiodConfig[] = {
            // GPIOD0 = BUS_SS_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::PullNone ),
            // GPIOD1 = BUS_SS_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD2 = SOL_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD3 = JET_POS4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD4 = JET_POS2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD5 = JET_POS1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD6 = SOL_MOSI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD7 = PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD8 = T_S_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD9 = T_S_UNUSED
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD10 = T_S_DAC_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD11 = T_S_ALT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD12 = T_S_MON_FREQ
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 + GPIODriver::Config::PullNone ),
            // GPIOD13 = T_S_BIAS_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD14 = T_S_ADC_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD15 = T_S_BIAS_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static STM32F4xxGPIODriver gpiod(STM32F4xxGPIODriver::Port::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig));
        GPIODriver::Config gpioeConfig[] = {
            // GPIOE0 = DBG_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::PullUp ),
            // GPIOE1 = DBG_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE2 = KEY_SW_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOE3 = ENG_RUN
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOE4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE5
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOE7 = MUX_REQ
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE8 = MUX_MON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOE9 = T_P_MON_FREQ
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 + GPIODriver::Config::PullNone ),
            // GPIOE10 = T_P_OUT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE11 = T_P_ALT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE12 = T_P_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE13 = T_P_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullNone ),
            // GPIOE14 = T_P_MOSI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE15 = T_P_BIAS_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static STM32F4xxGPIODriver gpioe(STM32F4xxGPIODriver::Port::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig));
        GPIODriver::Config gpiofConfig[] = {
            // GPIOF0 = PWR_SDA
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOF1 = PWR_SCL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOF2 = GB_FB1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOF3 = SHIFT_INHIBIT
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOF4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF5 = MEM_HOLD
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOF6 = MEM_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOF7 = MEM_SCK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOF8 = MEM_SDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullNone ),
            // GPIOF9 = MEM_SDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOF10 = MEM_WP
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOF11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOF14 = LED_RED
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOF15 = LED_GRN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static STM32F4xxGPIODriver gpiof(STM32F4xxGPIODriver::Port::GPIOF, gpiofConfig, NUM_ELEMS(gpiofConfig));
        GPIODriver::Config gpiogConfig[] = {
            // GPIOG0
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOG1 = MUX_IS_REQD
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOG2 = T_P_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOG3 = T_P_UNUSED
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOG4 = T_P_DAC_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOG5 = T_P_BIAS_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOG6 = T_P_ADC_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOG7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOG8
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOG9
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOG10 = SNS_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOG11 = SNS_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOG12 = SNS_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullNone ),
            // GPIOG13 = SNS_SCLK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOG14 = SNS_MOSI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOG15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpiog(STM32F4xxGPIODriver::Port::GPIOG, gpiogConfig, NUM_ELEMS(gpiogConfig));
        GPIODriver::Config gpiohConfig[] = {
            // GPIOH0 = OSC
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOH1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOH2 = PWR_INT_A
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOH3 = PWR_INT_B
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOH4 = PWR_GD
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOH5 = STN_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOH6 = T_S_DAC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOH7 = T_S_OUT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static STM32F4xxGPIODriver gpioh(STM32F4xxGPIODriver::Port::GPIOH, gpiohConfig, NUM_ELEMS(gpiohConfig));
        GPIODriver::Config gpioiConfig[] = {
            // GPIOI0 = SOL_PHASE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOI1 = SOL_FAULT
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOI2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOI3 = SOL_RESET
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOI4 = POS_PWR_12V
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOI5 = ENG_RUN
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 + GPIODriver::Config::PullNone ),
            // GPIOI6 = SNS_RPM
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 + GPIODriver::Config::PullNone ),
            // GPIOI7 = POS_4TO20
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOI8 = ENG_DISEN
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOI9 = ENG_LOCAL
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOI10 = STN_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOI11 = GB_FB2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOI12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOI13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOI14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOI15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static STM32F4xxGPIODriver gpioi(STM32F4xxGPIODriver::Port::GPIOI, gpioiConfig, NUM_ELEMS(gpioiConfig));
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOF] = &gpiof;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOG] = &gpiog;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOH] = &gpioh;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOI] = &gpioi;
    }
    {
        // STM32F4xx Capture Drivers


        // TIM8 Enabled channels: CH1 (bit 0), CH2 (bit 1)
        // TIM8 Inverted channels: CH1 (bit 0), CH2 (bit 1)
        static STM32F4xxCaptureDriver captureTIM8(STM32F4xxCaptureDriver::Port::TIM8, 0x3, 0x0);
        _pCapture[(uint32_t)HWMap::CapturePort::Engine] = &captureTIM8;
    }
    // Need to do I2C AFTER the GPIO as otherwise the peripheral can struggle
    // to initialise itself - it may see the bus as 'BUSY'...
    {
        // STM32F4xx I2C Drivers


        I2CMasterDriver::Config i2c1Config = (I2CMasterDriver::Config)(I2CMasterDriver::Normal);
        static STM32F4xxI2CMasterDriver i2c1(STM32F4xxI2CMasterDriver::Port::I2C1, 100000, i2c1Config,false);
        I2CMasterDriver::Config i2c2Config = (I2CMasterDriver::Config)(I2CMasterDriver::SMBus);
        static STM32F4xxI2CMasterDriver i2c2(STM32F4xxI2CMasterDriver::Port::I2C2, 100000, i2c2Config,false);
        I2CMasterDriver::Config i2c3Config = (I2CMasterDriver::Config)(I2CMasterDriver::SMBus);
        static STM32F4xxI2CMasterDriver i2c3(STM32F4xxI2CMasterDriver::Port::I2C3, 100000, i2c3Config,false);
        _pI2C[(uint32_t)HWMap::I2CPort::SNS] = &i2c1;
        _pI2C[(uint32_t)HWMap::I2CPort::PWR] = &i2c2;
        _pI2C[(uint32_t)HWMap::I2CPort::EG] = &i2c3;
    }
    {
        // CAN Ring Drivers


        // Bridged Cross Bus. Schematic names are BUS_SS and BUS_SA
        static Blocking::Event canRingRx = pEventGroup->MakeEvent();
        static Blocking::Event canRingTx = pEventGroup->MakeEvent();
        CANDriver::Config canRingConfig = (CANDriver::Config)(CANDriver::Config::SendOrderPriority);
        static STM32F4xxCANDriver::RawCANFrameQueue<24> canRingQueue;
        static STM32F4xxCANBridgedRingDriver canRing(STM32F4xxCANDriver::Port::CAN1, STM32F4xxCANDriver::Port::CAN2, &canRingRx, &canRingTx, 250000, canRingQueue, canRingConfig);
        _pCAN[(uint32_t)HWMap::CANPort::CrossBus] = &canRing;
        _pRing[(uint32_t)HWMap::RingPort::CrossBus] = &canRing;
    }
    // Need to do UART AFTER the GPIO as otherwise the peripheral can receive
    // false data due to a floating receive pin.
    {
        // STM32F4xx USART Drivers
        USARTDriver::Config usart2Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart2RxBuffer;
        static Collections::ByteMinQueue<256> usart2TxBuffer;
        static STM32F4xxDMAedRxUSARTDriver usart2(STM32F4xxUSARTDriver::Port::USART2,
            1000000,
            usart2RxBuffer,
            usart2TxBuffer,
            usart2Config);
        static Blocking::Event uart8Rx = pEventGroup->MakeEvent();
        USARTDriver::Config uart8Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> uart8RxBuffer;
        static Collections::ByteMinQueue<256> uart8TxBuffer;
        static STM32F4xxUSARTDriver uart8(STM32F4xxUSARTDriver::Port::UART8,
            &uart8Rx,
            460800,
            uart8RxBuffer,
            uart8TxBuffer,
            uart8Config);
        _pUSART[(uint32_t)HWMap::USARTPort::MicroLink] = &usart2;
        _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &uart8;
    }
    {
        // NIL over USART Drivers


        static NILOverUSARTDriver nilOverUSART2(_pUSART[(uint32_t)HWMap::USARTPort::MicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::PeerMicroLink] = &nilOverUSART2;
    }
    {
        // CAN over NIL Drivers


        static CANOverNILDriver canOverNIL1(_pNIL[(uint32_t)HWMap::NILPort::PeerMicroLink], NILDriver::TunnelA);
        _pCAN[(uint32_t)HWMap::CANPort::PeerMicroLinkTunnelA] = &canOverNIL1;
        static CANOverNILDriver canOverNIL2(_pNIL[(uint32_t)HWMap::NILPort::PeerMicroLink], NILDriver::TunnelB);
        _pCAN[(uint32_t)HWMap::CANPort::PeerMicroLinkTunnelB] = &canOverNIL2;
    }
    {
        // External GPIO Drivers


        GPIODriver::Config gpiosnsConfig[] = {
            // GPIOSNS0 = SNS_PWR_12V_D
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOSNS1 = SNS_PWR_12V_C
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOSNS2 = SNS_PWR_12V_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOSNS3 = SNS_PWR_12V_A
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOSNS4 = SNS_PULLDOWN_C
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOSNS5 = SNS_PULLDOWN_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOSNS6 = SNS_PULLDOWN_A
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOSNS7 = SNS_PULLUP_C
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOSNS8 = SNS_PWR_12V_RPM
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOSNS9 = SNS_PULLUP_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOSNS10 = SNS_PULLUP_A
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOSNS11 = SNS_PULLDOWN_D
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOSNS12 = SNS_PULLUP_D
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOSNS13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOSNS14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOSNS15 = SNS_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static PCA9655EGPIODriver gpiosns( *_pI2C[(uint32_t)HWMap::I2CPort::SNS], HWMap::I2CAddress::I2CJetSensor, gpiosnsConfig, NUM_ELEMS(gpiosnsConfig) );
        GPIODriver::Config gpioegConfig[] = {
            // GPIOEG0 = GB_BACK
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG1 = GB_NEUT
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG2 = GB_DRV
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG3 = ENG_START_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG4 = TH_SELECT
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG5 = TH_IDLE_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG6 = TH_DEC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG7 = TH_INC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG8 = INLED_BLUE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG9 = INLED_WHITE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG10 = OUTLED_BLUE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG11 = OUTLED_WHITE
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOEG12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOEG13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOEG14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOEG15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static PCA9655EGPIODriver gpioeg( *_pI2C[(uint32_t)HWMap::I2CPort::EG], HWMap::I2CAddress::I2CControl, gpioegConfig, NUM_ELEMS(gpioegConfig) );
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOSNS] = &gpiosns;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOEG] = &gpioeg;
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


        static ISL28023ADCDriver isl28023adc3( *_pI2C[(uint32_t)HWMap::I2CPort::EG], HWMap::I2CAddress::I2CDrive,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc4( *_pI2C[(uint32_t)HWMap::I2CPort::EG], HWMap::I2CAddress::I2CNeutral,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc5( *_pI2C[(uint32_t)HWMap::I2CPort::EG], HWMap::I2CAddress::I2CBackflush,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc6( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CPowerInputA,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc7( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CPowerInputB,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc8( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CStationA,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc9( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CStationB,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static AD7327ADCDriver ad7327adc10( *_pSPI[(uint32_t)HWMap::SPIPort::T_P], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputT_P_ADC_CS )],
            GPIOGetPinNum( HWMap::OutputPin::OutputT_P_ADC_CS ), Voltage::FromConstant( 10.0 ) );
        static AD7327ADCDriver ad7327adc11( *_pSPI[(uint32_t)HWMap::SPIPort::T_S], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputT_S_ADC_CS )],
            GPIOGetPinNum( HWMap::OutputPin::OutputT_S_ADC_CS ), Voltage::FromConstant( 10.0 ) );
        _pADC[(uint32_t)HWMap::ADCPort::EGMonitorDrive] = &isl28023adc3;
        _pADC[(uint32_t)HWMap::ADCPort::EGMonitorNeutral] = &isl28023adc4;
        _pADC[(uint32_t)HWMap::ADCPort::EGMonitorBackflush] = &isl28023adc5;
        _pADC[(uint32_t)HWMap::ADCPort::PWRPowerInputA] = &isl28023adc6;
        _pADC[(uint32_t)HWMap::ADCPort::PWRPowerInputB] = &isl28023adc7;
        _pADC[(uint32_t)HWMap::ADCPort::PWRStationA] = &isl28023adc8;
        _pADC[(uint32_t)HWMap::ADCPort::PWRStationB] = &isl28023adc9;
        _pADC[(uint32_t)HWMap::ADCPort::T_P_ADC] = &ad7327adc10;
        _pADC[(uint32_t)HWMap::ADCPort::T_S_ADC] = &ad7327adc11;
        static PGA116ADCDriver pga116adc12( *_pSPI[(uint32_t)HWMap::SPIPort::SNS], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputSNS_CS )], GPIOGetPinNum( HWMap::OutputPin::OutputSNS_CS ),
            *_pADC[ADCGetDriverNum( HWMap::ADCChannel::ADCSNS_VOUT )], ADCGetChannelNum( HWMap::ADCChannel::ADCSNS_VOUT ) );
        _pADC[(uint32_t)HWMap::ADCPort::SNS] = &pga116adc12;
    }
    {
        // External DAC Drivers


        // T_P_DAC
        AD5623RDACDriver::Config t_p_dacConfig = (AD5623RDACDriver::Config)(AD5623RDACDriver::Config::ExternalReference + AD5623RDACDriver::Config::SynchronousMode);
        static AD5623RDACDriver t_p_dacDriver(t_p_dacConfig, _pSPI[(uint32_t)HWMap::SPIPort::T_P], _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputT_P_DAC_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputT_P_DAC_SYNC));
        // T_S_DAC
        AD5623RDACDriver::Config t_s_dacConfig = (AD5623RDACDriver::Config)(AD5623RDACDriver::Config::ExternalReference + AD5623RDACDriver::Config::SynchronousMode);
        static AD5623RDACDriver t_s_dacDriver(t_s_dacConfig, _pSPI[(uint32_t)HWMap::SPIPort::T_S], _pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputT_S_DAC_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputT_S_DAC_SYNC));
        _pDAC[(uint32_t)HWMap::DACPort::T_P_DAC] = &t_p_dacDriver;
        _pDAC[(uint32_t)HWMap::DACPort::T_S_DAC] = &t_s_dacDriver;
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
    {
        // External Potentiometer Drivers


        // Primary Throttle Bias
        static AD514xPotentiometerDriver t_p_biasDriver(AD514xPotentiometerDriver::Device::AD5142, *_pSPI[(uint32_t)HWMap::SPIPort::T_P], *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputT_P_BIAS_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputT_P_BIAS_SYNC));
        // Secondary Throttle Bias
        static AD514xPotentiometerDriver t_s_biasDriver(AD514xPotentiometerDriver::Device::AD5142, *_pSPI[(uint32_t)HWMap::SPIPort::T_S], *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputT_S_BIAS_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputT_S_BIAS_SYNC));
        // Power Switching Voltage level setting A
        static AD514xPotentiometerDriver pwr_vls_aDriver(AD514xPotentiometerDriver::Device::AD5141, *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CVoltageLevelA);
        // Power Switching Voltage level setting B
        static AD514xPotentiometerDriver pwr_vls_bDriver(AD514xPotentiometerDriver::Device::AD5141, *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CVoltageLevelB);
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::T_P_BIAS] = &t_p_biasDriver;
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::T_S_BIAS] = &t_s_biasDriver;
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::PWR_VLS_A] = &pwr_vls_aDriver;
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::PWR_VLS_B] = &pwr_vls_bDriver;
    }
}
