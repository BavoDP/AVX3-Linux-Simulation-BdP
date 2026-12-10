/// HAL configuration for Win32 framework
///
/// Win32 HAL implementation for the main micro on CCU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Win32.cpp.tmpl -o Source/Generated/HAL-Win32.cpp ../../Platform/HJHardwareDefinitions/CCUmainF469h100HAL.xml Source/CCUmainF469h100HALoverride.xml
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
#include "HJHAL/Extensions/Win32PGA116ADCDriver.h"
#include "HJHAL/Extensions/Win32CANOverPipeDriver.h"
#include "HJHAL/CANOverSocketDriver.h"
#include "HJHAL/CANBridgedRingOverSocketDriver.h"
#include "HJHAL/Extensions/Win32CaptureDriver.h"
#include "HJHAL/Extensions/Win32ConstantCurrentDriver.h"
#include "HJHAL/Extensions/Win32DACDriver.h"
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
const uint32_t HAL::_naacs =  0;
AACDriver* HAL::_pAAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nadcs =  13;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 3;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 1;
RingDriver* HAL::_pRing[HAL::_nRings];
const uint32_t HAL::_nConstantCurrents = 1;
ConstantCurrentDriver* HAL::_pConstantCurrents[HAL::_nConstantCurrents];
const uint32_t HAL::_nCaptures = 1;
CaptureDriver* HAL::_pCapture[HAL::_nCaptures];
const uint32_t HAL::_ndacs = 2;
DACDriver* HAL::_pDAC[HAL::_ndacs];
const uint32_t HAL::_nethernets = 0;;
EthernetDriver* HAL::_pEthernet[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 11;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{   // Not required for Win32 - it doesn't do Boot Instructions
    UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX,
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
const uint32_t HAL::_npipes = 0;
PipeDriver* HAL::_pPipe[1];    // Really '0' but we can't have a zero-size array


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
            // GPIOA0 = MON_24V
            { 0, "MON_24V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA1 = SNS_VOUT
            { 1, "SNS_VOUT", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA2 = MICRO_TX
            { 2, "MICRO_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOA3 = MICRO_RX
            { 3, "MICRO_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOA4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA6 = MON_9V_REV
            { 6, "MON_9V_REV", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA7 = MON_9V_STR
            { 7, "MON_9V_STR", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA8 = EG_SCL
            { 8, "EG_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOA9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA12 = ENG_START_FB
            { 12, "ENG_START_FB", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA13 = JTAG_TMS
            { 13, "JTAG_TMS", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA14 = JTAG_TCK
            { 14, "JTAG_TCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA15 = JTAG_TDI
            { 15, "JTAG_TDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
        };
        static Win32GPIODriver gpioa((uint32_t)HWMap::GPIOPort::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiobConfig[] = {
            // GPIOB0 = MON_3V3_J
            { 0, "MON_3V3_J", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOB1 = MON_3V3_EG
            { 1, "MON_3V3_EG", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOB2 = BOOT1
            { 2, "BOOT1", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB3 = JTAG_TDO
            { 3, "JTAG_TDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOB4 = JTAG_TRST
            { 4, "JTAG_TRST", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOB5 = DBG_GPIO
            { 5, "DBG_GPIO", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB6 = SNS_SCL
            { 6, "SNS_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB7 = SNS_SDA
            { 7, "SNS_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB10 = T_S_SCK
            { 10, "T_S_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB11 = T_P_DAC_SW
            { 11, "T_P_DAC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // GPIOB12 = BUS_SE_RX
            { 12, "BUS_SE_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOB13 = BUS_SE_TX
            { 13, "BUS_SE_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOB14 = T_S_MISO
            { 14, "T_S_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB15 = T_S_MOSI
            { 15, "T_S_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
        };
        static Win32GPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiocConfig[] = {
            // GPIOC0 = MON_POS_PWR
            { 0, "MON_POS_PWR", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC1 = STR
            { 1, "STR", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC2 = REV
            { 2, "REV", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC3 = MON_5V
            { 3, "MON_5V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC4 = MON_13V2_J
            { 4, "MON_13V2_J", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC5 = MON_5V_J
            { 5, "MON_5V_J", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC7 = SPWR_STR_EN
            { 7, "SPWR_STR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC8 = SPWR_REV_EN
            { 8, "SPWR_REV_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC9 = EG_SDA
            { 9, "EG_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOC10 = SOL_SCK
            { 10, "SOL_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC11 = SOL_MISO
            { 11, "SOL_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC12 = SOL_CS
            { 12, "SOL_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC13 = BNOTA
            { 13, "BNOTA", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC14 = IMU_INT
            { 14, "IMU_INT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiodConfig[] = {
            // GPIOD0 = BUS_SS_RX
            { 0, "BUS_SS_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOD1 = BUS_SS_TX
            { 1, "BUS_SS_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOD2 = SOL_EN
            { 2, "SOL_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD3 = JET_POS4
            { 3, "JET_POS4", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD4 = JET_POS2
            { 4, "JET_POS2", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD5 = JET_POS1
            { 5, "JET_POS1", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD6 = SOL_MOSI
            { 6, "SOL_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOD7 = PWR_EN
            { 7, "PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD8 = T_S_PWR_EN
            { 8, "T_S_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD9 = T_S_UNUSED
            { 9, "T_S_UNUSED", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD10 = T_S_DAC_SYNC
            { 10, "T_S_DAC_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD11 = T_S_ALT_EN
            { 11, "T_S_ALT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD12 = T_S_MON_FREQ
            { 12, "T_S_MON_FREQ", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 ) },
            // GPIOD13 = T_S_BIAS_ON
            { 13, "T_S_BIAS_ON", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD14 = T_S_ADC_CS
            { 14, "T_S_ADC_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD15 = T_S_BIAS_SYNC
            { 15, "T_S_BIAS_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpiod((uint32_t)HWMap::GPIOPort::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpioeConfig[] = {
            // GPIOE0 = DBG_RX
            { 0, "DBG_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOE1 = DBG_TX
            { 1, "DBG_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOE2 = KEY_SW_ON
            { 2, "KEY_SW_ON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE3 = ENG_RUN
            { 3, "ENG_RUN", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE7 = MUX_REQ
            { 7, "MUX_REQ", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE8 = MUX_MON
            { 8, "MUX_MON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE9 = T_P_MON_FREQ
            { 9, "T_P_MON_FREQ", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // GPIOE10 = T_P_OUT_EN
            { 10, "T_P_OUT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE11 = T_P_ALT_EN
            { 11, "T_P_ALT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE12 = T_P_SCK
            { 12, "T_P_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOE13 = T_P_MISO
            { 13, "T_P_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOE14 = T_P_MOSI
            { 14, "T_P_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOE15 = T_P_BIAS_ON
            { 15, "T_P_BIAS_ON", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpioe((uint32_t)HWMap::GPIOPort::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiofConfig[] = {
            // GPIOF0 = PWR_SDA
            { 0, "PWR_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOF1 = PWR_SCL
            { 1, "PWR_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOF2 = GB_FB1
            { 2, "GB_FB1", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF3 = SHIFT_INHIBIT
            { 3, "SHIFT_INHIBIT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF5 = MEM_HOLD
            { 5, "MEM_HOLD", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOF6 = MEM_CS
            { 6, "MEM_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOF7 = MEM_SCK
            { 7, "MEM_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOF8 = MEM_SDO
            { 8, "MEM_SDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOF9 = MEM_SDI
            { 9, "MEM_SDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOF10 = MEM_WP
            { 10, "MEM_WP", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOF11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF14 = LED_RED
            { 14, "LED_RED", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOF15 = LED_GRN
            { 15, "LED_GRN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpiof((uint32_t)HWMap::GPIOPort::GPIOF, gpiofConfig, NUM_ELEMS(gpiofConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiogConfig[] = {
            // GPIOG0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG1 = MUX_IS_REQD
            { 1, "MUX_IS_REQD", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG2 = T_P_PWR_EN
            { 2, "T_P_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOG3 = T_P_UNUSED
            { 3, "T_P_UNUSED", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG4 = T_P_DAC_SYNC
            { 4, "T_P_DAC_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOG5 = T_P_BIAS_SYNC
            { 5, "T_P_BIAS_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOG6 = T_P_ADC_CS
            { 6, "T_P_ADC_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOG7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG10 = SNS_EN
            { 10, "SNS_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOG11 = SNS_CS
            { 11, "SNS_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOG12 = SNS_MISO
            { 12, "SNS_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOG13 = SNS_SCLK
            { 13, "SNS_SCLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOG14 = SNS_MOSI
            { 14, "SNS_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOG15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpiog((uint32_t)HWMap::GPIOPort::GPIOG, gpiogConfig, NUM_ELEMS(gpiogConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiohConfig[] = {
            // GPIOH0 = OSC
            { 0, "OSC", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH2 = PWR_INT_A
            { 2, "PWR_INT_A", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH3 = PWR_INT_B
            { 3, "PWR_INT_B", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH4 = PWR_GD
            { 4, "PWR_GD", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH5 = STN_ON
            { 5, "STN_ON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH6 = T_S_DAC_SW
            { 6, "T_S_DAC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOH7 = T_S_OUT_EN
            { 7, "T_S_OUT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpioh((uint32_t)HWMap::GPIOPort::GPIOH, gpiohConfig, NUM_ELEMS(gpiohConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpioiConfig[] = {
            // GPIOI0 = SOL_PHASE
            { 0, "SOL_PHASE", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOI1 = SOL_FAULT
            { 1, "SOL_FAULT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI3 = SOL_RESET
            { 3, "SOL_RESET", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOI4 = POS_PWR_12V
            { 4, "POS_PWR_12V", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOI5 = ENG_RUN
            { 5, "ENG_RUN", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 ) },
            // GPIOI6 = SNS_RPM
            { 6, "SNS_RPM", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 ) },
            // GPIOI7 = POS_4TO20
            { 7, "POS_4TO20", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOI8 = ENG_DISEN
            { 8, "ENG_DISEN", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI9 = ENG_LOCAL
            { 9, "ENG_LOCAL", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI10 = STN_PWR_EN
            { 10, "STN_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOI11 = GB_FB2
            { 11, "GB_FB2", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioi((uint32_t)HWMap::GPIOPort::GPIOI, gpioiConfig, NUM_ELEMS(gpioiConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiosnsConfig[] = {
            // GPIOSNS0 = SNS_PWR_12V_D
            { 0, "SNS_PWR_12V_D", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOSNS1 = SNS_PWR_12V_C
            { 1, "SNS_PWR_12V_C", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOSNS2 = SNS_PWR_12V_B
            { 2, "SNS_PWR_12V_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOSNS3 = SNS_PWR_12V_A
            { 3, "SNS_PWR_12V_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOSNS4 = SNS_PULLDOWN_C
            { 4, "SNS_PULLDOWN_C", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOSNS5 = SNS_PULLDOWN_B
            { 5, "SNS_PULLDOWN_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOSNS6 = SNS_PULLDOWN_A
            { 6, "SNS_PULLDOWN_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOSNS7 = SNS_PULLUP_C
            { 7, "SNS_PULLUP_C", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOSNS8 = SNS_PWR_12V_RPM
            { 8, "SNS_PWR_12V_RPM", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOSNS9 = SNS_PULLUP_B
            { 9, "SNS_PULLUP_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOSNS10 = SNS_PULLUP_A
            { 10, "SNS_PULLUP_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOSNS11 = SNS_PULLDOWN_D
            { 11, "SNS_PULLDOWN_D", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOSNS12 = SNS_PULLUP_D
            { 12, "SNS_PULLUP_D", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOSNS13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOSNS14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOSNS15 = SNS_PWR_EN
            { 15, "SNS_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpiosns((uint32_t)HWMap::GPIOPort::GPIOSNS, gpiosnsConfig, NUM_ELEMS(gpiosnsConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpioegConfig[] = {
            // GPIOEG0 = GB_BACK
            { 0, "GB_BACK", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG1 = GB_NEUT
            { 1, "GB_NEUT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG2 = GB_DRV
            { 2, "GB_DRV", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG3 = ENG_START_EN
            { 3, "ENG_START_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG4 = TH_SELECT
            { 4, "TH_SELECT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG5 = TH_IDLE_SW
            { 5, "TH_IDLE_SW", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG6 = TH_DEC_SW
            { 6, "TH_DEC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG7 = TH_INC_SW
            { 7, "TH_INC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG8 = INLED_BLUE
            { 8, "INLED_BLUE", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG9 = INLED_WHITE
            { 9, "INLED_WHITE", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG10 = OUTLED_BLUE
            { 10, "OUTLED_BLUE", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG11 = OUTLED_WHITE
            { 11, "OUTLED_WHITE", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOEG12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOEG13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOEG14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOEG15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioeg((uint32_t)HWMap::GPIOPort::GPIOEG, gpioegConfig, NUM_ELEMS(gpioegConfig), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOF] = &gpiof;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOG] = &gpiog;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOH] = &gpioh;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOI] = &gpioi;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOSNS] = &gpiosns;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOEG] = &gpioeg;
    }
    {
        // Win32 ADC Drivers
        static Win32ADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc2( (uint16_t)HWMap::ADCPort::ADC2, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc3( (uint16_t)HWMap::ADCPort::ADC3, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        static Win32ISL28023ADCDriver egmonitordrive( (uint16_t)HWMap::ADCPort::EGMonitorDrive, adcDataHandler );
        static Win32ISL28023ADCDriver egmonitorneutral( (uint16_t)HWMap::ADCPort::EGMonitorNeutral, adcDataHandler );
        static Win32ISL28023ADCDriver egmonitorbackflush( (uint16_t)HWMap::ADCPort::EGMonitorBackflush, adcDataHandler );
        static Win32ISL28023ADCDriver pwrpowerinputa( (uint16_t)HWMap::ADCPort::PWRPowerInputA, adcDataHandler );
        static Win32ISL28023ADCDriver pwrpowerinputb( (uint16_t)HWMap::ADCPort::PWRPowerInputB, adcDataHandler );
        static Win32ISL28023ADCDriver pwrstationa( (uint16_t)HWMap::ADCPort::PWRStationA, adcDataHandler );
        static Win32ISL28023ADCDriver pwrstationb( (uint16_t)HWMap::ADCPort::PWRStationB, adcDataHandler );
        static Win32AD7327ADCDriver t_p_adc( (uint16_t)HWMap::ADCPort::T_P_ADC, adcDataHandler, Voltage::FromConstant( 10.0 ) );
        static Win32AD7327ADCDriver t_s_adc( (uint16_t)HWMap::ADCPort::T_S_ADC, adcDataHandler, Voltage::FromConstant( 10.0 ) );
        static Win32PGA116ADCDriver sns( (uint16_t)HWMap::ADCPort::SNS, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::ADC2] = &adc2;
        _pADC[(uint32_t)HWMap::ADCPort::ADC3] = &adc3;
        _pADC[(uint32_t)HWMap::ADCPort::EGMonitorDrive] = &egmonitordrive;
        _pADC[(uint32_t)HWMap::ADCPort::EGMonitorNeutral] = &egmonitorneutral;
        _pADC[(uint32_t)HWMap::ADCPort::EGMonitorBackflush] = &egmonitorbackflush;
        _pADC[(uint32_t)HWMap::ADCPort::PWRPowerInputA] = &pwrpowerinputa;
        _pADC[(uint32_t)HWMap::ADCPort::PWRPowerInputB] = &pwrpowerinputb;
        _pADC[(uint32_t)HWMap::ADCPort::PWRStationA] = &pwrstationa;
        _pADC[(uint32_t)HWMap::ADCPort::PWRStationB] = &pwrstationb;
        _pADC[(uint32_t)HWMap::ADCPort::T_P_ADC] = &t_p_adc;
        _pADC[(uint32_t)HWMap::ADCPort::T_S_ADC] = &t_s_adc;
        _pADC[(uint32_t)HWMap::ADCPort::SNS] = &sns;
    }
    {
        // Win32 CAN Drivers
        // Bridged Cross Bus. Schematic names are BUS_SS and BUS_SA
        USHORT crossbusUdpPortCAN1 = GetUDPPort(Configuration::Get("pipe", "CANCrossBusCAN1"));
        USHORT crossbusUdpPortCAN2 = GetUDPPort(Configuration::Get("pipe", "CANCrossBusCAN2"));
        if ( crossbusUdpPortCAN1 && crossbusUdpPortCAN2 )
        {
            // In this implementation, Win32Sockets are UDP Sockets:
            static Win32MulticastSocketDriver crossbusSocketCAN1( crossbusUdpPortCAN1 );
            static Win32MulticastSocketDriver crossbusSocketCAN2( crossbusUdpPortCAN2 );
            static CANBridgedRingOverSocketDriver crossbusCAN( crossbusSocketCAN1, crossbusSocketCAN2 );
            _pCAN[(uint32_t)HWMap::CANPort::CrossBus] = &crossbusCAN;
            _pRing[(uint32_t)HWMap::RingPort::CrossBus] = &crossbusCAN;
        }
    }
    {
        // Win32 Capture Driver
        static Win32CaptureDataHandler captureDataHandler( ioDataHandler );
        static Win32CaptureDriver captureTIM8((uint16_t)HWMap::CapturePort::Engine, captureDataHandler);
        _pCapture[(uint32_t)HWMap::CapturePort::Engine] = &captureTIM8;
    }
    {
        // Win32 ConstantCurrent Drivers
        static Win32ConstantCurrentDataHandler constCurrentDataHandler( ioDataHandler );
        static Win32ConstantCurrentDriver solDriver("SOL", (uint32_t)HWMap::ConstantCurrentDevice::SOL, constCurrentDataHandler);
        _pConstantCurrents[(uint32_t)HWMap::ConstantCurrentDevice::SOL] = &solDriver;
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
        {   // USARTPort::MicroLink
            char microlinkChannelName[50];
            BuildChannelName( microlinkChannelName, "MicroLink" );
            USHORT microlinkUdpPort = GetUDPPort(microlinkChannelName);
            if (microlinkUdpPort)
            {
                static Win32MulticastSocketDriver microlinkSocket(microlinkUdpPort);
                static USARTOverSocketDriver usart2(microlinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::MicroLink] = &usart2;
            } //
        }
        {   // USARTPort::Debug - overridden in HALGen to do nothing
            static NullUSARTDriver uart8;
            _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &uart8;
        }
    }
    {
        // Win32 SPI Master Drivers
        static Win32SPIDataHandler spiDataHandler( ioDataHandler );
        //
        static Win32SPIMasterDriver spi2( (uint32_t)HWMap::SPIPort::T_S, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::T_S] = &spi2;
        //
        static Win32SPIMasterDriver spi3( (uint32_t)HWMap::SPIPort::SOL, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::SOL] = &spi3;
        //
        static Win32SPIMasterDriver spi4( (uint32_t)HWMap::SPIPort::T_P, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::T_P] = &spi4;
        //
        static Win32SPIMasterDriver spi5( (uint32_t)HWMap::SPIPort::Mem, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi5;
        //
        static Win32SPIMasterDriver spi6( (uint32_t)HWMap::SPIPort::SNS, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::SNS] = &spi6;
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
        // Power Switching Voltage level setting A
        static Win32PotentiometerDriver pwr_vls_aDriver((uint32_t)HWMap::PotentiometerPort::PWR_VLS_A, potDataHandler);
        // Power Switching Voltage level setting B
        static Win32PotentiometerDriver pwr_vls_bDriver((uint32_t)HWMap::PotentiometerPort::PWR_VLS_B, potDataHandler);
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::T_P_BIAS] = &t_p_biasDriver;
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::T_S_BIAS] = &t_s_biasDriver;
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::PWR_VLS_A] = &pwr_vls_aDriver;
        _pPotentiometer[(uint32_t)HWMap::PotentiometerPort::PWR_VLS_B] = &pwr_vls_bDriver;
    }
    {
        // Win32 Pulse In Drivers
        static Win32PulseInDataHandler pulseInDataHandler( ioDataHandler );
        static Win32PulseInDriver throttlemonitor_p((uint16_t)HWMap::PulseInPort::ThrottleMonitor_P, pulseInDataHandler);
        static Win32PulseInDriver throttlemonitor_s((uint16_t)HWMap::PulseInPort::ThrottleMonitor_S, pulseInDataHandler);
        _pPulseIn[(uint32_t)HWMap::PulseInPort::ThrottleMonitor_P] = &throttlemonitor_p;
        _pPulseIn[(uint32_t)HWMap::PulseInPort::ThrottleMonitor_S] = &throttlemonitor_s;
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
        const char* punit = "CCU";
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
                sprintf_s( poutput, len, "%sCCU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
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
                sprintf_s( poutput, len, "%sCCU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strcat_s( poutput, len, pinput );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf_s( poutput, len, "%sCCU%umain%u.%s", Comms::Pipe::BaseName,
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
        sprintf_s( poutput, len, "%s\\CCU%u\\main%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


