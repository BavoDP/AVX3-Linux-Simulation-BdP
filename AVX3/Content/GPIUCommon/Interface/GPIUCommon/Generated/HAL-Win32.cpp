/// HAL configuration for Win32 framework
///
/// Win32 HAL implementation for the main micro on GPIU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Win32.cpp.tmpl -o Interface/GPIUCommon/Generated/HAL-Win32.cpp ../../Platform/HJHardwareDefinitions/GPIUmainF405h100HAL.xml Source/GPIUmainF405h100HALoverride.xml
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
#include "HJHAL/Extensions/Win32CANOverPipeDriver.h"
#include "HJHAL/CANOverSocketDriver.h"
#include "HJHAL/CANBridgedRingOverSocketDriver.h"
#include "HJHAL/Extensions/Win32CaptureDriver.h"
#include "HJHAL/Extensions/Win32DACDriver.h"
#include "HJHAL/Extensions/Win32GPIODriver.h"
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
const uint32_t HAL::_nadcs =  3;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 1;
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


const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 8;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{   // Not required for Win32 - it doesn't do Boot Instructions
    UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX,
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
const uint32_t HAL::_npipes = 0;
PipeDriver* HAL::_pPipe[1];    // Really '0' but we can't have a zero-size array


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
            // GPIOA0 = IPWR_ISON_A
            { 0, "IPWR_ISON_A", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA1 = IPWR_ISON_B
            { 1, "IPWR_ISON_B", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOA8 = D1_SCL
            { 8, "D1_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOA9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA10 = PWR_GD
            { 10, "PWR_GD", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOB0 = UNUSED2
            { 0, "UNUSED2", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB1 = IPWR_EN_A
            { 1, "IPWR_EN_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOB2 = BOOT1
            { 2, "BOOT1", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOB8 = PULSE_IN
            { 8, "PULSE_IN", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 ) },
            // GPIOB9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB10 = D2_SCL
            { 10, "D2_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB11 = D2_SDA
            { 11, "D2_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB12 = AIO_A_IN_EN
            { 12, "AIO_A_IN_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOB13 = AIO_A_SCLK
            { 13, "AIO_A_SCLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB14 = AIO_A_MISO
            { 14, "AIO_A_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB15 = AIO_A_MOSI
            { 15, "AIO_A_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
        };
        static Win32GPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiocConfig[] = {
            // GPIOC0 = MON_48V
            { 0, "MON_48V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC1 = MON_5V
            { 1, "MON_5V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC1 = UNUSED_ADC
            { 1, "UNUSED_ADC", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC3 = MON_3V3_M
            { 3, "MON_3V3_M", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC4 = IPWR_EN_B
            { 4, "IPWR_EN_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC5 = UNUSED1
            { 5, "UNUSED1", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC6 = MICRO_TX
            { 6, "MICRO_TX", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC7 = MICRO_RX
            { 7, "MICRO_RX", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC9 = D1_SDA
            { 9, "D1_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOC10 = AIO_A_SCLK
            { 10, "AIO_A_SCLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC11 = AIO_A_MISO
            { 11, "AIO_A_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC12 = AIO_A_MOSI
            { 12, "AIO_A_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC13 = BNOTA
            { 13, "BNOTA", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC14 = LED_GRN
            { 14, "LED_GRN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC15 = LED_RED
            { 15, "LED_RED", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiodConfig[] = {
            // GPIOD0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD2 = AIO_B_IN_EN
            { 2, "AIO_B_IN_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD3 = AIO_B_OUT_SYNC
            { 3, "AIO_B_OUT_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD4 = AIO_B_DAC_SYNC
            { 4, "AIO_B_DAC_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD5 = DBG_TX
            { 5, "DBG_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD6 = DBG_RX
            { 6, "DBG_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD8 = LED_4_GRN
            { 8, "LED_4_GRN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD9 = LED_4_RED
            { 9, "LED_4_RED", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD10 = LED_3_GRN
            { 10, "LED_3_GRN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD11 = LED_3_RED
            { 11, "LED_3_RED", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD13 = MUX_IS_REQ
            { 13, "MUX_IS_REQ", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD14 = MUX_MON
            { 14, "MUX_MON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD15 = MUX_REQ
            { 15, "MUX_REQ", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
        };
        static Win32GPIODriver gpiod((uint32_t)HWMap::GPIOPort::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpioeConfig[] = {
            // GPIOE0 = AIO_B_OUT_EN
            { 0, "AIO_B_OUT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE1 = AIO_B_PWR_EN
            { 1, "AIO_B_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE2 = AIO_B_IN2_CRNT
            { 2, "AIO_B_IN2_CRNT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE3 = AIO_B_IN1_CRNT
            { 3, "AIO_B_IN1_CRNT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE4 = AIO_B_ADC_CS
            { 4, "AIO_B_ADC_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE5 = AIO_B_DAC_SW
            { 5, "AIO_B_DAC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 ) },
            // GPIOE6 = AIO_B_BRKDET
            { 6, "AIO_B_BRKDET", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE7 = AIO_A_IN1_CRNT
            { 7, "AIO_A_IN1_CRNT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE8 = AIO_A_IN2_CRNT
            { 8, "AIO_A_IN2_CRNT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE9 = AIO_A_DAC_SW
            { 9, "AIO_A_DAC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // GPIOE10 = AIO_A_ADC_CS
            { 10, "AIO_A_ADC_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE11 = AIO_A_BRKDET
            { 11, "AIO_A_BRKDET", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE12 = AIO_A_PWR_EN
            { 12, "AIO_A_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE13 = AIO_A_OUT_EN
            { 13, "AIO_A_OUT_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE14 = AIO_A_DAC_SYNC
            { 14, "AIO_A_DAC_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE15 = AIO_A_OUT_SYNC
            { 15, "AIO_A_OUT_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpioe((uint32_t)HWMap::GPIOPort::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiofConfig[] = {
            // GPIOF0 = OSC_IN
            { 0, "OSC_IN", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOF1 = OSC_OUT
            { 1, "OSC_OUT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
        Win32GPIODriver::Win32Config gpiod1Config[] = {
            // GPIOD10 = DIO_DIR_A
            { 0, "DIO_DIR_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD11 = DIO_OUT_A
            { 1, "DIO_OUT_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD12 = DIO_DIR_B
            { 2, "DIO_DIR_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD13 = DIO_OUT_B
            { 3, "DIO_OUT_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD14 = DIO_DIR_C
            { 4, "DIO_DIR_C", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD15 = DIO_OUT_C
            { 5, "DIO_OUT_C", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD16 = DIO_DIR_D
            { 6, "DIO_DIR_D", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD17 = DIO_OUT_D
            { 7, "DIO_OUT_D", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD18 = DIO_DIR_E
            { 8, "DIO_DIR_E", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD19 = DIO_OUT_E
            { 9, "DIO_OUT_E", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD110 = DIO_DIR_F
            { 10, "DIO_DIR_F", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD111 = DIO_OUT_F
            { 11, "DIO_OUT_F", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD112 = DIO_DIR_G
            { 12, "DIO_DIR_G", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD113 = DIO_OUT_G
            { 13, "DIO_OUT_G", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD114 = DIO_DIR_H
            { 14, "DIO_DIR_H", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD115 = DIO_OUT_H
            { 15, "DIO_OUT_H", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpiod1((uint32_t)HWMap::GPIOPort::GPIOD1, gpiod1Config, NUM_ELEMS(gpiod1Config), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiod2Config[] = {
            // GPIOD20 = DIO_DIR_I
            { 0, "DIO_DIR_I", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD21 = DIO_OUT_I
            { 1, "DIO_OUT_I", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD22 = DIO_DIR_J
            { 2, "DIO_DIR_J", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD23 = DIO_OUT_J
            { 3, "DIO_OUT_J", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD24
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD25
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD26 = DIO_IN_A
            { 6, "DIO_IN_A", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD27 = DIO_IN_B
            { 7, "DIO_IN_B", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD28 = DIO_IN_C
            { 8, "DIO_IN_C", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD29 = DIO_IN_D
            { 9, "DIO_IN_D", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD210 = DIO_IN_E
            { 10, "DIO_IN_E", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD211 = DIO_IN_F
            { 11, "DIO_IN_F", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD212 = DIO_IN_G
            { 12, "DIO_IN_G", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD213 = DIO_IN_H
            { 13, "DIO_IN_H", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD214 = DIO_IN_I
            { 14, "DIO_IN_I", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD215 = DIO_IN_J
            { 15, "DIO_IN_J", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpiod2((uint32_t)HWMap::GPIOPort::GPIOD2, gpiod2Config, NUM_ELEMS(gpiod2Config), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOF] = &gpiof;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD1] = &gpiod1;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD2] = &gpiod2;
    }
    {
        // Win32 AAC Drivers
        static Win32AACDataHandler aacDataHandler( ioDataHandler );
        static Win32AACDriver aio_a_outDriver((uint32_t)HWMap::AACPort::AIO_A_OUT, aacDataHandler);
        static Win32AACDriver aio_b_outDriver((uint32_t)HWMap::AACPort::AIO_B_OUT, aacDataHandler);
        _pAAC[(uint32_t)HWMap::AACPort::AIO_A_OUT] = &aio_a_outDriver;
        _pAAC[(uint32_t)HWMap::AACPort::AIO_B_OUT] = &aio_b_outDriver;
    }
    {
        // Win32 ADC Drivers
        static Win32ADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        static Win32AD7327ADCDriver aio_a_adc( (uint16_t)HWMap::ADCPort::AIO_A_ADC, adcDataHandler, Voltage::FromConstant( 10.0 ) );
        static Win32AD7327ADCDriver aio_b_adc( (uint16_t)HWMap::ADCPort::AIO_B_ADC, adcDataHandler, Voltage::FromConstant( 10.0 ) );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::AIO_A_ADC] = &aio_a_adc;
        _pADC[(uint32_t)HWMap::ADCPort::AIO_B_ADC] = &aio_b_adc;
    }
    {
        // Win32 CAN Drivers
        // Schematic name CAN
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
        // Win32 Capture Driver
        static Win32CaptureDataHandler captureDataHandler( ioDataHandler );
        // PULSE IN Capture
        static Win32CaptureDriver captureTIM4((uint16_t)HWMap::CapturePort::TIM4, captureDataHandler);
        _pCapture[(uint32_t)HWMap::CapturePort::TIM4] = &captureTIM4;
    }
    {
        // Win32 DAC Drivers
        static Win32DACDataHandler dacDataHandler( ioDataHandler );
        static Win32DACDriver aio_a_dacDriver((uint32_t)HWMap::DACPort::AIO_A_DAC, dacDataHandler);
        static Win32DACDriver aio_b_dacDriver((uint32_t)HWMap::DACPort::AIO_B_DAC, dacDataHandler);
        _pDAC[(uint32_t)HWMap::DACPort::AIO_A_DAC] = &aio_a_dacDriver;
        _pDAC[(uint32_t)HWMap::DACPort::AIO_B_DAC] = &aio_b_dacDriver;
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
                static USARTOverSocketDriver usart6(peermicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart6;
            } //
        }
        {   // USARTPort::Debug - overridden in HALGen to do nothing
            static NullUSARTDriver usart2;
            _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart2;
        }
    }
    {
        // Win32 SPI Master Drivers
        static Win32SPIDataHandler spiDataHandler( ioDataHandler );
        //
        static Win32SPIMasterDriver spi1( (uint32_t)HWMap::SPIPort::MEM, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::MEM] = &spi1;
        //
        static Win32SPIMasterDriver spi2( (uint32_t)HWMap::SPIPort::AIO_A, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::AIO_A] = &spi2;
        //
        static Win32SPIMasterDriver spi3( (uint32_t)HWMap::SPIPort::AIO_B, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::AIO_B] = &spi3;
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
        static Win32PWMDriver aio_a_pwm((uint16_t)HWMap::PWMPort::AIO_A_PWM, pwmDataHandler);
        static Win32PWMDriver aio_b_pwm((uint16_t)HWMap::PWMPort::AIO_B_PWM, pwmDataHandler);
        _pPWM[(uint32_t)HWMap::PWMPort::AIO_A_PWM] = &aio_a_pwm;
        _pPWM[(uint32_t)HWMap::PWMPort::AIO_B_PWM] = &aio_b_pwm;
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
        const char* punit = "GPIU";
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
                sprintf_s( poutput, len, "%sGPIU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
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
                sprintf_s( poutput, len, "%sGPIU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strcat_s( poutput, len, pinput );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf_s( poutput, len, "%sGPIU%umain%u.%s", Comms::Pipe::BaseName,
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
        sprintf_s( poutput, len, "%s\\GPIU%u\\main%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


