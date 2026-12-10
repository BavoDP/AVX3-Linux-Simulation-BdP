/// HAL configuration for Win32 framework
///
/// Win32 HAL implementation for the main micro on MBU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Win32.cpp.tmpl -o Source/Generated/HAL-Win32.cpp ../../Platform/HJHardwareDefinitions/MBUmainF405h100HAL.xml Source/MBUmainF405h100HALoverride.xml
///
/// $generated
///


// Includes
#include <stdint.h>
#include <stdio.h>
#include <windows.h>
#include "HWMap.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"


#include "HJConsoleApp/Configuration.h"


#include "HJDataUtilities/DataHelpers.h"


#include "HJIPC/IPCDirectory.h"


#include "HJHAL/Extensions/Win32uPDriver.h"
#include "HJHAL/Extensions/Win32AACDriver.h"
#include "HJHAL/Extensions/Win32ADCDriver.h"
#include "HJHAL/Extensions/Win32CANOverPipeDriver.h"
#include "HJHAL/CANOverSocketDriver.h"
#include "HJHAL/CANBridgedRingOverSocketDriver.h"
#include "HJHAL/Extensions/Win32DACDriver.h"
#include "HJHAL/Extensions/Win32ExternalInterruptDriver.h"
#include "HJHAL/Extensions/Win32GPIODriver.h"
#include "HJHAL/Extensions/Win32PotentiometerDriver.h"
#include "HJHAL/Extensions/Win32PWMDriver.h"
#include "HJHAL/Extensions/Win32SPIMasterDriver.h"
#include "HJHAL/Extensions/Win32RTCDriver.h"
#include "HJHAL/Extensions/Win32USARTDriver.h"
#include "HJHAL/USARTOverSocketDriver.h"
#include "HJHAL/Extensions/NullUSARTDriver.h"
#include "HJHAL/Extensions/Win32NVDriver.h"
#include "HJHAL/Extensions/Win32PCA9532PWMGPIODriver.h"


#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "HJHAL/Extensions/Win32MulticastSocketDriver.h"


using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
// Local Data


uPDriver* HAL::_puPBase;
const uint32_t HAL::_naacs =  0;
AACDriver* HAL::_pAAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nadcs =  2;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 1;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 0;
RingDriver* HAL::_pRing[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nConstantCurrents = 0;
ConstantCurrentDriver* HAL::_pConstantCurrents[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nCaptures = 0;
CaptureDriver* HAL::_pCapture[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ndacs = 0;
DACDriver* HAL::_pDAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nethernets = 0;;
EthernetDriver* HAL::_pEthernet[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nexternalInterrupts = 1;
ExternalInterruptDriver* HAL::_pExternalInterrupts[HAL::_nexternalInterrupts];
const uint32_t HAL::_ngpios = 8;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{   // Not required for Win32 - it doesn't do Boot Instructions
    UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX,
};
const uint32_t HAL::_ngpss = 0;
GPSDriver* HAL::_pGPS[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ni2cs = 1;
I2CMasterDriver* HAL::_pI2C[HAL::_ni2cs];
const uint32_t HAL::_nimus = 0;
IMUDriver* HAL::_pIMU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnils = 0;
NILDriver* HAL::_pNIL[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnvs = 1;
NVDriver* HAL::_pNV[HAL::_nnvs];
const uint32_t HAL::_npipes = 0;
PipeDriver* HAL::_pPipe[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npotentiometers = 0;
PotentiometerDriver* HAL::_pPotentiometer[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npulseins = 0;
PulseInDriver* HAL::_pPulseIn[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npulseouts = 0;
PulseOutDriver* HAL::_pPulseOut[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npwms = 3;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 1;
SPIMasterDriver* HAL::_pSPI[HAL::_nspis];
const uint32_t HAL::_nusarts = 3;
USARTDriver* HAL::_pUSART[HAL::_nusarts];
const uint32_t HAL::_ngraphics = 0;
GraphicsDriver* HAL::_pGraphic[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nsockets = 0;
SocketDriver* HAL::_pSocket[1];    // Really '0' but we can't have a zero-size array


namespace
{
    const char* RootPipeName = "\\\\.\\pipe";
    // Local Functions
    char* PlaceAB( const char* pformat );
    void BuildChannelName( char (&output)[50], const char* pinput );
    void CreatePipeName( char* poutput, const int len, const char* pinput, const char* pdefaultPipeName, bool appendUnit = false );
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType );
    void CreatePipeDriverPipeName( char* poutput, const int len, const char* pname );
    void CreateNVStoreFileName( char* poutput, const int len, const char* pname );
}
// Class Implementation


void HAL::Init( Blocking::EventGroup* pEventGroup )
{
    Blocking::EventGroup* psimulationEventGroup = Blocking::EventGroup::Create();
    static Win32uPDriver uP;
    _puPBase = &uP;
    // Create the Master "IO" Pipe and DataHandler
    char ioPipeName[MAX_PATH];
    CreateDataHandlerPipeName( ioPipeName, MAX_PATH, "IO");
    static Blocking::Event ioup = psimulationEventGroup->MakeEvent();
    static Win32IOHWDataHandler ioDataHandler( ioPipeName, ioup );
    {
        // Win32 GPIO Drivers
        static Win32GPIODataHandler gpioDataHandler( ioDataHandler );
        static_assert( Win32GPIODataHandler::PinCapacity >= (HWMap::InputPinCount + HWMap::OutputPinCount) );
        Win32GPIODriver::Win32Config gpioaConfig[] = {
            // GPIOA0 = BTN_VA
            { 0, "BTN_VA", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA1 = BTN_TC
            { 1, "BTN_TC", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA2 = BTN_SK
            { 2, "BTN_SK", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA6 = MON_5V_MB
            { 6, "MON_5V_MB", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA7 = MON_5V_MH
            { 7, "MON_5V_MH", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA8 = MCO (Don't enable MCO by default, for testing only. When configured as MCO = Alternate; Pull-None; Push-Pull; High Speed)
            { 8, "MCO", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA9 = MICRO_TX
            { 9, "MICRO_TX", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOA10 = MICRO_RX
            { 10, "MICRO_RX", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA11 = XBUS_RX
            { 11, "XBUS_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOA12 = XBUS_TX
            { 12, "XBUS_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOA13 = JTAG_TMS
            { 13, "JTAG_TMS", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA14 = JTAG_TCK
            { 14, "JTAG_TCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA15 = JTAG_TDI
            { 15, "JTAG_TDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
        };
        static Win32GPIODriver gpioa((uint32_t)HWMap::GPIOPort::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiobConfig[] = {
            // GPIOB0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB3 = JTAG_TDO
            { 3, "JTAG_TDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOB4 = JTAG_TRST
            { 4, "JTAG_TRST", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOB5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB7 = DBG_GPIO
            { 7, "DBG_GPIO", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOB8 = LED_HDL_SCL
            { 8, "LED_HDL_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB9 = LED_HDL_SDA
            { 9, "LED_HDL_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB10 = MEM_HOLD
            { 10, "MEM_HOLD", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOB11 = MEM_WP
            { 11, "MEM_WP", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOB12 = MEM_CS
            { 12, "MEM_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOB13 = MEM_SCK
            { 13, "MEM_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB14 = MEM_SDO
            { 14, "MEM_SDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB15 = MEM_SDI
            { 15, "MEM_SDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
        };
        static Win32GPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiocConfig[] = {
            // GPIOC0 = MAG_R
            { 0, "MAG_R", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC1 = MAG_X
            { 1, "MAG_X", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC2 = MAG_Y
            { 2, "MAG_Y", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC3 = MON_48V
            { 3, "MON_48V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC4 = MON_5V
            { 4, "MON_5V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC5 = MON_5V_MS
            { 5, "MON_5V_MS", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC6 = LED_BAS_SDI
            { 6, "LED_BAS_SDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC7 = LED_BAS_EN
            { 7, "LED_BAS_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC8 = LED_BAS_SCK
            { 8, "LED_BAS_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC11 = PWR_GD
            { 11, "PWR_GD", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC13 = BNOTA
            { 13, "BNOTA", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC14 = LED_GRN
            { 14, "LED_GRN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC15 = LED_RED
            { 15, "LED_RED", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiodConfig[] = {
            // GPIOD0 = MUX_MON
            { 0, "MUX_MON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD1 = MUX_NOREQ
            { 1, "MUX_NOREQ", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD2 = MUX_REQ
            { 2, "MUX_REQ", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD5 = DBG_TX
            { 5, "DBG_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD6 = DBG_RX
            { 6, "DBG_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpiod((uint32_t)HWMap::GPIOPort::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpioeConfig[] = {
            // GPIOE0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioe((uint32_t)HWMap::GPIOPort::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiofConfig[] = {
            // GPIOF0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpiof((uint32_t)HWMap::GPIOPort::GPIOF, gpiofConfig, NUM_ELEMS(gpiofConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config hdl_warningConfig[] = {
            // HDL_Warning0 = LED_WARNING_MANUAL
            { 0, "LED_WARNING_MANUAL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning1 = LEDS1_PWM0 (Not Connected - used as a way of changing ALL PWM0 Outputs with a meaningful name.)
            { 1, "LEDS1_PWM0", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning2 = LED_SKIM_FAULT_YELLOW
            { 2, "LED_SKIM_FAULT_YELLOW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning3 = LEDS1_PWM1 (Not Connected - used as a way of changing ALL PWM1 Outputs with a meaningful name.)
            { 3, "LEDS1_PWM1", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // HDL_Warning4 = LED_SKIM_FAULT_GREEN
            { 4, "LED_SKIM_FAULT_GREEN", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // HDL_Warning6 = LED_SKIM_FAULT_RED
            { 6, "LED_SKIM_FAULT_RED", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // HDL_Warning8 = LED_WARNING_1
            { 8, "LED_WARNING_1", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // HDL_Warning10 = LED_WARNING_2
            { 10, "LED_WARNING_2", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // HDL_Warning12 = LED_WARNING_3
            { 12, "LED_WARNING_3", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // HDL_Warning14 = LED_WARNING_4
            { 14, "LED_WARNING_4", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Warning15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32PCA9532PWMGPIODriver hdl_warning((uint32_t)HWMap::GPIOPort::HDL_Warning, hdl_warningConfig, NUM_ELEMS(hdl_warningConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config hdl_indicationConfig[] = {
            // HDL_Indication0 = SW_PLUS
            { 0, "SW_PLUS", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // HDL_Indication1 = LED_STATUS_PLUS
            { 1, "LED_STATUS_PLUS", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Indication2 = Indication_PWM0 (Not Connected - used as a way of changing ALL PWM0 Outputs with a meaningful name.)
            { 2, "Indication_PWM0", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Indication3 = SW_HOLD
            { 3, "SW_HOLD", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // HDL_Indication4 = LED_STATUS_HOLD
            { 4, "LED_STATUS_HOLD", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Indication5 = Indication_PWM1 (Not Connected - used as a way of changing ALL PWM1 Outputs with a meaningful name.)
            { 5, "Indication_PWM1", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // HDL_Indication6 = SW_MINUS
            { 6, "SW_MINUS", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // HDL_Indication7 = LED_STATUS_MINUS
            { 7, "LED_STATUS_MINUS", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Indication8 = LED_ANCHOR1
            { 8, "LED_ANCHOR1", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Indication9 = LED_DIMANCHOR1
            { 9, "LED_DIMANCHOR1", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // HDL_Indication10 = LED_ANCHOR2
            { 10, "LED_ANCHOR2", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Indication11 = LED_DIMANCHOR2
            { 11, "LED_DIMANCHOR2", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // HDL_Indication12 = LED_BOAT
            { 12, "LED_BOAT", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Indication13 = LED_DIMBOAT
            { 13, "LED_DIMBOAT", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // HDL_Indication14 = LED_ARROW
            { 14, "LED_ARROW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // HDL_Indication15 = LED_DIMARROW
            { 15, "LED_DIMARROW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
        };
        static Win32PCA9532PWMGPIODriver hdl_indication((uint32_t)HWMap::GPIOPort::HDL_Indication, hdl_indicationConfig, NUM_ELEMS(hdl_indicationConfig), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOF] = &gpiof;
        _pGPIO[(uint32_t)HWMap::GPIOPort::HDL_Warning] = &hdl_warning;
        _pGPIO[(uint32_t)HWMap::GPIOPort::HDL_Indication] = &hdl_indication;
    }
    {
        // Win32 ADC Drivers
        static Win32ADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc2( (uint16_t)HWMap::ADCPort::ADC2, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::ADC2] = &adc2;
    }
    {
        // Win32 CAN Drivers
        // Schematic name PENDING
        char crossDefaultPipe[50];
        BuildChannelName( crossDefaultPipe, "CANCross" );
        const char* pCrossChannelName = Configuration::Get("pipe", "CANCross", NULL, crossDefaultPipe);
        USHORT crossUdpPort = GetUDPPort(pCrossChannelName);
        if ( crossUdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("Cross UDP ChannelName=%s, Port=%d", pCrossChannelName, crossUdpPort);
            // In this implementation, Win32Sockets are UDP Sockets:
            static Win32MulticastSocketDriver can1Socket(crossUdpPort);
            static CANOverSocketDriver can1CAN(can1Socket);
            _pCAN[(uint32_t)HWMap::CANPort::Cross] = &can1CAN;
        }
    }
    {
        // Win32 ExternalInterrupt Drivers


        static Win32ExternalInterruptDataHandler externalInterruptDataHandler( ioDataHandler );
        Win32ExternalInterruptDriver::Config internalConfigs[] = {
            // GPIOB.8 = I2C1
            (Win32ExternalInterruptDriver::Config)( (8 & Win32ExternalInterruptDriver::Config::PinMask) + (0x10 & Win32ExternalInterruptDriver::Config::PortMask) + Win32ExternalInterruptDriver::Config::BothEdges ),
        };
        static Win32ExternalInterruptDriver externalInterruptInternal(internalConfigs, NUM_ELEMS(internalConfigs), externalInterruptDataHandler);
        _pExternalInterrupts[(uint32_t)HWMap::ExternalInterruptDevice::Internal] = &externalInterruptInternal;
    }
    {
        // Win32 USART Drivers
        char usartPipeName[MAX_PATH];
        CreateDataHandlerPipeName( usartPipeName, MAX_PATH, "USART");
        static Blocking::Event usartrx = psimulationEventGroup->MakeEvent();
        static Blocking::Event usartup = psimulationEventGroup->MakeEvent();
        static Win32USARTDataHandler usartDataHandler(usartPipeName, &usartrx, &usartup);
        // Schematic name MICRO
        {   // USARTPort::PeerMicroLink
            char peermicrolinkChannelName[50];
            BuildChannelName( peermicrolinkChannelName, "PeerMicroLink" );
            USHORT peermicrolinkUdpPort = GetUDPPort(peermicrolinkChannelName);
            if (peermicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver peermicrolinkSocket(peermicrolinkUdpPort);
                static USARTOverSocketDriver usart1(peermicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart1;
            } //
        }
        {   // USARTPort::Debug - overridden in HALGen to do nothing
            static NullUSARTDriver usart2;
            _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart2;
        }
        {   // USARTPort::LED_BAS
            //static Blocking::Event usart6rx = pEventGroup->MakeEvent();
            USARTDriver::Config usart6Config = (USARTDriver::Config)(USARTDriver::Config::SynchronousMode
                + USARTDriver::Config::TxOnlySimplex
                + USARTDriver::Config::ClockMode0
                + USARTDriver::Config::DataBits8
                + USARTDriver::Config::StopBits1
                + USARTDriver::Config::ParityOff
                + USARTDriver::Config::ClockLastBit
                + USARTDriver::Config::MSBitFirst);
            // Note: USARTOverPipeDriver (raw pipe) is default in Linux, Win32 will default to USARTDriver (formatted messages).
            // This will bite you when you want a Win32USARTOverPipeDriver (raw) or a LinuxUSARTDriver (formatted messages/actual Hardware) in HALGen.
            static Win32USARTDriver usart6((uint32_t)HWMap::USARTPort::LED_BAS, usart6Config, usartDataHandler, nullptr);
            _pUSART[(uint32_t)HWMap::USARTPort::LED_BAS] = &usart6;
        } //
    }
    {
        // Win32 SPI Master Drivers
        static Win32SPIDataHandler spiDataHandler( ioDataHandler );
        //
        static Win32SPIMasterDriver spi2( (uint32_t)HWMap::SPIPort::MEM, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::MEM] = &spi2;
    }
    {
        // Win32 NV Drivers
        char nvStoreFileName[MAX_PATH];
        // Simulated MB85RSxxx FRAM driver
        CreateNVStoreFileName(nvStoreFileName, MAX_PATH, "FRAM");
        static Win32NVDriver fram(131072, nvStoreFileName);
        _pNV[(uint32_t)HWMap::NVPort::FRAM] = &fram;
    }
    {
        // Win32 PWM Drivers
        static Win32PWMDataHandler pwmDataHandler( ioDataHandler );
        static Win32PWMDriver baseleddriver((uint16_t)HWMap::PWMPort::BaseLEDDriver, pwmDataHandler);
        // NOTE: This Driver has already been created as a GPIODriver above.
        // NOTE that the name of this PWM (HDL_Warning) MUST match the name used for the GPIO!
        Win32PCA9532PWMGPIODriver* phdl_warning = static_cast<Win32PCA9532PWMGPIODriver*>(_pGPIO[(uint32_t)HWMap::GPIOPort::HDL_Warning]);
        phdl_warning->SetupPWMDriver((uint16_t)HWMap::PWMPort::HDL_Warning, &pwmDataHandler);
        // NOTE: This Driver has already been created as a GPIODriver above.
        // NOTE that the name of this PWM (HDL_Indication) MUST match the name used for the GPIO!
        Win32PCA9532PWMGPIODriver* phdl_indication = static_cast<Win32PCA9532PWMGPIODriver*>(_pGPIO[(uint32_t)HWMap::GPIOPort::HDL_Indication]);
        phdl_indication->SetupPWMDriver((uint16_t)HWMap::PWMPort::HDL_Indication, &pwmDataHandler);
        _pPWM[(uint32_t)HWMap::PWMPort::BaseLEDDriver] = &baseleddriver;
        _pPWM[(uint32_t)HWMap::PWMPort::HDL_Warning] = phdl_warning;
        _pPWM[(uint32_t)HWMap::PWMPort::HDL_Indication] = phdl_indication;
    }
    static Win32RTCDriver rtc;
    _prtc = &rtc;
}
// Local Functions


namespace
{
    char* PlaceAB( const char* pformat )
    {
        static char buffer[50];
        if ( Configuration::GetUInt( "HW", "microinstance" ) )
        {
            sprintf_s( buffer, sizeof( buffer ), pformat, 'B' );
        }
        else
        {
            sprintf_s( buffer, sizeof( buffer ), pformat, 'A' );
        }
        return buffer;
    }
    void BuildChannelName( char ( &output )[50], const char* pinput )
    {
        const char* punit = "MBU";
        // PCU0.MicroLink ... etc.
        sprintf_s( output, sizeof( output ), "%s%d.%s", punit, Configuration::GetUInt( "HW", "unitinstance" ), pinput );
    }
    void CreatePipeName( char* poutput, const int len, const char* pinput, const char* pdefaultPipeName, bool appendUnit )
    {
        if ( pinput == nullptr )
        {
            strcpy_s( poutput, len, Comms::Pipe::BaseName );
            if ( appendUnit )
            {
                sprintf_s( poutput, len, "%sMBU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            sprintf_s( poutput, len, "%s%s", poutput, pdefaultPipeName );
        }
        else
        {
            if ( pinput[0] != '\\' )
            {
                // Use the default base name
                strcpy_s( poutput, len, Comms::Pipe::BaseName );
            }
            else
            {
                // The input string includes the base name
                strcpy_s( poutput, len, RootPipeName );
            }
            if ( appendUnit )
            {
                sprintf_s( poutput, len, "%sMBU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strcat_s( poutput, len, pinput );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf_s( poutput, len, "%sMBU%umain%u.%s", Comms::Pipe::BaseName,
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pdriverType );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreatePipeDriverPipeName( char* poutput, const int len, const char* pname )
    {
        // Create a unique pipe name by appending the unit instance number to the pipe name specified
        sprintf_s( poutput, len, "%s\\%s_%u", RootPipeName, pname,
            Configuration::GetUInt( "HW", "unitinstance" ) );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateNVStoreFileName( char* poutput, const int len, const char* pname)
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf_s( poutput, len, "%s\\MBU%u\\main%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


