/// HAL configuration for STM32F4xx processors
///
/// STM32F4xx HAL implementation for the main micro on PCU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-STM32F4xx.cpp.tmpl -o Source/Implementations/V2/Generated/HAL-STM32F4xx.cpp ../../Platform/HJHardwareDefinitions/PCUmainF405h200HAL.xml Source/PCUmainF405h200HALoverride.xml
///


// Includes
#include <stdint.h>
#include "HWMap.h"
#include "HJDataUtilities/DataHelpers.h"


#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"
#include "HJHAL/Extensions/STM32F4xxExternalInterruptDriver.h"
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
#include "HJHAL/ADS1015ADCDriver.h"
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
const uint32_t HAL::_nadcs = 14;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 6;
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


const uint32_t HAL::_nexternalInterrupts = 1;
ExternalInterruptDriver* HAL::_pExternalInterrupts[HAL::_nexternalInterrupts];
const uint32_t HAL::_ngpios = 8;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{
    0, // GPIOA
    1, // GPIOB
    2, // GPIOC
    3, // GPIOD
    4, // GPIOE
    UINT8_MAX, // GPIOGB
    UINT8_MAX, // GPIOTH
    UINT8_MAX, // GPIOPWR
};
const uint32_t HAL::_ngpss = 0;
GPSDriver* HAL::_pGPS[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ni2cs = 3;
I2CMasterDriver* HAL::_pI2C[HAL::_ni2cs];
const uint32_t HAL::_nimus = 0;
IMUDriver* HAL::_pIMU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnils = 3;
NILDriver* HAL::_pNIL[HAL::_nnils];
const uint32_t HAL::_nnvs = 1;
NVDriver* HAL::_pNV[HAL::_nnvs];
const uint32_t HAL::_npotentiometers = 2;
PotentiometerDriver* HAL::_pPotentiometer[HAL::_npotentiometers];
const uint32_t HAL::_npulseins = 1;
PulseInDriver* HAL::_pPulseIn[HAL::_npulseins];
const uint32_t HAL::_npulseouts = 0;
PulseOutDriver* HAL::_pPulseOut[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npwms = 2;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 3;
SPIMasterDriver* HAL::_pSPI[HAL::_nspis];
const uint32_t HAL::_nusarts = 4;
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
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
    }
    {
        // STM32F4xx PWM Drivers


        static STM32F4xxPWMDriver t_p_pwm(STM32F4xxPWMDriver::Port::TIM1, 9, 0);
        static STM32F4xxPWMDriver t_s_pwm(STM32F4xxPWMDriver::Port::TIM9, 3, 0);
        _pPWM[(uint32_t)HWMap::PWMPort::T_P_PWM] = &t_p_pwm;
        _pPWM[(uint32_t)HWMap::PWMPort::T_S_PWM] = &t_s_pwm;
    }
    {
        // STM32F4xx PulseIn Drivers


        static STM32F4xxPulseInDriver throttlemonitor(STM32F4xxPulseInDriver::Port::TIM3, 12, 0);
        _pPulseIn[(uint32_t)HWMap::PulseInPort::ThrottleMonitor] = &throttlemonitor;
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
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi1;
        _pSPI[(uint32_t)HWMap::SPIPort::T_P] = &spi2;
        _pSPI[(uint32_t)HWMap::SPIPort::T_S] = &spi3;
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
            // GPIOA0 = OVERRIDE
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOA1 = MUX_MON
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
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullNone ),
            // GPIOA7 = MEM_SDI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedMedium + GPIODriver::Config::PullNone ),
            // GPIOA8 = PWR_SCL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA9 = UP_BACKUP_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOA10 = UP_BACKUP_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullNone ),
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
            // GPIOB0 = T_S_MON_FREQ
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 + GPIODriver::Config::PullNone ),
            // GPIOB1 = T_P_MON_FREQ
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 + GPIODriver::Config::PullNone ),
            // GPIOB2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOB3 = JTAG_TDO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedHigh + GPIODriver::Config::PullNone ),
            // GPIOB4 = JTAG_TRST
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 + GPIODriver::Config::PullUp ),
            // GPIOB5 = BUS_SYS_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::PullNone ),
            // GPIOB6 = BUS_SYS_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB7 = DBG_GPIO
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOB8 = T_SCL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB9 = T_SDA
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB10 = G_SCL
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB11 = G_SDA
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB12 = T_P_BIAS_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOB13 = T_P_SCLK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOB14 = T_P_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::PullNone ),
            // GPIOB15 = T_P_MOSI
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
        };
        static STM32F4xxGPIODriver gpiob(STM32F4xxGPIODriver::Port::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig));
        GPIODriver::Config gpiocConfig[] = {
            // GPIOC0 = BUS_PWR_FLT
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOC1 = BUS_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOC2 = MON_5V
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC3
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOC4
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOC5 = MON_3V3_T_C
            (GPIODriver::Config)( GPIODriver::Config::TypeAnalog + GPIODriver::Config::PullNone ),
            // GPIOC6 = UP_LOCAL_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC7 = UP_LOCAL_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 + GPIODriver::Config::PullNone ),
            // GPIOC8 = PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOC9 = PWR_SDA
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC10 = T_S_SCLK
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOC11 = T_S_MISO
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 + GPIODriver::Config::PullNone ),
            // GPIOC12 = T_S_MOSI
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
            // GPIOD0 = T_P_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD1 = T_S_PWR_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOD2 = T_S_BIAS_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD3 = T_S_OUT_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD4 = T_S_DAC_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOD5 = DBG_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD6 = DBG_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullNone ),
            // GPIOD7 = MUX_IS_REQD
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD8 = UP_MAIN_TX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOD9 = UP_MAIN_RX
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 + GPIODriver::Config::PullNone ),
            // GPIOD10
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOD11 = PWR_INT_A
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD12 = PWR_INT_B
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullNone ),
            // GPIOD13 = ENG_RUNNING
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 + GPIODriver::Config::PullNone ),
            // GPIOD14 = SYS_PWR_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModeOpenDrain + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullUp + GPIODriver::Config::InitialHigh ),
            // GPIOD15 = MUX_REQ
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
        };
        static STM32F4xxGPIODriver gpiod(STM32F4xxGPIODriver::Port::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig));
        GPIODriver::Config gpioeConfig[] = {
            // GPIOE0 = T_S_OUT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE1 = T_S_BIAS_RST
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE2 = T_S_IDLE_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE3 = T_S_ALT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE4 = T_S_ADC_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE5 = T_S_DAC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE6 = T_S_OPEN_D
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE7 = T_P_BIAS_RST
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE8 = T_P_ALT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE9 = T_P_DAC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE10 = T_P_IDLE_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE11 = T_P_OUT_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOE12 = T_P_ADC_CS
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE13 = T_P_DAC_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOE14 = T_P_OPEN_D
            (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone ),
            // GPIOE15 = T_P_OUT_SYNC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::ModePushPull + GPIODriver::Config::SpeedLow + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static STM32F4xxGPIODriver gpioe(STM32F4xxGPIODriver::Port::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig));
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
    }
    {
        // STM32F4xx Capture Drivers


        // TIM4 Enabled channels: CH2 (bit 1)
        // TIM4 Inverted channels: CH2 (bit 1)
        static STM32F4xxCaptureDriver captureTIM4(STM32F4xxCaptureDriver::Port::TIM4, 0x2, 0x0);
        _pCapture[(uint32_t)HWMap::CapturePort::Engine] = &captureTIM4;
    }
    {
        // STM32F4xx ExternalInterrupt Drivers


        STM32F4xxExternalInterruptDriver::Config internalConfigs[] = {
            // GPIOD.11 = PWR_INT_A
            (STM32F4xxExternalInterruptDriver::Config)( (11 & STM32F4xxExternalInterruptDriver::Config::PinMask) + (0x30 & STM32F4xxExternalInterruptDriver::Config::PortMask) + STM32F4xxExternalInterruptDriver::Config::FallingEdge ),
            // GPIOD.12 = PWR_INT_B
            (STM32F4xxExternalInterruptDriver::Config)( (12 & STM32F4xxExternalInterruptDriver::Config::PinMask) + (0x30 & STM32F4xxExternalInterruptDriver::Config::PortMask) + STM32F4xxExternalInterruptDriver::Config::FallingEdge ),
        };
        static STM32F4xxExternalInterruptDriver externalInterruptInternal(internalConfigs, NUM_ELEMS(internalConfigs));
        _pExternalInterrupts[(uint32_t)HWMap::ExternalInterruptDevice::Internal] = &externalInterruptInternal;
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
        _pI2C[(uint32_t)HWMap::I2CPort::T] = &i2c1;
        _pI2C[(uint32_t)HWMap::I2CPort::G] = &i2c2;
        _pI2C[(uint32_t)HWMap::I2CPort::PWR] = &i2c3;
    }
    // Need to do CAN AFTER the GPIO as otherwise the peripheral can struggle
    // to initialise itself - apparently it needs the Rx Pin pre-configured so
    // it can properly sense the bus...
    {
        // STM32F4xx CAN Drivers


        // Schematic name BUS_JET
        static Blocking::Event can1Rx = pEventGroup->MakeEvent();
        static Blocking::Event can1Tx = pEventGroup->MakeEvent();
        CANDriver::Config can1Config = (CANDriver::Config)(CANDriver::Config::SendOrderPriority);
        static STM32F4xxCANDriver::RawCANFrameQueue<24> can1Queue;
        static STM32F4xxCANDriver can1(STM32F4xxCANDriver::Port::CAN1, &can1Rx, &can1Tx, 250000, can1Queue, can1Config);
        // Schematic name BUS_SYS
        static Blocking::Event can2Rx = pEventGroup->MakeEvent();
        static Blocking::Event can2Tx = pEventGroup->MakeEvent();
        CANDriver::Config can2Config = (CANDriver::Config)(CANDriver::Config::SendOrderPriority);
        static STM32F4xxCANDriver::RawCANFrameQueue<24> can2Queue;
        static STM32F4xxCANDriver can2(STM32F4xxCANDriver::Port::CAN2, &can2Rx, &can2Tx, 250000, can2Queue, can2Config);
        _pCAN[(uint32_t)HWMap::CANPort::PropulsionLine] = &can1;
        _pCAN[(uint32_t)HWMap::CANPort::SystemRing] = &can2;
    }
    // Need to do UART AFTER the GPIO as otherwise the peripheral can receive
    // false data due to a floating receive pin.
    {
        // STM32F4xx USART Drivers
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
        // Schematic name UP_MAIN
        USARTDriver::Config usart3Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
            + USARTDriver::Config::FullDuplex
            + USARTDriver::Config::DataBits8
            + USARTDriver::Config::StopBits1
            + USARTDriver::Config::ParityOff
            + USARTDriver::Config::LSBitFirst);
        static Collections::ByteMinQueue<256> usart3RxBuffer;
        static Collections::ByteMinQueue<256> usart3TxBuffer;
        static STM32F4xxDMAedRxUSARTDriver usart3(STM32F4xxUSARTDriver::Port::USART3,
            1000000,
            usart3RxBuffer,
            usart3TxBuffer,
            usart3Config);
        // Schematic name UP_BACKUP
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
        // Schematic name UP_LOCAL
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
        _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart2;
        _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart3;
        _pUSART[(uint32_t)HWMap::USARTPort::BackupMicroLink] = &usart1;
        _pUSART[(uint32_t)HWMap::USARTPort::LocalMicroLink] = &usart6;
    }
    {
        // NIL over USART Drivers


        static NILOverUSARTDriver nilOverUSART3(_pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::PeerMicroLink] = &nilOverUSART3;
        static NILOverUSARTDriver nilOverUSART1(_pUSART[(uint32_t)HWMap::USARTPort::BackupMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::BackupMicroLink] = &nilOverUSART1;
        static NILOverUSARTDriver nilOverUSART6(_pUSART[(uint32_t)HWMap::USARTPort::LocalMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::LocalMicroLink] = &nilOverUSART6;
    }
    {
        // CAN over NIL Drivers


        static CANOverNILDriver canOverNIL1(_pNIL[(uint32_t)HWMap::NILPort::PeerMicroLink], NILDriver::TunnelA);
        _pCAN[(uint32_t)HWMap::CANPort::PeerMicroLinkTunnelA] = &canOverNIL1;
        static CANOverNILDriver canOverNIL2(_pNIL[(uint32_t)HWMap::NILPort::PeerMicroLink], NILDriver::TunnelB);
        _pCAN[(uint32_t)HWMap::CANPort::PeerMicroLinkTunnelB] = &canOverNIL2;
        static CANOverNILDriver canOverNIL3(_pNIL[(uint32_t)HWMap::NILPort::BackupMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::BackupMicroLink] = &canOverNIL3;
        static CANOverNILDriver canOverNIL4(_pNIL[(uint32_t)HWMap::NILPort::LocalMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::LocalMicroLink] = &canOverNIL4;
    }
    {
        // External GPIO Drivers


        GPIODriver::Config gpiogbConfig[] = {
            // GPIOGB0 = GB_NEUT
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOGB1 = GB_DRV
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOGB2 = GB_BACK
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOGB3
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB4 = RELAY1_ISON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB5 = RELAY2_ISON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB6 = RELAY1_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOGB7 = RELAY2_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOGB8 = GB_BACK_FB
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB9 = GB_NEUT_FB
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB10 = GB_DRV_FB
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB11
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB14 = SHIFT_INHIBIT2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOGB15 = SHIFT_INHIBIT1
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static PCA9655EGPIODriver gpiogb( *_pI2C[(uint32_t)HWMap::I2CPort::G], HWMap::I2CAddress::I2CIO, gpiogbConfig, NUM_ELEMS(gpiogbConfig) );
        GPIODriver::Config gpiothConfig[] = {
            // GPIOTH0 = TH_SELECT
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOTH1 = T_DEC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOTH2 = T_INC_SW
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOTH3
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH4 = ENG_START_EN
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOTH5 = ENG_START_FB
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH6
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH7
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH8 = ENG_LOCAL
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH9 = ENG_RUN
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH10 = ENG_DISENGAGE
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH11 = ROLLOVER
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH13
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH14
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOTH15
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
        };
        static PCA9655EGPIODriver gpioth( *_pI2C[(uint32_t)HWMap::I2CPort::T], HWMap::I2CAddress::I2CENG, gpiothConfig, NUM_ELEMS(gpiothConfig) );
        GPIODriver::Config gpiopwrConfig[] = {
            // GPIOPWR0 = PWR_SHDN_GB
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOPWR1 = PWR_SHDN_LC
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOPWR2
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOPWR3 = PWR_SW_MON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOPWR4 = LC_CABLE_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOPWR5
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOPWR6 = PWR_SW_TO_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOPWR7 = PWR_SW_OVRD
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialLow ),
            // GPIOPWR8 = KEY_SW_ON
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOPWR9 = LC_PWR_OVRD
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOPWR10 = PWR_SHDN_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOPWR11 = PWR_SHDN_A
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOPWR12
            (GPIODriver::Config)( GPIODriver::Config::TypeInput + GPIODriver::Config::PullUp ),
            // GPIOPWR13 = PWR_SHDN_VSL
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOPWR14 = PWR_SHDN_JET_A
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
            // GPIOPWR15 = PWR_SHDN_JET_B
            (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::PullNone + GPIODriver::Config::InitialHigh ),
        };
        static PCA9655EGPIODriver gpiopwr( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CPWR, gpiopwrConfig, NUM_ELEMS(gpiopwrConfig) );
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOGB] = &gpiogb;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOTH] = &gpioth;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOPWR] = &gpiopwr;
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


        static ISL28023ADCDriver isl28023adc1( *_pI2C[(uint32_t)HWMap::I2CPort::G], HWMap::I2CAddress::I2CDrive,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc2( *_pI2C[(uint32_t)HWMap::I2CPort::G], HWMap::I2CAddress::I2CNeutral,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc3( *_pI2C[(uint32_t)HWMap::I2CPort::G], HWMap::I2CAddress::I2CBackflush,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc4( *_pI2C[(uint32_t)HWMap::I2CPort::G], HWMap::I2CAddress::I2CPower,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ADS1015ADCDriver ads1015adc5( *_pI2C[(uint32_t)HWMap::I2CPort::G], HWMap::I2CAddress::I2CPwrMonG, 303030, Voltage::FromConstant( 4.096 ) );
        static ISL28023ADCDriver isl28023adc6( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CJetBusA,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc7( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CJetBusB,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc8( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CVesselBus,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None) );
        static ISL28023ADCDriver isl28023adc9( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CPwrInA,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None + ISL28023ADCDriver::Alert::OutputEnable + ISL28023ADCDriver::Alert::ActiveLow + ISL28023ADCDriver::Alert::UnderVoltage + ISL28023ADCDriver::Alert::UVPassThrough),
            false, ISL28023ADCDriver::VbusThresholdRange60V::VBUS_24V, 125, 75,
            ISL28023ADCDriver::AlertFilterTime::FilterTime0us, ISL28023ADCDriver::AlertFilterTime::FilterTime8us );
        static ISL28023ADCDriver isl28023adc10( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CPwrInB,
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None),
            (ISL28023ADCDriver::Alert)(ISL28023ADCDriver::Alert::None + ISL28023ADCDriver::Alert::OutputEnable + ISL28023ADCDriver::Alert::ActiveLow + ISL28023ADCDriver::Alert::UnderVoltage + ISL28023ADCDriver::Alert::UVPassThrough),
            false, ISL28023ADCDriver::VbusThresholdRange60V::VBUS_24V, 125, 75,
            ISL28023ADCDriver::AlertFilterTime::FilterTime0us, ISL28023ADCDriver::AlertFilterTime::FilterTime8us );
        static ADS1015ADCDriver ads1015adc11( *_pI2C[(uint32_t)HWMap::I2CPort::PWR], HWMap::I2CAddress::I2CPwrMon, 303030, Voltage::FromConstant( 4.096 ) );
        static AD7327ADCDriver ad7327adc12( *_pSPI[(uint32_t)HWMap::SPIPort::T_P], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputT_P_ADC_CS )],
            GPIOGetPinNum( HWMap::OutputPin::OutputT_P_ADC_CS ), Voltage::FromConstant( 10.0 ) );
        static AD7327ADCDriver ad7327adc13( *_pSPI[(uint32_t)HWMap::SPIPort::T_S], *_pGPIO[GPIOGetDriverNum( HWMap::OutputPin::OutputT_S_ADC_CS )],
            GPIOGetPinNum( HWMap::OutputPin::OutputT_S_ADC_CS ), Voltage::FromConstant( 10.0 ) );
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorDrive] = &isl28023adc1;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorNeutral] = &isl28023adc2;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorBackflush] = &isl28023adc3;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorPower] = &isl28023adc4;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorControl] = &ads1015adc5;
        _pADC[(uint32_t)HWMap::ADCPort::JetBusAMonitor] = &isl28023adc6;
        _pADC[(uint32_t)HWMap::ADCPort::JetBusBMonitor] = &isl28023adc7;
        _pADC[(uint32_t)HWMap::ADCPort::VesselBusMonitor] = &isl28023adc8;
        _pADC[(uint32_t)HWMap::ADCPort::PwrInAMonitor] = &isl28023adc9;
        _pADC[(uint32_t)HWMap::ADCPort::PwrInBMonitor] = &isl28023adc10;
        _pADC[(uint32_t)HWMap::ADCPort::MicroPowerMonitor] = &ads1015adc11;
        _pADC[(uint32_t)HWMap::ADCPort::T_P_ADC] = &ad7327adc12;
        _pADC[(uint32_t)HWMap::ADCPort::T_S_ADC] = &ad7327adc13;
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
        // External AAC Drivers


        // T_P_OUT
        AD575xAACDriver::Config t_p_xout_driveConfig = (AD575xAACDriver::Config)(AD575xAACDriver::Config::Output0to5V + AD575xAACDriver::Config::InitialDisabled );
        static AD575xAACDriver t_p_outDriver( 0, *_pSPI[(uint32_t)HWMap::SPIPort::T_P], *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputT_P_OUT_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputT_P_OUT_SYNC ), t_p_xout_driveConfig );
        // T_S_OUT
        AD575xAACDriver::Config t_s_xout_driveConfig = (AD575xAACDriver::Config)(AD575xAACDriver::Config::Output0to5V + AD575xAACDriver::Config::InitialDisabled );
        static AD575xAACDriver t_s_outDriver( 0, *_pSPI[(uint32_t)HWMap::SPIPort::T_S], *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputT_S_OUT_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputT_S_OUT_SYNC ), t_s_xout_driveConfig );
        _pAAC[(uint32_t)HWMap::AACPort::T_P_OUT] = &t_p_outDriver;
        _pAAC[(uint32_t)HWMap::AACPort::T_S_OUT] = &t_s_outDriver;
    }
    {
        // External Potentiometer Drivers


        // Primary Throttle Bias
        static AD514xPotentiometerDriver t_p_biasDriver(AD514xPotentiometerDriver::Device::AD5141, *_pSPI[(uint32_t)HWMap::SPIPort::T_P], *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputT_P_BIAS_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputT_P_BIAS_SYNC));
        // Secondary Throttle Bias
        static AD514xPotentiometerDriver t_s_biasDriver(AD514xPotentiometerDriver::Device::AD5141, *_pSPI[(uint32_t)HWMap::SPIPort::T_S], *_pGPIO[GPIOGetDriverNum(HWMap::OutputPin::OutputT_S_BIAS_SYNC)], GPIOGetPinNum(HWMap::OutputPin::OutputT_S_BIAS_SYNC));
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::T_P_BIAS] = &t_p_biasDriver;
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::T_S_BIAS] = &t_s_biasDriver;
    }
}
