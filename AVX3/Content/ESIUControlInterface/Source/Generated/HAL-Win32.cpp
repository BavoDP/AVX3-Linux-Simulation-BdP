/// HAL configuration for Win32 framework
///
/// Win32 HAL implementation for the eth micro on EIU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Win32.cpp.tmpl -o Source/Generated/HAL-Win32.cpp ../../Platform/HJHardwareDefinitions/EIUethF469h100HAL.xml Source/EIUethF469h100HALoverride.xml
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
#include "HJHAL/Extensions/NullEthernetDriver.h"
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


const uint32_t HAL::_nadcs =  1;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 4;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 0;
RingDriver* HAL::_pRing[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nConstantCurrents = 0;
ConstantCurrentDriver* HAL::_pConstantCurrents[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nCaptures = 0;
CaptureDriver* HAL::_pCapture[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ndacs = 0;
DACDriver* HAL::_pDAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nethernets = 1;;
EthernetDriver* HAL::_pEthernet[HAL::_nethernets];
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


const uint32_t HAL::_ni2cs = 0;
I2CMasterDriver* HAL::_pI2C[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nimus = 0;
IMUDriver* HAL::_pIMU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnils = 2;
NILDriver* HAL::_pNIL[HAL::_nnils];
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


const uint32_t HAL::_npwms = 0;
PWMDriver* HAL::_pPWM[1];    // Really '0' but we can't have a zero-size array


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
            // GPIOA0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA1 = ETH_RX_CLK
            { 1, "ETH_RX_CLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOA2 = ETH_MDIO
            { 2, "ETH_MDIO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOA3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA4 = MON_5V_E
            { 4, "MON_5V_E", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA6 = TERM_EN_A
            { 6, "TERM_EN_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOA7 = ETH_RX_DV
            { 7, "ETH_RX_DV", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOA8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA13 = JTAG_TMS
            { 13, "JTAG_TMS", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA14 = JTAG_TCK
            { 14, "JTAG_TCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA15 = JTAG_TDI
            { 15, "JTAG_TDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
        };
        static Win32GPIODriver gpioa((uint32_t)HWMap::GPIOPort::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiobConfig[] = {
            // GPIOB0 = ETH_RXD2
            { 0, "ETH_RXD2", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOB1 = ETH_RXD3
            { 1, "ETH_RXD3", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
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
            // GPIOB7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB8 = ETH_TXD3
            { 8, "ETH_TXD3", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOB9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB12 = NMEA_RX_B
            { 12, "NMEA_RX_B", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOB13 = NMEA_TX_B
            { 13, "NMEA_TX_B", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOB14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB15 = TERM_EN_B
            { 15, "TERM_EN_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiocConfig[] = {
            // GPIOC0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC1 = ETH_MDC
            { 1, "ETH_MDC", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOC2 = ETH_TXD2
            { 2, "ETH_TXD2", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOC3 = ETH_TX_CLK
            { 3, "ETH_TX_CLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOC4 = ETH_RXD0
            { 4, "ETH_RXD0", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOC5 = ETH_RXD1
            { 5, "ETH_RXD1", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOC6 = MICRO_TX_A
            { 6, "MICRO_TX_A", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC7 = MICRO_RX_A
            { 7, "MICRO_RX_A", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC12 = DBG_TX
            { 12, "DBG_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC13 = BNOTA
            { 13, "BNOTA", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiodConfig[] = {
            // GPIOD0 = NMEA_RX_A
            { 0, "NMEA_RX_A", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOD1 = NMEA_TX_A
            { 1, "NMEA_TX_A", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOD2 = DBG_RX
            { 2, "DBG_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOD3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD5 = MICRO_TX_B
            { 5, "MICRO_TX_B", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD6 = MICRO_RX_B
            { 6, "MICRO_RX_B", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD8 = NMEA_PWR_EN_A
            { 8, "NMEA_PWR_EN_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD9 = NMEA_PWR_EN_B
            { 9, "NMEA_PWR_EN_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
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
            // GPIOE9 = MEM_HOLD
            { 9, "MEM_HOLD", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE10 = MEM_WP
            { 10, "MEM_WP", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE11 = MEM_CS
            { 11, "MEM_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE12 = MEM_SCK
            { 12, "MEM_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOE13 = MEM_SDO
            { 13, "MEM_SDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOE14 = MEM_SDI
            { 14, "MEM_SDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOE15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioe((uint32_t)HWMap::GPIOPort::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiogConfig[] = {
            // GPIOG0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG2 = LED_RED
            { 2, "LED_RED", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOG3 = LED_GRN
            { 3, "LED_GRN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOG4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG11 = ETH_TX_N
            { 11, "ETH_TX_N", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOG12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOG13 = ETH_TXD0
            { 13, "ETH_TXD0", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOG14 = ETH_TXD1
            { 14, "ETH_TXD1", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOG15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpiog((uint32_t)HWMap::GPIOPort::GPIOG, gpiogConfig, NUM_ELEMS(gpiogConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiohConfig[] = {
            // GPIOH0 = OSC
            { 0, "OSC", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH2 = ETH_CRS
            { 2, "ETH_CRS", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOH3 = ETH_COL
            { 3, "ETH_COL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
            // GPIOH4 = ETH_RST
            { 4, "ETH_RST", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOH5 = ETH_INT
            { 5, "ETH_INT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioh((uint32_t)HWMap::GPIOPort::GPIOH, gpiohConfig, NUM_ELEMS(gpiohConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpioiConfig[] = {
            // GPIOI0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI3 = DBG_GPIO
            { 3, "DBG_GPIO", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOI4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOI10 = ETH_RX_ER
            { 10, "ETH_RX_ER", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate11 ) },
        };
        static Win32GPIODriver gpioi((uint32_t)HWMap::GPIOPort::GPIOI, gpioiConfig, NUM_ELEMS(gpioiConfig), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOG] = &gpiog;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOH] = &gpioh;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOI] = &gpioi;
    }
    {
        // Win32 ADC Drivers
        static Win32ADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
    }
    {
        // Win32 CAN Drivers
        char nmea_aDefaultPipe[50];
        BuildChannelName( nmea_aDefaultPipe, "CANNMEA_A" );
        const char* pNMEA_AChannelName = Configuration::Get("pipe", "CANNMEA_A", NULL, nmea_aDefaultPipe);
        USHORT nmea_aUdpPort = GetUDPPort(pNMEA_AChannelName);
        if ( nmea_aUdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("NMEA_A UDP ChannelName=%s, Port=%d", pNMEA_AChannelName, nmea_aUdpPort);
            // In this implementation, Win32Sockets are UDP Sockets:
            static Win32MulticastSocketDriver can1Socket(nmea_aUdpPort);
            static CANOverSocketDriver can1CAN(can1Socket);
            _pCAN[(uint32_t)HWMap::CANPort::NMEA_A] = &can1CAN;
        }
        char nmea_bDefaultPipe[50];
        BuildChannelName( nmea_bDefaultPipe, "CANNMEA_B" );
        const char* pNMEA_BChannelName = Configuration::Get("pipe", "CANNMEA_B", NULL, nmea_bDefaultPipe);
        USHORT nmea_bUdpPort = GetUDPPort(pNMEA_BChannelName);
        if ( nmea_bUdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("NMEA_B UDP ChannelName=%s, Port=%d", pNMEA_BChannelName, nmea_bUdpPort);
            // In this implementation, Win32Sockets are UDP Sockets:
            static Win32MulticastSocketDriver can2Socket(nmea_bUdpPort);
            static CANOverSocketDriver can2CAN(can2Socket);
            _pCAN[(uint32_t)HWMap::CANPort::NMEA_B] = &can2CAN;
        }
    }
    {
        // Win32 Ethernet Drivers
        static NullEthernetDriver eth;
        _pEthernet[(uint32_t)HWMap::EthernetPort::ETH] = &eth;
    }
    {
        // Win32 ExternalInterrupt Drivers


        static Win32ExternalInterruptDataHandler externalInterruptDataHandler( ioDataHandler );
        Win32ExternalInterruptDriver::Config internalConfigs[] = {
            // GPIOH.5 = ETH_INT
            (Win32ExternalInterruptDriver::Config)( (5 & Win32ExternalInterruptDriver::Config::PinMask) + (0x70 & Win32ExternalInterruptDriver::Config::PortMask) + Win32ExternalInterruptDriver::Config::FallingEdge ),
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
        {   // USARTPort::MainBMicroLink
            char mainbmicrolinkChannelName[50];
            BuildChannelName( mainbmicrolinkChannelName, "MainBMicroLink" );
            USHORT mainbmicrolinkUdpPort = GetUDPPort(mainbmicrolinkChannelName);
            if (mainbmicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver mainbmicrolinkSocket(mainbmicrolinkUdpPort);
                static USARTOverSocketDriver usart2(mainbmicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::MainBMicroLink] = &usart2;
            } //
        }
        {   // USARTPort::Debug - overridden in HALGen to do nothing
            static NullUSARTDriver uart5;
            _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &uart5;
        }
        {   // USARTPort::MainAMicroLink
            char mainamicrolinkChannelName[50];
            BuildChannelName( mainamicrolinkChannelName, "MainAMicroLink" );
            USHORT mainamicrolinkUdpPort = GetUDPPort(mainamicrolinkChannelName);
            if (mainamicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver mainamicrolinkSocket(mainamicrolinkUdpPort);
                static USARTOverSocketDriver usart6(mainamicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::MainAMicroLink] = &usart6;
            } //
        }
    }
    {
        // Win32 SPI Master Drivers
        static Win32SPIDataHandler spiDataHandler( ioDataHandler );
        //
        static Win32SPIMasterDriver spi4( (uint32_t)HWMap::SPIPort::Mem, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi4;
    }
    {
        // NIL over USART Drivers
        static NILOverUSARTDriver nilOverUSART6(_pUSART[(uint32_t)HWMap::USARTPort::MainAMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::MainAMicroLink] = &nilOverUSART6;
        static NILOverUSARTDriver nilOverUSART2(_pUSART[(uint32_t)HWMap::USARTPort::MainBMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::MainBMicroLink] = &nilOverUSART2;
    }
    {
        // CAN over NIL Drivers
        static CANOverNILDriver canOverNIL1(_pNIL[(uint32_t)HWMap::NILPort::MainAMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::MainAMicroLink] = &canOverNIL1;
        static CANOverNILDriver canOverNIL2(_pNIL[(uint32_t)HWMap::NILPort::MainBMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::MainBMicroLink] = &canOverNIL2;
    }
    {
        // Win32 NV Drivers
        char nvStoreFileName[MAX_PATH];
        // Simulated MB85RSxxx FRAM driver
        CreateNVStoreFileName(nvStoreFileName, MAX_PATH, "FRAM");
        static Win32NVDriver fram(131072, nvStoreFileName);
        _pNV[(uint32_t)HWMap::NVPort::FRAM] = &fram;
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
        const char* punit = "EIU";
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
                sprintf_s( poutput, len, "%sEIU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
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
                sprintf_s( poutput, len, "%sEIU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strcat_s( poutput, len, pinput );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf_s( poutput, len, "%sEIU%ueth%u.%s", Comms::Pipe::BaseName,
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
        sprintf_s( poutput, len, "%s\\EIU%u\\eth%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


