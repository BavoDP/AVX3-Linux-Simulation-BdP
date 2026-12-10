/// HAL configuration for Win32 framework
///
/// Win32 HAL implementation for the main micro on SDU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Win32.cpp.tmpl -o Source/Generated/HAL-Win32.cpp ../../Platform/HJHardwareDefinitions/SDUmainF405h100HAL.xml Source/SDUmainF405h100HALoverride.xml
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


const uint32_t HAL::_nadcs =  2;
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


const uint32_t HAL::_ngpios = 5;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{   // Not required for Win32 - it doesn't do Boot Instructions
    UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX,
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


const uint32_t HAL::_npwms = 2;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 1;
SPIMasterDriver* HAL::_pSPI[HAL::_nspis];
const uint32_t HAL::_nusarts = 5;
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
            // GPIOA0 = U_API_RX
            { 0, "U_API_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOA1 = U_API_TX
            { 1, "U_API_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOA2 = BTN9
            { 2, "BTN9", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA3 = BTN8
            { 3, "BTN8", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA4 = BTN7
            { 4, "BTN7", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA5 = BTN6
            { 5, "BTN6", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA6 = BEEP_I
            { 6, "BEEP_I", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOA7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA8 = MCO (Don't enable MCO by default, for testing only. When configured as MCO = Alternate; Pull-None; Push-Pull; High Speed)
            { 8, "MCO", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOB8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB9
            { 9, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiocConfig[] = {
            // GPIOC0 = MON_5VS
            { 0, "MON_5VS", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC1 = BTN3
            { 1, "BTN3", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC2 = BTN1
            { 2, "BTN1", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC3 = BTN2
            { 3, "BTN2", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC4 = BTN5
            { 4, "BTN5", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC5 = BTN4
            { 5, "BTN4", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC6 = COM_RX
            { 6, "COM_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC7 = COM_TX
            { 7, "COM_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC8 = MEM_HOLD
            { 8, "MEM_HOLD", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC9 = MEM_WP
            { 9, "MEM_WP", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC10 = MEM_SCK
            { 10, "MEM_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC11 = MEM_SDO
            { 11, "MEM_SDO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC12 = MEM_SDI
            { 12, "MEM_SDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC13 = BNOTA
            { 13, "BNOTA", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC14 = LED_GREEN
            { 14, "LED_GREEN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC15 = LED_RED
            { 15, "LED_RED", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
        };
        static Win32GPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiodConfig[] = {
            // GPIOD0 = MEM_CS
            { 0, "MEM_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD5 = LED_SDI
            { 5, "LED_SDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD7 = LED_SCK
            { 7, "LED_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD8 = MICRO_TX
            { 8, "MICRO_TX", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD9 = MICRO_RX
            { 9, "MICRO_RX", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD13 = BEEP_EN
            { 13, "BEEP_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD14 = BEEP_PWR_EN
            { 14, "BEEP_PWR_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD15 = BEEP_VOL
            { 15, "BEEP_VOL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate2 ) },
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
            // GPIOE7 = LED_REQ
            { 7, "LED_REQ", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE8 = LED_CTRL
            { 8, "LED_CTRL", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE9 = LED_EN
            { 9, "LED_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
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
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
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
        // Schematic name XBUS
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
        // Win32 USART Drivers
        char usartPipeName[MAX_PATH];
        CreateDataHandlerPipeName( usartPipeName, MAX_PATH, "USART");
        static Blocking::Event usartrx = psimulationEventGroup->MakeEvent();
        static Blocking::Event usartup = psimulationEventGroup->MakeEvent();
        static Win32USARTDataHandler usartDataHandler(usartPipeName, &usartrx, &usartup);
        {   // USARTPort::Debug - overridden in HALGen to do nothing
            static NullUSARTDriver usart1;
            _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart1;
        }
        {   // USARTPort::LED
            //static Blocking::Event usart2rx = pEventGroup->MakeEvent();
            USARTDriver::Config usart2Config = (USARTDriver::Config)(USARTDriver::Config::SynchronousMode
                + USARTDriver::Config::TxOnlySimplex
                + USARTDriver::Config::ClockMode0
                + USARTDriver::Config::DataBits8
                + USARTDriver::Config::StopBits1
                + USARTDriver::Config::ParityOff
                + USARTDriver::Config::ClockLastBit
                + USARTDriver::Config::MSBitFirst);
            // Note: USARTOverPipeDriver (raw pipe) is default in Linux, Win32 will default to USARTDriver (formatted messages).
            // This will bite you when you want a Win32USARTOverPipeDriver (raw) or a LinuxUSARTDriver (formatted messages/actual Hardware) in HALGen.
            static Win32USARTDriver usart2((uint32_t)HWMap::USARTPort::LED, usart2Config, usartDataHandler, nullptr);
            _pUSART[(uint32_t)HWMap::USARTPort::LED] = &usart2;
        } //
        // Schematic name MICRO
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
        // Schematic name API
        {   // USARTPort::APIMicroLink
            char apimicrolinkChannelName[50];
            BuildChannelName( apimicrolinkChannelName, "APIMicroLink" );
            USHORT apimicrolinkUdpPort = GetUDPPort(apimicrolinkChannelName);
            if (apimicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver apimicrolinkSocket(apimicrolinkUdpPort);
                static USARTOverSocketDriver uart4(apimicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::APIMicroLink] = &uart4;
            } //
        }
        // Schematic name COM
        {   // USARTPort::COMMicroLink
            char commicrolinkChannelName[50];
            BuildChannelName( commicrolinkChannelName, "COMMicroLink" );
            USHORT commicrolinkUdpPort = GetUDPPort(commicrolinkChannelName);
            if (commicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver commicrolinkSocket(commicrolinkUdpPort);
                static USARTOverSocketDriver usart6(commicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::COMMicroLink] = &usart6;
            } //
        }
    }
    {
        // Win32 SPI Master Drivers
        static Win32SPIDataHandler spiDataHandler( ioDataHandler );
        //
        static Win32SPIMasterDriver spi3( (uint32_t)HWMap::SPIPort::Mem, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi3;
    }
    {
        // NIL over USART Drivers
        static NILOverUSARTDriver nilOverUART4(_pUSART[(uint32_t)HWMap::USARTPort::APIMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::APIMicroLink] = &nilOverUART4;
        static NILOverUSARTDriver nilOverUSART6(_pUSART[(uint32_t)HWMap::USARTPort::COMMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::COMMicroLink] = &nilOverUSART6;
    }
    {
        // CAN over NIL Drivers
        static CANOverNILDriver canOverNIL1(_pNIL[(uint32_t)HWMap::NILPort::APIMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::APIMicroLink] = &canOverNIL1;
        static CANOverNILDriver canOverNIL2(_pNIL[(uint32_t)HWMap::NILPort::COMMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::COMMicroLink] = &canOverNIL2;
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
        static Win32PWMDriver tim4((uint16_t)HWMap::PWMPort::TIM4, pwmDataHandler);
        static Win32PWMDriver leddriver((uint16_t)HWMap::PWMPort::LEDDriver, pwmDataHandler);
        _pPWM[(uint32_t)HWMap::PWMPort::TIM4] = &tim4;
        _pPWM[(uint32_t)HWMap::PWMPort::LEDDriver] = &leddriver;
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
        const char* punit = "SDU";
        // For SDUConsole (which is SDUmain), map APIMicroLink to ApiA/BMicroLink and COMMicroLink to ComA/BMicroLink
        if ( pinput == "APIMicroLink" )
        {
            pinput = PlaceAB( "Api%cMicroLink" );
        }
        else if ( pinput == "COMMicroLink" )
        {
            pinput = PlaceAB( "Com%cMicroLink" );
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
                sprintf_s( poutput, len, "%sSDU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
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
                sprintf_s( poutput, len, "%sSDU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strcat_s( poutput, len, pinput );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf_s( poutput, len, "%sSDU%umain%u.%s", Comms::Pipe::BaseName,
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
        sprintf_s( poutput, len, "%s\\SDU%u\\main%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


