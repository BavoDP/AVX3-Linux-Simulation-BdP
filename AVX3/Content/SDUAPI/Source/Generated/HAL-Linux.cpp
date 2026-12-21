/// HAL configuration for Linux framework
///
/// Linux HAL implementation for the api micro on SDU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Linux.cpp.tmpl -o Source/Generated/HAL-Linux.cpp ../../Platform/HJHardwareDefinitions/SDUapiF405h100HAL.xml Source/SDUapiF405h100HALoverride.xml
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
#include "HJHAL/Extensions/LinuxAD7327ADCDriver.h"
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
const uint32_t HAL::_naacs =  1;
AACDriver* HAL::_pAAC[HAL::_naacs];
const uint32_t HAL::_nadcs =  2;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 0;
VRUDriver* HAL::_pVRU[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ncans = 2;
CANDriver* HAL::_pCAN[HAL::_ncans];
const uint32_t HAL::_nRings = 0;
RingDriver* HAL::_pRing[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nConstantCurrents = 0;
ConstantCurrentDriver* HAL::_pConstantCurrents[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nCaptures = 0;
CaptureDriver* HAL::_pCapture[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ndacs = 1;
DACDriver* HAL::_pDAC[HAL::_ndacs];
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
            // GPIOA0 = S_API_TX_B
            { 0, "S_API_TX_B", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOA1 = S_API_RX_B
            { 1, "S_API_RX_B", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOA2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA4 = API_DAC_SYNC
            { 4, "API_DAC_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOA5 = API_SCLK
            { 5, "API_SCLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA6 = API_DO
            { 6, "API_DO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA7 = API_DIN
            { 7, "API_DIN", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA8 = MCO (Don't enable MCO by default, for testing only. When configured as MCO = Alternate; Pull-None; Push-Pull; High Speed)
            { 8, "MCO", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOB13 = API_ADC_SCLK
            { 13, "API_ADC_SCLK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB14 = API_ADC_DO
            { 14, "API_ADC_DO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOB15 = API_ADC_DIN
            { 15, "API_ADC_DIN", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
        };
        static LinuxGPIODriver gpiob((uint32_t)HWMap::GPIOPort::GPIOB, gpiobConfig, NUM_ELEMS(gpiobConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpiocConfig[] = {
            // GPIOC0
            { 0, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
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
            // GPIOD0 = MEM_CS
            { 0, "MEM_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD2
            { 2, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD3
            { 3, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD4 = API_ADC_CS
            { 4, "API_ADC_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD5
            { 5, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD8 = S_API_TX_A
            { 8, "S_API_TX_A", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD9 = S_API_RX_A
            { 9, "S_API_RX_A", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD11
            { 11, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD12 = AP_ON
            { 12, "AP_ON", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD13 = AP_STEER_PORT
            { 13, "AP_STEER_PORT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD14 = AP_STEER_STBD
            { 14, "AP_STEER_STBD", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD15 = AP_STEER_ACTIVE
            { 15, "AP_STEER_ACTIVE", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
        };
        static LinuxGPIODriver gpiod((uint32_t)HWMap::GPIOPort::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig), gpioDataHandler);
        LinuxGPIODriver::LinuxConfig gpioeConfig[] = {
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
            // GPIOE6 = API_DAC_SW
            { 6, "API_DAC_SW", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate3 ) },
            // GPIOE7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE8
            { 8, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE9 = API_OPEN_D
            { 9, "API_OPEN_D", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate1 ) },
            // GPIOE10
            { 10, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE11 = API_OUT_SYNC
            { 11, "API_OUT_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE12
            { 12, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE13
            { 13, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static LinuxGPIODriver gpioe((uint32_t)HWMap::GPIOPort::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
    }
    {
        // Linux AAC Drivers
        static LinuxAACDataHandler aacDataHandler( ioDataHandler );
        static LinuxAACDriver api_outDriver((uint32_t)HWMap::AACPort::API_OUT, aacDataHandler);
        _pAAC[(uint32_t)HWMap::AACPort::API_OUT] = &api_outDriver;
    }
    {
        // Linux ADC Drivers
        static LinuxADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static LinuxADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        static LinuxAD7327ADCDriver api( (uint16_t)HWMap::ADCPort::API, adcDataHandler, Voltage::FromConstant( 10.0 ) );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::API] = &api;
    }
    {
        // Linux CAN Drivers
    }
    {
        // Linux DAC Drivers
        static LinuxDACDataHandler dacDataHandler( ioDataHandler );
        static LinuxDACDriver api_dacDriver((uint32_t)HWMap::DACPort::API_DAC, dacDataHandler);
        _pDAC[(uint32_t)HWMap::DACPort::API_DAC] = &api_dacDriver;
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
        // Schematic name S_API_A
        {   // USARTPort::MainAMicroLink
            char mainamicrolinkChannelName[50];
            BuildChannelName( mainamicrolinkChannelName, "MainAMicroLink" );
            USHORT mainamicrolinkUdpPort = GetUDPPort(mainamicrolinkChannelName);
            if (mainamicrolinkUdpPort)
            {
                static LinuxMulticastSocketDriver mainamicrolinkSocket(mainamicrolinkUdpPort);
                static USARTOverSocketDriver usart3(mainamicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::MainAMicroLink] = &usart3;
            } //
        }
        // Schematic name S_API_B
        {   // USARTPort::MainBMicroLink
            char mainbmicrolinkChannelName[50];
            BuildChannelName( mainbmicrolinkChannelName, "MainBMicroLink" );
            USHORT mainbmicrolinkUdpPort = GetUDPPort(mainbmicrolinkChannelName);
            if (mainbmicrolinkUdpPort)
            {
                static LinuxMulticastSocketDriver mainbmicrolinkSocket(mainbmicrolinkUdpPort);
                static USARTOverSocketDriver uart4(mainbmicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::MainBMicroLink] = &uart4;
            } //
        }
    }
    {
        // Linux SPI Master Drivers
        static LinuxSPIDataHandler spiDataHandler( ioDataHandler );
        //
        static LinuxSPIMasterDriver spi1( (uint32_t)HWMap::SPIPort::API, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::API] = &spi1;
        //
        static LinuxSPIMasterDriver spi2( (uint32_t)HWMap::SPIPort::API_ADC, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::API_ADC] = &spi2;
        //
        static LinuxSPIMasterDriver spi3( (uint32_t)HWMap::SPIPort::Mem, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi3;
    }
    {
        // NIL over USART Drivers
        static NILOverUSARTDriver nilOverUSART3(_pUSART[(uint32_t)HWMap::USARTPort::MainAMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::MainAMicroLink] = &nilOverUSART3;
        static NILOverUSARTDriver nilOverUART4(_pUSART[(uint32_t)HWMap::USARTPort::MainBMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::MainBMicroLink] = &nilOverUART4;
    }
    {
        // CAN over NIL Drivers
        static CANOverNILDriver canOverNIL1(_pNIL[(uint32_t)HWMap::NILPort::MainAMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::MainAMicroLink] = &canOverNIL1;
        static CANOverNILDriver canOverNIL2(_pNIL[(uint32_t)HWMap::NILPort::MainBMicroLink], NILDriver::TunnelAll);
        _pCAN[(uint32_t)HWMap::CANPort::MainBMicroLink] = &canOverNIL2;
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
        static LinuxPWMDriver api_open_d_pwm((uint16_t)HWMap::PWMPort::API_OPEN_D_PWM, pwmDataHandler);
        static LinuxPWMDriver api_dac_sw_pwm((uint16_t)HWMap::PWMPort::API_DAC_SW_PWM, pwmDataHandler);
        _pPWM[(uint32_t)HWMap::PWMPort::API_OPEN_D_PWM] = &api_open_d_pwm;
        _pPWM[(uint32_t)HWMap::PWMPort::API_DAC_SW_PWM] = &api_dac_sw_pwm;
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
            sprintf( buffer, pformat, 'B' );
        }
        else
        {
            sprintf( buffer, pformat, 'A' );
        }
        return buffer;
    }
    void BuildChannelName( char ( &output )[50], const char* pinput )
    {
        const char* punit = "SDU";
        // For SDUapi, map MainA/BMicroLink to ApiA/BMicroLink
        if ( pinput == "MainAMicroLink" )
        {
            pinput = "ApiAMicroLink";
        }
        else if ( pinput == "MainBMicroLink" )
        {
            pinput = "ApiBMicroLink";
        }
        else
        {
        }
        // PCU0.MicroLink ... etc.
        sprintf( output, "%s%d.%s", punit, Configuration::GetUInt( "HW", "unitinstance" ), pinput );
    }
    void CreatePipeName( char* poutput, const int len, const char* pinput, const char* pdefaultPipeName, bool appendUnit )
    {
        if ( pinput == nullptr )
        {
            strcpy( poutput, Comms::Pipe::BaseName );
            if ( appendUnit )
            {
                sprintf( poutput, "%sSDU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            sprintf( poutput, "%s%s", poutput, pdefaultPipeName );
        }
        else
        {
            if ( pinput[0] != '/' )
            {
                // Use the default base name
                strcpy( poutput, Comms::Pipe::BaseName );
            }
            else
            {
                // The input string includes the base name
                strcpy( poutput, RootPipeName );
            }
            if ( appendUnit )
            {
                sprintf( poutput, "%sSDU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strcat( poutput, pinput );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf( poutput, "%sSDU%uapi%u.%s", Comms::Pipe::BaseName,
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pdriverType );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreatePipeDriverPipeName( char* poutput, const int len, const char* pname )
    {
        // Create a unique pipe name by appending the unit instance number to the pipe name specified
        sprintf( poutput, "%s/%s_%u", RootPipeName, pname,
            Configuration::GetUInt( "HW", "unitinstance" ) );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateNVStoreFileName( char* poutput, const int len, const char* pname)
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf( poutput, "%s/SDU%u/api%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


