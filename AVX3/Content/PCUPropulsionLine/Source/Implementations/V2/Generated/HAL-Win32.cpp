/// HAL configuration for Win32 framework
///
/// Win32 HAL implementation for the main micro on PCU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Win32.cpp.tmpl -o Source/Implementations/V2/Generated/HAL-Win32.cpp ../../Platform/HJHardwareDefinitions/PCUmainF405h200HAL.xml Source/PCUmainF405h200HALoverride.xml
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
#include "HJHAL/Extensions/Win32AD7327ADCDriver.h"
#include "HJHAL/Extensions/Win32ISL28023ADCDriver.h"
#include "HJHAL/Extensions/Win32CANOverPipeDriver.h"
#include "HJHAL/CANOverSocketDriver.h"
#include "HJHAL/CANBridgedRingOverSocketDriver.h"
#include "HJHAL/Extensions/Win32CaptureDriver.h"
#include "HJHAL/Extensions/Win32DACDriver.h"
#include "HJHAL/Extensions/Win32ExternalInterruptDriver.h"
#include "HJHAL/Extensions/Win32GPIODriver.h"
#include "HJHAL/Extensions/Win32PulseInDriver.h"
#include "HJHAL/Extensions/Win32PotentiometerDriver.h"
#include "HJHAL/Extensions/Win32PWMDriver.h"
#include "HJHAL/Extensions/Win32SPIMasterDriver.h"
#include "HJHAL/Extensions/Win32RTCDriver.h"
#include "HJHAL/Extensions/Win32USARTDriver.h"
#include "HJHAL/USARTOverSocketDriver.h"
#include "HJHAL/Extensions/NullUSARTDriver.h"
#include "HJHAL/Extensions/Win32CaptureDriver.h"
#include "HJHAL/Extensions/Win32NVDriver.h"


#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "HJHAL/Extensions/Win32MulticastSocketDriver.h"


using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
// Local Data


uPDriver* HAL::_puPBase;
const uint32_t HAL::_naacs =  2;
AACDriver* HAL::_pAAC[HAL::_naacs];
const uint32_t HAL::_nadcs =  14;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 6;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 0;
RingDriver* HAL::_pRing[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nConstantCurrents = 0;
ConstantCurrentDriver* HAL::_pConstantCurrents[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nCaptures = 1;
CaptureDriver* HAL::_pCapture[HAL::_nCaptures];
const uint32_t HAL::_ndacs = 2;
DACDriver* HAL::_pDAC[HAL::_ndacs];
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


const uint32_t HAL::_ni2cs = 3;
I2CMasterDriver* HAL::_pI2C[HAL::_ni2cs];
const uint32_t HAL::_nimus = 0;
IMUDriver* HAL::_pIMU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnils = 3;
NILDriver* HAL::_pNIL[HAL::_nnils];
const uint32_t HAL::_nnvs = 1;
NVDriver* HAL::_pNV[HAL::_nnvs];
const uint32_t HAL::_npipes = 0;
PipeDriver* HAL::_pPipe[1];    // Really '0' but we can't have a zero-size array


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
            // GPIOA0 = OVERRIDE
            { 0, "OVERRIDE", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA1 = MUX_MON
            { 1, "MUX_MON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA2 = MEM_HOLD
            { 2, "MEM_HOLD", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOA3 = MEM_WP
            { 3, "MEM_WP", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOA4 = MEM_CS
            { 4, "MEM_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOA5 = MEM_SCK
            { 5, "MEM_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA6 = MEM_SDO
            { 6, "MEM_SDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA7 = MEM_SDI
            { 7, "MEM_SDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA8 = PWR_SCL
            { 8, "PWR_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOA9 = UP_BACKUP_TX
            { 9, "UP_BACKUP_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOA10 = UP_BACKUP_RX
            { 10, "UP_BACKUP_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOA11 = BUS_JET_RX
            { 11, "BUS_JET_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOA12 = BUS_JET_TX
            { 12, "BUS_JET_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOA13 = JTAG_TMS
            { 13, "JTAG_TMS", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA14 = JTAG_TCK
            { 14, "JTAG_TCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA15 = JTAG_TDI
            { 15, "JTAG_TDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
        };
        static Win32GPIODriver gpioa((uint32_t)HWMap::GPIOPort::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiobConfig[] = {
            // GPIOB0 = T_S_MON_FREQ
            { 0, "T_S_MON_FREQ", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 ) },
            // GPIOB1 = T_P_MON_FREQ
            { 1, "T_P_MON_FREQ", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 ) },
            // GPIOB2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB3 = JTAG_TDO
            { 3, "JTAG_TDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOB4 = JTAG_TRST
            { 4, "JTAG_TRST", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOB5 = BUS_SYS_RX
            { 5, "BUS_SYS_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOB6 = BUS_SYS_TX
            { 6, "BUS_SYS_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOB7 = DBG_GPIO
            { 7, "DBG_GPIO", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOB8 = T_SCL
            { 8, "T_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB9 = T_SDA
            { 9, "T_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB10 = G_SCL
            { 10, "G_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB11 = G_SDA
            { 11, "G_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB12 = T_P_BIAS_SYNC
            { 12, "T_P_BIAS_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOB13 = T_P_SCLK
            { 13, "T_P_SCLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB14 = T_P_MISO
            { 14, "T_P_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB15 = T_P_MOSI
            { 15, "T_P_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
        };
        static Win32GPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiocConfig[] = {
            // GPIOC0 = BUS_PWR_FLT
            { 0, "BUS_PWR_FLT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC1 = BUS_PWR_EN
            { 1, "BUS_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC2 = MON_5V
            { 2, "MON_5V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC5 = MON_3V3_T_C
            { 5, "MON_3V3_T_C", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC6 = UP_LOCAL_TX
            { 6, "UP_LOCAL_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC7 = UP_LOCAL_RX
            { 7, "UP_LOCAL_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC8 = PWR_EN
            { 8, "PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC9 = PWR_SDA
            { 9, "PWR_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOC10 = T_S_SCLK
            { 10, "T_S_SCLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC11 = T_S_MISO
            { 11, "T_S_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC12 = T_S_MOSI
            { 12, "T_S_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC13 = BNOTA
            { 13, "BNOTA", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC14 = LED_GRN
            { 14, "LED_GRN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC15 = LED_RED
            { 15, "LED_RED", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiodConfig[] = {
            // GPIOD0 = T_P_PWR_EN
            { 0, "T_P_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD1 = T_S_PWR_EN
            { 1, "T_S_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD2 = T_S_BIAS_SYNC
            { 2, "T_S_BIAS_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD3 = T_S_OUT_SYNC
            { 3, "T_S_OUT_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD4 = T_S_DAC_SYNC
            { 4, "T_S_DAC_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD5 = DBG_TX
            { 5, "DBG_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD6 = DBG_RX
            { 6, "DBG_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD7 = MUX_IS_REQD
            { 7, "MUX_IS_REQD", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD8 = UP_MAIN_TX
            { 8, "UP_MAIN_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD9 = UP_MAIN_RX
            { 9, "UP_MAIN_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD11 = PWR_INT_A
            { 11, "PWR_INT_A", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD12 = PWR_INT_B
            { 12, "PWR_INT_B", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD13 = ENG_RUNNING
            { 13, "ENG_RUNNING", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 ) },
            // GPIOD14 = SYS_PWR_ON
            { 14, "SYS_PWR_ON", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD15 = MUX_REQ
            { 15, "MUX_REQ", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
        };
        static Win32GPIODriver gpiod((uint32_t)HWMap::GPIOPort::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpioeConfig[] = {
            // GPIOE0 = T_S_OUT_EN
            { 0, "T_S_OUT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE1 = T_S_BIAS_RST
            { 1, "T_S_BIAS_RST", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE2 = T_S_IDLE_SW
            { 2, "T_S_IDLE_SW", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE3 = T_S_ALT_EN
            { 3, "T_S_ALT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE4 = T_S_ADC_CS
            { 4, "T_S_ADC_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE5 = T_S_DAC_SW
            { 5, "T_S_DAC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 ) },
            // GPIOE6 = T_S_OPEN_D
            { 6, "T_S_OPEN_D", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 ) },
            // GPIOE7 = T_P_BIAS_RST
            { 7, "T_P_BIAS_RST", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE8 = T_P_ALT_EN
            { 8, "T_P_ALT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE9 = T_P_DAC_SW
            { 9, "T_P_DAC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // GPIOE10 = T_P_IDLE_SW
            { 10, "T_P_IDLE_SW", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE11 = T_P_OUT_EN
            { 11, "T_P_OUT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE12 = T_P_ADC_CS
            { 12, "T_P_ADC_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE13 = T_P_DAC_SYNC
            { 13, "T_P_DAC_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE14 = T_P_OPEN_D
            { 14, "T_P_OPEN_D", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // GPIOE15 = T_P_OUT_SYNC
            { 15, "T_P_OUT_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpioe((uint32_t)HWMap::GPIOPort::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiogbConfig[] = {
            // GPIOGB0 = GB_NEUT
            { 0, "GB_NEUT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOGB1 = GB_DRV
            { 1, "GB_DRV", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOGB2 = GB_BACK
            { 2, "GB_BACK", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOGB3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB4 = RELAY1_ISON
            { 4, "RELAY1_ISON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB5 = RELAY2_ISON
            { 5, "RELAY2_ISON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB6 = RELAY1_ON
            { 6, "RELAY1_ON", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOGB7 = RELAY2_ON
            { 7, "RELAY2_ON", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOGB8 = GB_BACK_FB
            { 8, "GB_BACK_FB", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB9 = GB_NEUT_FB
            { 9, "GB_NEUT_FB", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB10 = GB_DRV_FB
            { 10, "GB_DRV_FB", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB14 = SHIFT_INHIBIT2
            { 14, "SHIFT_INHIBIT2", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOGB15 = SHIFT_INHIBIT1
            { 15, "SHIFT_INHIBIT1", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpiogb((uint32_t)HWMap::GPIOPort::GPIOGB, gpiogbConfig, NUM_ELEMS(gpiogbConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiothConfig[] = {
            // GPIOTH0 = TH_SELECT
            { 0, "TH_SELECT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOTH1 = T_DEC_SW
            { 1, "T_DEC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOTH2 = T_INC_SW
            { 2, "T_INC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOTH3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH4 = ENG_START_EN
            { 4, "ENG_START_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOTH5 = ENG_START_FB
            { 5, "ENG_START_FB", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH8 = ENG_LOCAL
            { 8, "ENG_LOCAL", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH9 = ENG_RUN
            { 9, "ENG_RUN", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH10 = ENG_DISENGAGE
            { 10, "ENG_DISENGAGE", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH11 = ROLLOVER
            { 11, "ROLLOVER", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOTH15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioth((uint32_t)HWMap::GPIOPort::GPIOTH, gpiothConfig, NUM_ELEMS(gpiothConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiopwrConfig[] = {
            // GPIOPWR0 = PWR_SHDN_GB
            { 0, "PWR_SHDN_GB", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOPWR1 = PWR_SHDN_LC
            { 1, "PWR_SHDN_LC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOPWR2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOPWR3 = PWR_SW_MON
            { 3, "PWR_SW_MON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOPWR4 = LC_CABLE_ON
            { 4, "LC_CABLE_ON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOPWR5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOPWR6 = PWR_SW_TO_B
            { 6, "PWR_SW_TO_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOPWR7 = PWR_SW_OVRD
            { 7, "PWR_SW_OVRD", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOPWR8 = KEY_SW_ON
            { 8, "KEY_SW_ON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOPWR9 = LC_PWR_OVRD
            { 9, "LC_PWR_OVRD", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOPWR10 = PWR_SHDN_B
            { 10, "PWR_SHDN_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOPWR11 = PWR_SHDN_A
            { 11, "PWR_SHDN_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOPWR12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOPWR13 = PWR_SHDN_VSL
            { 13, "PWR_SHDN_VSL", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOPWR14 = PWR_SHDN_JET_A
            { 14, "PWR_SHDN_JET_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOPWR15 = PWR_SHDN_JET_B
            { 15, "PWR_SHDN_JET_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpiopwr((uint32_t)HWMap::GPIOPort::GPIOPWR, gpiopwrConfig, NUM_ELEMS(gpiopwrConfig), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOGB] = &gpiogb;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOTH] = &gpioth;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOPWR] = &gpiopwr;
    }
    {
        // Win32 AAC Drivers
        static Win32AACDataHandler aacDataHandler( ioDataHandler );
        static Win32AACDriver t_p_outDriver((uint32_t)HWMap::AACPort::T_P_OUT, aacDataHandler);
        static Win32AACDriver t_s_outDriver((uint32_t)HWMap::AACPort::T_S_OUT, aacDataHandler);
        _pAAC[(uint32_t)HWMap::AACPort::T_P_OUT] = &t_p_outDriver;
        _pAAC[(uint32_t)HWMap::AACPort::T_S_OUT] = &t_s_outDriver;
    }
    {
        // Win32 ADC Drivers
        static Win32ADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        static Win32ISL28023ADCDriver gbmonitordrive( (uint16_t)HWMap::ADCPort::GBMonitorDrive, adcDataHandler );
        static Win32ISL28023ADCDriver gbmonitorneutral( (uint16_t)HWMap::ADCPort::GBMonitorNeutral, adcDataHandler );
        static Win32ISL28023ADCDriver gbmonitorbackflush( (uint16_t)HWMap::ADCPort::GBMonitorBackflush, adcDataHandler );
        static Win32ISL28023ADCDriver gbmonitorpower( (uint16_t)HWMap::ADCPort::GBMonitorPower, adcDataHandler );
        static Win32ADCDriver gbmonitorcontrol( (uint16_t)HWMap::ADCPort::GBMonitorControl, adcDataHandler, Voltage::FromConstant( 4.096 ) );
        static Win32ISL28023ADCDriver jetbusamonitor( (uint16_t)HWMap::ADCPort::JetBusAMonitor, adcDataHandler );
        static Win32ISL28023ADCDriver jetbusbmonitor( (uint16_t)HWMap::ADCPort::JetBusBMonitor, adcDataHandler );
        static Win32ISL28023ADCDriver vesselbusmonitor( (uint16_t)HWMap::ADCPort::VesselBusMonitor, adcDataHandler );
        static Win32ISL28023ADCDriver pwrinamonitor( (uint16_t)HWMap::ADCPort::PwrInAMonitor, adcDataHandler );
        static Win32ISL28023ADCDriver pwrinbmonitor( (uint16_t)HWMap::ADCPort::PwrInBMonitor, adcDataHandler );
        static Win32ADCDriver micropowermonitor( (uint16_t)HWMap::ADCPort::MicroPowerMonitor, adcDataHandler, Voltage::FromConstant( 4.096 ) );
        static Win32AD7327ADCDriver t_p_adc( (uint16_t)HWMap::ADCPort::T_P_ADC, adcDataHandler, Voltage::FromConstant( 10.0 ) );
        static Win32AD7327ADCDriver t_s_adc( (uint16_t)HWMap::ADCPort::T_S_ADC, adcDataHandler, Voltage::FromConstant( 10.0 ) );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorDrive] = &gbmonitordrive;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorNeutral] = &gbmonitorneutral;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorBackflush] = &gbmonitorbackflush;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorPower] = &gbmonitorpower;
        _pADC[(uint32_t)HWMap::ADCPort::GBMonitorControl] = &gbmonitorcontrol;
        _pADC[(uint32_t)HWMap::ADCPort::JetBusAMonitor] = &jetbusamonitor;
        _pADC[(uint32_t)HWMap::ADCPort::JetBusBMonitor] = &jetbusbmonitor;
        _pADC[(uint32_t)HWMap::ADCPort::VesselBusMonitor] = &vesselbusmonitor;
        _pADC[(uint32_t)HWMap::ADCPort::PwrInAMonitor] = &pwrinamonitor;
        _pADC[(uint32_t)HWMap::ADCPort::PwrInBMonitor] = &pwrinbmonitor;
        _pADC[(uint32_t)HWMap::ADCPort::MicroPowerMonitor] = &micropowermonitor;
        _pADC[(uint32_t)HWMap::ADCPort::T_P_ADC] = &t_p_adc;
        _pADC[(uint32_t)HWMap::ADCPort::T_S_ADC] = &t_s_adc;
    }
    {
        // Win32 CAN Drivers
        // Schematic name BUS_JET
        char propulsionlineDefaultPipe[50];
        BuildChannelName( propulsionlineDefaultPipe, "CANPropulsionLine" );
        const char* pPropulsionLineChannelName = Configuration::Get("pipe", "CANPropulsionLine", NULL, propulsionlineDefaultPipe);
        USHORT propulsionlineUdpPort = GetUDPPort(pPropulsionLineChannelName);
        if ( propulsionlineUdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("PropulsionLine UDP ChannelName=%s, Port=%d", pPropulsionLineChannelName, propulsionlineUdpPort);
            // In this implementation, Win32Sockets are UDP Sockets:
            static Win32MulticastSocketDriver can1Socket(propulsionlineUdpPort);
            static CANOverSocketDriver can1CAN(can1Socket);
            _pCAN[(uint32_t)HWMap::CANPort::PropulsionLine] = &can1CAN;
        }
        // Schematic name BUS_SYS
        char systemringDefaultPipe[50];
        BuildChannelName( systemringDefaultPipe, "CANSystemRing" );
        const char* pSystemRingChannelName = Configuration::Get("pipe", "CANSystemRing", NULL, systemringDefaultPipe);
        USHORT systemringUdpPort = GetUDPPort(pSystemRingChannelName);
        if ( systemringUdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("SystemRing UDP ChannelName=%s, Port=%d", pSystemRingChannelName, systemringUdpPort);
            // In this implementation, Win32Sockets are UDP Sockets:
            static Win32MulticastSocketDriver can2Socket(systemringUdpPort);
            static CANOverSocketDriver can2CAN(can2Socket);
            _pCAN[(uint32_t)HWMap::CANPort::SystemRing] = &can2CAN;
        }
    }
    {
        // Win32 Capture Driver
        static Win32CaptureDataHandler captureDataHandler( ioDataHandler );
        static Win32CaptureDriver captureTIM4((uint16_t)HWMap::CapturePort::Engine, captureDataHandler);
        _pCapture[(uint32_t)HWMap::CapturePort::Engine] = &captureTIM4;
    }
    {
        // Win32 ExternalInterrupt Drivers


        static Win32ExternalInterruptDataHandler externalInterruptDataHandler( ioDataHandler );
        Win32ExternalInterruptDriver::Config internalConfigs[] = {
            // GPIOD.11 = PWR_INT_A
            (Win32ExternalInterruptDriver::Config)( (11 & Win32ExternalInterruptDriver::Config::PinMask) + (0x30 & Win32ExternalInterruptDriver::Config::PortMask) + Win32ExternalInterruptDriver::Config::FallingEdge ),
            // GPIOD.12 = PWR_INT_B
            (Win32ExternalInterruptDriver::Config)( (12 & Win32ExternalInterruptDriver::Config::PinMask) + (0x30 & Win32ExternalInterruptDriver::Config::PortMask) + Win32ExternalInterruptDriver::Config::FallingEdge ),
        };
        static Win32ExternalInterruptDriver externalInterruptInternal(internalConfigs, NUM_ELEMS(internalConfigs), externalInterruptDataHandler);
        _pExternalInterrupts[(uint32_t)HWMap::ExternalInterruptDevice::Internal] = &externalInterruptInternal;
    }
    {
        // Win32 DAC Drivers
        static Win32DACDataHandler dacDataHandler( ioDataHandler );
        static Win32DACDriver t_p_dacDriver((uint32_t)HWMap::DACPort::T_P_DAC, dacDataHandler);
        static Win32DACDriver t_s_dacDriver((uint32_t)HWMap::DACPort::T_S_DAC, dacDataHandler);
        _pDAC[(uint32_t)HWMap::DACPort::T_P_DAC] = &t_p_dacDriver;
        _pDAC[(uint32_t)HWMap::DACPort::T_S_DAC] = &t_s_dacDriver;
    }
    {
        // Win32 USART Drivers
        char usartPipeName[MAX_PATH];
        CreateDataHandlerPipeName( usartPipeName, MAX_PATH, "USART");
        static Blocking::Event usartrx = psimulationEventGroup->MakeEvent();
        static Blocking::Event usartup = psimulationEventGroup->MakeEvent();
        static Win32USARTDataHandler usartDataHandler(usartPipeName, &usartrx, &usartup);
        {   // USARTPort::Debug - overridden in HALGen to do nothing
            static NullUSARTDriver usart2;
            _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart2;
        }
        // Schematic name UP_MAIN
        {   // USARTPort::PeerMicroLink
            char peermicrolinkChannelName[50];
            BuildChannelName( peermicrolinkChannelName, "PeerMicroLink" );
            USHORT peermicrolinkUdpPort = GetUDPPort(peermicrolinkChannelName);
            if (peermicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver peermicrolinkSocket(peermicrolinkUdpPort);
                static USARTOverSocketDriver usart3(peermicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart3;
            } //
        }
        // Schematic name UP_BACKUP
        {   // USARTPort::BackupMicroLink
            char backupmicrolinkChannelName[50];
            BuildChannelName( backupmicrolinkChannelName, "BackupMicroLink" );
            USHORT backupmicrolinkUdpPort = GetUDPPort(backupmicrolinkChannelName);
            if (backupmicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver backupmicrolinkSocket(backupmicrolinkUdpPort);
                static USARTOverSocketDriver usart1(backupmicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::BackupMicroLink] = &usart1;
            } //
        }
        // Schematic name UP_LOCAL
        {   // USARTPort::LocalMicroLink
            char localmicrolinkChannelName[50];
            BuildChannelName( localmicrolinkChannelName, "LocalMicroLink" );
            USHORT localmicrolinkUdpPort = GetUDPPort(localmicrolinkChannelName);
            if (localmicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver localmicrolinkSocket(localmicrolinkUdpPort);
                static USARTOverSocketDriver usart6(localmicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::LocalMicroLink] = &usart6;
            } //
        }
    }
    {
        // Win32 SPI Master Drivers
        static Win32SPIDataHandler spiDataHandler( ioDataHandler );
        //
        static Win32SPIMasterDriver spi1( (uint32_t)HWMap::SPIPort::Mem, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi1;
        //
        static Win32SPIMasterDriver spi2( (uint32_t)HWMap::SPIPort::T_P, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::T_P] = &spi2;
        //
        static Win32SPIMasterDriver spi3( (uint32_t)HWMap::SPIPort::T_S, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::T_S] = &spi3;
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
        // Win32 NV Drivers
        char nvStoreFileName[MAX_PATH];
        // Simulated MB85RSxxx FRAM driver
        CreateNVStoreFileName(nvStoreFileName, MAX_PATH, "FRAM");
        static Win32NVDriver fram(131072, nvStoreFileName);
        _pNV[(uint32_t)HWMap::NVPort::FRAM] = &fram;
    }
    {
        // Win32 Potentiometer Drivers
        static Win32PotentiometerDataHandler potDataHandler( ioDataHandler );
        // Primary Throttle Bias
        static Win32PotentiometerDriver t_p_biasDriver((uint32_t)HWMap::PotentiometerPort::T_P_BIAS, potDataHandler);
        // Secondary Throttle Bias
        static Win32PotentiometerDriver t_s_biasDriver((uint32_t)HWMap::PotentiometerPort::T_S_BIAS, potDataHandler);
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::T_P_BIAS] = &t_p_biasDriver;
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::T_S_BIAS] = &t_s_biasDriver;
    }
    {
        // Win32 Pulse In Drivers
        static Win32PulseInDataHandler pulseInDataHandler( ioDataHandler );
        static Win32PulseInDriver throttlemonitor((uint16_t)HWMap::PulseInPort::ThrottleMonitor, pulseInDataHandler);
        _pPulseIn[(uint32_t)HWMap::PulseInPort::ThrottleMonitor] = &throttlemonitor;
    }
    {
        // Win32 PWM Drivers
        static Win32PWMDataHandler pwmDataHandler( ioDataHandler );
        static Win32PWMDriver t_p_pwm((uint16_t)HWMap::PWMPort::T_P_PWM, pwmDataHandler);
        static Win32PWMDriver t_s_pwm((uint16_t)HWMap::PWMPort::T_S_PWM, pwmDataHandler);
        _pPWM[(uint32_t)HWMap::PWMPort::T_P_PWM] = &t_p_pwm;
        _pPWM[(uint32_t)HWMap::PWMPort::T_S_PWM] = &t_s_pwm;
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
        const char* punit = "PCU";
        // For PCUMain, map BackupMicroLink to MainA/BMicrolink
        if ( pinput == "BackupMicroLink" )
        {
            pinput = PlaceAB( "Main%cMicroLink" );
        }
        // Map PCUx.LocalMicroLink to LCUx.PCUMainA/BMicrolink
        else if ( pinput == "LocalMicroLink" )
        {
            pinput = PlaceAB( "PCUMain%cMicroLink" );
            punit = "LCU"; // channel name has 'LCU' unit designator
        }
        else
        {
        }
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
                sprintf_s( poutput, len, "%sPCU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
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
                sprintf_s( poutput, len, "%sPCU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strcat_s( poutput, len, pinput );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf_s( poutput, len, "%sPCU%umain%u.%s", Comms::Pipe::BaseName,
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
        sprintf_s( poutput, len, "%s\\PCU%u\\main%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


