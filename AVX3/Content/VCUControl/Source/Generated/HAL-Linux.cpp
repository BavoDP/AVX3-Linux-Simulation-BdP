/// HAL configuration for Linux framework
///
/// Linux HAL implementation for the main micro on VCU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Linux.cpp.tmpl -o Source/Generated/HAL-Linux.cpp ../../Platform/HJHardwareDefinitions/VCUmainF405h100HAL.xml Source/VCUmainF405h100HALoverride.xml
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


#include "HJHAL/Extensions/LinuxuPDriver.h"
#include "HJHAL/Extensions/LinuxAACDriver.h"
#include "HJHAL/Extensions/LinuxADCDriver.h"
#include "HJHAL/Extensions/LinuxISL28023ADCDriver.h"
#include "HJHAL/Extensions/LinuxCANOverPipeDriver.h"
#include "HJHAL/CANOverSocketDriver.h"
#include "HJHAL/CANBridgedRingOverSocketDriver.h"
#include "HJHAL/Extensions/LinuxDACDriver.h"
#include "HJHAL/Extensions/LinuxGPIODriver.h"
#include "HJHAL/Extensions/LinuxPotentiometerDriver.h"
#include "HJHAL/Extensions/LinuxPWMDriver.h"
#include "HJHAL/Extensions/LinuxSPIMasterDriver.h"
#include "HJHAL/Extensions/LinuxRTCDriver.h"
#include "HJHAL/Extensions/LinuxUSARTDriver.h"
#include "HJHAL/USARTOverSocketDriver.h"
#include "HJHAL/Extensions/NullUSARTDriver.h"
#include "HJHAL/Extensions/LinuxNVDriver.h"


#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "HJHAL/Extensions/LinuxMulticastSocketDriver.h"


using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
// Local Data


uPDriver* HAL::_puPBase;
const uint32_t HAL::_naacs =  0;
AACDriver* HAL::_pAAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nadcs =  3;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 3;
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


const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 6;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{   // Not required for Linux - it doesn't do Boot Instructions
    UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX,
};
const uint32_t HAL::_ngpss = 0;
GPSDriver* HAL::_pGPS[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ni2cs = 2;
I2CMasterDriver* HAL::_pI2C[HAL::_ni2cs];
const uint32_t HAL::_nimus = 0;
IMUDriver* HAL::_pIMU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nnils = 1;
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
const uint32_t HAL::_nusarts = 2;
USARTDriver* HAL::_pUSART[HAL::_nusarts];
const uint32_t HAL::_ngraphics = 0;
GraphicsDriver* HAL::_pGraphic[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nsockets = 0;
SocketDriver* HAL::_pSocket[1];    // Really '0' but we can't have a zero-size array


namespace
{
    const char* RootPipeName = "/./pipe";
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
    static LinuxuPDriver uP;
    _puPBase = &uP;
    // Create the Master "IO" Pipe and DataHandler
    char ioPipeName[MAX_PATH];
    CreateDataHandlerPipeName( ioPipeName, MAX_PATH, "IO");
    static Blocking::Event ioup = psimulationEventGroup->MakeEvent();
    static LinuxIOHWDataHandler ioDataHandler( ioPipeName, ioup );
    {
        // Linux GPIO Drivers
        static LinuxGPIODataHandler gpioDataHandler( ioDataHandler );
        static_assert( LinuxGPIODataHandler::PinCapacity >= (HWMap::InputPinCount + HWMap::OutputPinCount) );
        LinuxGPIODriver::LinuxConfig gpioaConfig[] = {
            // GPIOA0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOA8 = MCO (Don't enable MCO by default, for testing only. When configured as MCO = Alternate; Pull-None; Push-Pull; High Speed)
            { 8, "MCO", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA11 = BUS_EXT_RX
            { 11, "BUS_EXT_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOA12 = BUS_EXT_TX
            { 12, "BUS_EXT_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOA13 = JTAG_TMS
            { 13, "JTAG_TMS", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA14 = JTAG_TCK
            { 14, "JTAG_TCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOA15 = JTAG_TDI
            { 15, "JTAG_TDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
        };
        static LinuxGPIODriver gpioa((uint32_t)HWMap::GPIOPort::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiobConfig[] = {
            // GPIOB0 = MON_48V
            { 0, "MON_48V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOB1 = MON_5V
            { 1, "MON_5V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOB2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB3 = JTAG_TDO
            { 3, "JTAG_TDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOB4 = JTAG_TRST
            { 4, "JTAG_TRST", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate0 ) },
            // GPIOB5 = DBG_GPIO
            { 5, "DBG_GPIO", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOB6 = DBG_TX
            { 6, "DBG_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOB7 = DBG_RX
            { 7, "DBG_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOB8 = IMU_SCL
            { 8, "IMU_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB9 = IMU_SDA
            { 9, "IMU_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB10 = MON_SCL
            { 10, "MON_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB11 = MON_SDA
            { 11, "MON_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB12 = BUS_S_RX
            { 12, "BUS_S_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOB13 = BUS_S_TX
            { 13, "BUS_S_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOB14 = DEPRECATED_BUS_SM_CIRC (DEPRECATED: Unused in Rev C - retained purely for backwards compatibility (set LOW to turn ON circulator in the old Rev boards))
            { 14, "DEPRECATED_BUS_SM_CIRC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOB15 = DEPRECATED_BUS_SM_RXONB (DEPRECATED: Unused in Rev C - retained purely for backwards compatibility (set LOW to receive on bus A in the old Rev boards))
            { 15, "DEPRECATED_BUS_SM_RXONB", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
        };
        static LinuxGPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiocConfig[] = {
            // GPIOC0 = PWR_SHDN_SM
            { 0, "PWR_SHDN_SM", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC1 = PWR_SHDN_S1_B (DEPRECATED: Unused in Rev B - was used on Rev A1 PCBA and retained purely for backwards compatibility (set LOW to turn ON isolated supply in the old Rev boards))
            { 1, "PWR_SHDN_S1_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC2 = PWR_SHDN_EXT
            { 2, "PWR_SHDN_EXT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC13 = BNOTA
            { 13, "BNOTA", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC14 = LED_GRN_EXT
            { 14, "LED_GRN_EXT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC15 = LED_RED_EXT
            { 15, "LED_RED_EXT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
        };
        static LinuxGPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiodConfig[] = {
            // GPIOD0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD5 = UP_MAIN_TX
            { 5, "UP_MAIN_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD6 = UP_MAIN_RX
            { 6, "UP_MAIN_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD8 = BUS_SIG_ON
            { 8, "BUS_SIG_ON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD9 = BUS_SIG_EN
            { 9, "BUS_SIG_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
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
        static LinuxGPIODriver gpiod((uint32_t)HWMap::GPIOPort::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpioeConfig[] = {
            // GPIOE0 = LED_RED_SM
            { 0, "LED_RED_SM", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE1 = LED_GRN_SM
            { 1, "LED_GRN_SM", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE2 = IMU_INT
            { 2, "IMU_INT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOE13 = MON_EXT_INT
            { 13, "MON_EXT_INT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE14 = MON_SM_INT
            { 14, "MON_SM_INT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static LinuxGPIODriver gpioe((uint32_t)HWMap::GPIOPort::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiohConfig[] = {
            // GPIOH0 = OSC
            { 0, "OSC", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static LinuxGPIODriver gpioh((uint32_t)HWMap::GPIOPort::GPIOH, gpiohConfig, NUM_ELEMS(gpiohConfig), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOH] = &gpioh;
    }
    {
        // Linux ADC Drivers
        static LinuxADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static LinuxADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        static LinuxISL28023ADCDriver mon_stn_bus( (uint16_t)HWMap::ADCPort::MON_STN_BUS, adcDataHandler );
        static LinuxISL28023ADCDriver mon_ext_bus( (uint16_t)HWMap::ADCPort::MON_EXT_BUS, adcDataHandler );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::MON_STN_BUS] = &mon_stn_bus;
        _pADC[(uint32_t)HWMap::ADCPort::MON_EXT_BUS] = &mon_ext_bus;
    }
    {
        // Linux CAN Drivers
        // Schematic name BUS_EXT
        char extensionDefaultPipe[50];
        BuildChannelName( extensionDefaultPipe, "CANExtension" );
        const char* pExtensionChannelName = Configuration::Get("pipe", "CANExtension", NULL, extensionDefaultPipe);
        USHORT extensionUdpPort = GetUDPPort(pExtensionChannelName);
        if ( extensionUdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("Extension UDP ChannelName=%s, Port=%d", pExtensionChannelName, extensionUdpPort);
            // In this implementation, LinuxSockets are UDP Sockets:
            static LinuxMulticastSocketDriver can1Socket(extensionUdpPort);
            static CANOverSocketDriver can1CAN(can1Socket);
            _pCAN[(uint32_t)HWMap::CANPort::Extension] = &can1CAN;
        }
        // Schematic name BUS_S1
        char systemringDefaultPipe[50];
        BuildChannelName( systemringDefaultPipe, "CANSystemRing" );
        const char* pSystemRingChannelName = Configuration::Get("pipe", "CANSystemRing", NULL, systemringDefaultPipe);
        USHORT systemringUdpPort = GetUDPPort(pSystemRingChannelName);
        if ( systemringUdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("SystemRing UDP ChannelName=%s, Port=%d", pSystemRingChannelName, systemringUdpPort);
            // In this implementation, LinuxSockets are UDP Sockets:
            static LinuxMulticastSocketDriver can2Socket(systemringUdpPort);
            static CANOverSocketDriver can2CAN(can2Socket);
            _pCAN[(uint32_t)HWMap::CANPort::SystemRing] = &can2CAN;
        }
    }
    {
        // Linux USART Drivers
        char usartPipeName[MAX_PATH];
        CreateDataHandlerPipeName( usartPipeName, MAX_PATH, "USART");
        static Blocking::Event usartrx = psimulationEventGroup->MakeEvent();
        static Blocking::Event usartup = psimulationEventGroup->MakeEvent();
        static LinuxUSARTDataHandler usartDataHandler(usartPipeName, &usartrx, &usartup);
        {   // USARTPort::Debug - overridden in HALGen to do nothing
            static NullUSARTDriver usart1;
            _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart1;
        }
        {   // USARTPort::GateMicroLink
            char gatemicrolinkChannelName[50];
            BuildChannelName( gatemicrolinkChannelName, "GateMicroLink" );
            USHORT gatemicrolinkUdpPort = GetUDPPort(gatemicrolinkChannelName);
            if (gatemicrolinkUdpPort)
            {
                static LinuxMulticastSocketDriver gatemicrolinkSocket(gatemicrolinkUdpPort);
                static USARTOverSocketDriver usart2(gatemicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::GateMicroLink] = &usart2;
            } //
        }
    }
    {
        // Linux SPI Master Drivers
        static LinuxSPIDataHandler spiDataHandler( ioDataHandler );
        //
        static LinuxSPIMasterDriver spi1( (uint32_t)HWMap::SPIPort::Mem, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi1;
    }
    {
        // NIL over USART Drivers
        static NILOverUSARTDriver nilOverUSART2(_pUSART[(uint32_t)HWMap::USARTPort::GateMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::GateMicroLink] = &nilOverUSART2;
    }
    {
        // CAN over NIL Drivers
        static CANOverNILDriver canOverNIL1(_pNIL[(uint32_t)HWMap::NILPort::GateMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::GateMicroLink] = &canOverNIL1;
    }
    {
        // Linux NV Drivers
        char nvStoreFileName[MAX_PATH];
        // Simulated MB85RSxxx FRAM driver
        CreateNVStoreFileName(nvStoreFileName, MAX_PATH, "FRAM");
        static LinuxNVDriver fram(131072, nvStoreFileName);
        _pNV[(uint32_t)HWMap::NVPort::FRAM] = &fram;
    }
    static LinuxRTCDriver rtc;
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
            snprintf( buffer, sizeof( buffer ), pformat, 'B' );
        }
        else
        {
            snprintf( buffer, sizeof( buffer ), pformat, 'A' );
        }
        return buffer;
    }
    void BuildChannelName( char ( &output )[50], const char* pinput )
    {
        const char* punit = "VCU";
        // For VCUmain, map GateMicroLink to MainMicroLink
        if (strcmp(pinput, "GateMicroLink" ) == 0 )
        {
            pinput = "MainMicroLink";
        }
        // PCU0.MicroLink ... etc.
        snprintf( output, sizeof( output ), "%s%d.%s", punit, Configuration::GetUInt( "HW", "unitinstance" ), pinput );
    }
    void CreatePipeName( char* poutput, const int len, const char* pinput, const char* pdefaultPipeName, bool appendUnit )
    {
        if ( pinput == nullptr )
        {
            strncpy( poutput, Comms::Pipe::BaseName, len );
            if ( appendUnit )
            {
                snprintf( poutput, len, "%sVCU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            snprintf( poutput, len, "%s%s", poutput, pdefaultPipeName );
        }
        else
        {
            if ( pinput[0] != '\\' )
            {
                // Use the default base name
                strncpy( poutput, Comms::Pipe::BaseName, len );
            }
            else
            {
                // The input string includes the base name
                strncpy( poutput, RootPipeName, len );
            }
            if ( appendUnit )
            {
                snprintf( poutput, len, "%sVCU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strncat( poutput, pinput, len - strlen(poutput) - 1 );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        snprintf( poutput, len, "%sVCU%umain%u.%s", Comms::Pipe::BaseName,
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pdriverType );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreatePipeDriverPipeName( char* poutput, const int len, const char* pname )
    {
        // Create a unique pipe name by appending the unit instance number to the pipe name specified
        snprintf( poutput, len, "%s\\%s_%u", RootPipeName, pname,
            Configuration::GetUInt( "HW", "unitinstance" ) );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateNVStoreFileName( char* poutput, const int len, const char* pname)
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        snprintf( poutput, len, "%s\\VCU%u\\main%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


