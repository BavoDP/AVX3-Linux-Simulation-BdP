/// HAL configuration for Linux framework
///
/// Linux HAL implementation for the main micro on CIU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Linux.cpp.tmpl -o Source/Generated/HAL-Linux.cpp ../../Platform/HJHardwareDefinitions/CIUmainF303h100HAL.xml Source/CIUmainF303h100HALoverride.xml
///
/// $generated
///


// Includes
#include <stdint.h>
#include <stdio.h>
#include "HWMap.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"


#include "HJConsoleApp/Configuration.h"


#include "HJDataUtilities/DataHelpers.h"

#include "HJHAL/Extensions/LinuxuPDriver.h"
#include "HJHAL/Extensions/LinuxAACDriver.h"
#include "HJHAL/Extensions/LinuxADCDriver.h"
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


const uint32_t HAL::_nadcs =  4;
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


const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 5;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{   // Not required for Linux - it doesn't do Boot Instructions
    UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX,
};
const uint32_t HAL::_ngpss = 0;
GPSDriver* HAL::_pGPS[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ni2cs = 0;
I2CMasterDriver* HAL::_pI2C[1];    // Really '0' but we can't have a zero-size array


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


const uint32_t HAL::_npwms = 1;
PWMDriver* HAL::_pPWM[HAL::_npwms];
RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 3;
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
            // GPIOA0 = MICRO_CTS
            { 0, "MICRO_CTS", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA1 = MICRO_RTS
            { 1, "MICRO_RTS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOA2 = MICRO_TX
            { 2, "MICRO_TX", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA3 = MICRO_RX
            { 3, "MICRO_RX", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOA4 = MAG1_SS
            { 4, "MAG1_SS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOA5 = MAG1_SCK
            { 5, "MAG1_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA7 = MAG1_SDIO
            { 7, "MAG1_SDIO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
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
        static LinuxGPIODriver gpioa((uint32_t)HWMap::GPIOPort::GPIOA, gpioaConfig, NUM_ELEMS(gpioaConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiobConfig[] = {
            // GPIOB0 = LED_CTRL
            { 0, "LED_CTRL", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB1 = LED_REQ
            { 1, "LED_REQ", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOB2 = PWR_STAT
            { 2, "PWR_STAT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOB10 = LED_SDI
            { 10, "LED_SDI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOB11 = LED_EN
            { 11, "LED_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOB12 = LED_SCK
            { 12, "LED_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOB13 = MAG2_SCK
            { 13, "MAG2_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB14 = MAG2_SS
            { 14, "MAG2_SS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOB15 = MAG2_SDIO
            { 15, "MAG2_SDIO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
        };
        static LinuxGPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiocConfig[] = {
            // GPIOC0 = MON_48V
            { 0, "MON_48V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC1 = MON_5V
            { 1, "MON_5V", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC2 = MON_5VS
            { 2, "MON_5VS", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC3 = BTN3
            { 3, "BTN3", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC4 = BTN1
            { 4, "BTN1", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC5 = BTN2
            { 5, "BTN2", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
        static LinuxGPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiodConfig[] = {
            // GPIOD0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD2 = MEM_CS
            { 2, "MEM_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
        static LinuxGPIODriver gpiod((uint32_t)HWMap::GPIOPort::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiofConfig[] = {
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
        static LinuxGPIODriver gpiof((uint32_t)HWMap::GPIOPort::GPIOF, gpiofConfig, NUM_ELEMS(gpiofConfig), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOF] = &gpiof;
    }
    {
        // Linux ADC Drivers
        static LinuxADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 72 MHz, 614 prescale: 614/72000000 = 0.000008528
        static LinuxADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        // Sampling time: 72 MHz, 614 prescale: 614/72000000 = 0.000008528
        static LinuxADCDriver adc2( (uint16_t)HWMap::ADCPort::ADC2, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        static LinuxADCDriver magadc0( (uint16_t)HWMap::ADCPort::MagADC0, adcDataHandler );
        static LinuxADCDriver magadc1( (uint16_t)HWMap::ADCPort::MagADC1, adcDataHandler );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::ADC2] = &adc2;
        _pADC[(uint32_t)HWMap::ADCPort::MagADC0] = &magadc0;
        _pADC[(uint32_t)HWMap::ADCPort::MagADC1] = &magadc1;
    }
    {
        // Linux CAN Drivers
        // Schematic name XBUS
        char crossDefaultPipe[50];
        BuildChannelName( crossDefaultPipe, "CANCross" );
        const char* pCrossChannelName = Configuration::Get("pipe", "CANCross", NULL, crossDefaultPipe);
        USHORT crossUdpPort = GetUDPPort(pCrossChannelName);
        if ( crossUdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("Cross UDP ChannelName=%s, Port=%d", pCrossChannelName, crossUdpPort);
            // In this implementation, LinuxSockets are UDP Sockets:
            static LinuxMulticastSocketDriver canSocket(crossUdpPort);
            static CANOverSocketDriver canCAN(canSocket);
            _pCAN[(uint32_t)HWMap::CANPort::Cross] = &canCAN;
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
        // Schematic name MICRO
        {   // USARTPort::PeerMicroLink
            char peermicrolinkChannelName[50];
            BuildChannelName( peermicrolinkChannelName, "PeerMicroLink" );
            USHORT peermicrolinkUdpPort = GetUDPPort(peermicrolinkChannelName);
            if (peermicrolinkUdpPort)
            {
                static LinuxMulticastSocketDriver peermicrolinkSocket(peermicrolinkUdpPort);
                static USARTOverSocketDriver usart2(peermicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::PeerMicroLink] = &usart2;
            } //
        }
        {   // USARTPort::LED
            //static Blocking::Event usart3rx = pEventGroup->MakeEvent();
            USARTDriver::Config usart3Config = (USARTDriver::Config)(USARTDriver::Config::SynchronousMode
                + USARTDriver::Config::TxOnlySimplex
                + USARTDriver::Config::ClockMode0
                + USARTDriver::Config::DataBits8
                + USARTDriver::Config::StopBits1
                + USARTDriver::Config::ParityOff
                + USARTDriver::Config::ClockLastBit
                + USARTDriver::Config::MSBitFirst);
            // Note: USARTOverPipeDriver (raw pipe) is default in Linux, Linux will default to USARTDriver (formatted messages).
            // This will bite you when you want a LinuxUSARTOverPipeDriver (raw) or a LinuxUSARTDriver (formatted messages/actual Hardware) in HALGen.
            static LinuxUSARTDriver usart3((uint32_t)HWMap::USARTPort::LED, usart3Config, usartDataHandler, nullptr);
            _pUSART[(uint32_t)HWMap::USARTPort::LED] = &usart3;
        } //
    }
    {
        // Linux SPI Master Drivers
        static LinuxSPIDataHandler spiDataHandler( ioDataHandler );
        //
        static LinuxSPIMasterDriver spi1( (uint32_t)HWMap::SPIPort::Mag1, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mag1] = &spi1;
        //
        static LinuxSPIMasterDriver spi2( (uint32_t)HWMap::SPIPort::Mag2, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mag2] = &spi2;
        //
        static LinuxSPIMasterDriver spi3( (uint32_t)HWMap::SPIPort::Mem, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi3;
    }
    {
        // Linux NV Drivers
        char nvStoreFileName[MAX_PATH];
        // Simulated MB85RSxxx FRAM driver
        CreateNVStoreFileName(nvStoreFileName, MAX_PATH, "FRAM");
        static LinuxNVDriver fram(131072, nvStoreFileName);
        _pNV[(uint32_t)HWMap::NVPort::FRAM] = &fram;
    }
    {
        // Linux PWM Drivers
        static LinuxPWMDataHandler pwmDataHandler( ioDataHandler );
        static LinuxPWMDriver leddriver((uint16_t)HWMap::PWMPort::LEDDriver, pwmDataHandler);
        _pPWM[(uint32_t)HWMap::PWMPort::LEDDriver] = &leddriver;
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
        const char* punit = "CIU";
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
                snprintf( poutput, len, "%sCIU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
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
                snprintf( poutput, len, "%sCIU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strncat( poutput, pinput, len - strlen( poutput ) - 1 );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        snprintf( poutput, len, "%sCIU%umain%u.%s", Comms::Pipe::BaseName,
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
        snprintf( poutput, len, "%s\\CIU%u\\main%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


