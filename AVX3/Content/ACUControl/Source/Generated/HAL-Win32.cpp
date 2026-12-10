/// HAL configuration for Win32 framework
///
/// Win32 HAL implementation for the ac micro on ACU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Win32.cpp.tmpl -o Source/Generated/HAL-Win32.cpp ../../Platform/HJHardwareDefinitions/ACUacF405h100HAL.xml Source/ACUacF405h100HALoverride.xml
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
#include "HJHAL/Extensions/Win32ISL28023ADCDriver.h"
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
#include "HJHAL/Extensions/Win32VRUDriver.h"


#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"
#include "HJHAL/GPSDriver.h"
#include "HJHAL/CHIMUMicroVRUDriver.h"
#include "HJHAL/Extensions/Win32MulticastSocketDriver.h"


using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
// Local Data


uPDriver* HAL::_puPBase;
const uint32_t HAL::_naacs =  0;
AACDriver* HAL::_pAAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nadcs =  4;
ADCDriver* HAL::_pADC[HAL::_nadcs];
const uint32_t HAL::_nvrus = 2;
VRUDriver* HAL::_pVRU[HAL::_nvrus];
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


const uint32_t HAL::_nexternalInterrupts = 1;
ExternalInterruptDriver* HAL::_pExternalInterrupts[HAL::_nexternalInterrupts];
const uint32_t HAL::_ngpios = 6;
GPIODriver* HAL::_pGPIO[HAL::_ngpios];
const uint8_t HAL::_StandardGPIOPortIndex[HAL::_ngpios] =
{   // Not required for Win32 - it doesn't do Boot Instructions
    UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX, UINT8_MAX,
};
const uint32_t HAL::_ngpss = 1;
GPSDriver* HAL::_pGPS[HAL::_ngpss];
const uint32_t HAL::_ni2cs = 1;
I2CMasterDriver* HAL::_pI2C[HAL::_ni2cs];
const uint32_t HAL::_nimus = 2;
IMUDriver* HAL::_pIMU[HAL::_nimus];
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
const uint32_t HAL::_nspis = 3;
SPIMasterDriver* HAL::_pSPI[HAL::_nspis];
const uint32_t HAL::_nusarts = 6;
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
            // GPIOA0 = SER_1_TX
            { 0, "SER_1_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOA1 = SER_1_RX
            { 1, "SER_1_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOA2 = MON_S_INT
            { 2, "MON_S_INT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA3 = MON_N_INT
            { 3, "MON_N_INT", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA4
            { 4, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA5 = IMU_X_C_SCK
            { 5, "IMU_X_C_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA6 = IMU_X_C_MISO
            { 6, "IMU_X_C_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA7 = IMU_X_C_MOSI
            { 7, "IMU_X_C_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate5 ) },
            // GPIOA8 = MCO (Don't enable MCO by default, for testing only. When configured as MCO = Alternate; Pull-None; Push-Pull; High Speed)
            { 8, "MCO", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOA9 = MICRO_B_TX
            { 9, "MICRO_B_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOA10 = MICRO_B_RX
            { 10, "MICRO_B_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOA11 = NMEA2K_RX
            { 11, "NMEA2K_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
            // GPIOA12 = NMEA2K_TX
            { 12, "NMEA2K_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate9 ) },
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
            // GPIOB5 = IMU_I_MOSI
            { 5, "IMU_I_MOSI", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOB6
            { 6, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOB7 = DBG_GPIO
            { 7, "DBG_GPIO", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOB8 = MON_SCL
            { 8, "MON_SCL", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
            // GPIOB9 = MON_SDA
            { 9, "MON_SDA", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate4 ) },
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
            // GPIOC0 = MON_48V_C
            { 0, "MON_48V_C", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC1 = MON_5V_C
            { 1, "MON_5V_C", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC2 = MON_5V_M
            { 2, "MON_5V_M", (GPIODriver::Config)( GPIODriver::Config::TypeAnalog ) },
            // GPIOC3 = PWR_5VC_ON
            { 3, "PWR_5VC_ON", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC4 = PWR_N_ON
            { 4, "PWR_N_ON", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC5 = PWR_S_ON
            { 5, "PWR_S_ON", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC6 = MICRO_A_TX
            { 6, "MICRO_A_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC7 = MICRO_A_RX
            { 7, "MICRO_A_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC8 = PWR_SHDN_B
            { 8, "PWR_SHDN_B", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC9 = PWR_SHDN_A
            { 9, "PWR_SHDN_A", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOC10 = IMU_I_SCK
            { 10, "IMU_I_SCK", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC11 = IMU_I_MISO
            { 11, "IMU_I_MISO", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate6 ) },
            // GPIOC12 = IMU_C_TX
            { 12, "IMU_C_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOC13 = BNOTA
            { 13, "BNOTA", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOC14 = LED_GRN_C
            { 14, "LED_GRN_C", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOC15 = LED_RED_C
            { 15, "LED_RED_C", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
        };
        static Win32GPIODriver gpioc((uint32_t)HWMap::GPIOPort::GPIOC, gpiocConfig, NUM_ELEMS(gpiocConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiodConfig[] = {
            // GPIOD0 = IMU_X_SYNC
            { 0, "IMU_X_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD1 = IMU_X_CS
            { 1, "IMU_X_CS", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD2 = IMU_C_RX
            { 2, "IMU_C_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate8 ) },
            // GPIOD3 = LED_GRN_D
            { 3, "LED_GRN_D", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD4 = LED_RED_D
            { 4, "LED_RED_D", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD5 = DBG_TX
            { 5, "DBG_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD6 = DBG_RX
            { 6, "DBG_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD7
            { 7, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD8 = SER_2_TX
            { 8, "SER_2_TX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD9 = SER_2_RX
            { 9, "SER_2_RX", (GPIODriver::Config)( GPIODriver::Config::TypeAlternate + GPIODriver::Config::Alternate7 ) },
            // GPIOD10 = SER_2_RX_SRC
            { 10, "SER_2_RX_SRC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD11 = SER_D_TX_SRC
            { 11, "SER_D_TX_SRC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD12 = SER_B_TX_SRC
            { 12, "SER_B_TX_SRC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOD13 = SER_B_TX_EN
            { 13, "SER_B_TX_EN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOD14
            { 14, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOD15
            { 15, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpiod((uint32_t)HWMap::GPIOPort::GPIOD, gpiodConfig, NUM_ELEMS(gpiodConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpioeConfig[] = {
            // GPIOE0 = IMU_X_RESET
            { 0, "IMU_X_RESET", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE1 = IMU_X_DRDY
            { 1, "IMU_X_DRDY", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE2 = IMU_I_CS1
            { 2, "IMU_I_CS1", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE3 = IMU_I_INT1
            { 3, "IMU_I_INT1", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE4 = IMU_I_SYNC
            { 4, "IMU_I_SYNC", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE5 = IMU_I_CS2
            { 5, "IMU_I_CS2", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE6 = IMU_I_INT2
            { 6, "IMU_I_INT2", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE7 = SER_S_SHDN
            { 7, "SER_S_SHDN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE8 = SER_D_SHDN
            { 8, "SER_D_SHDN", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE9 = SER_S_MODE
            { 9, "SER_S_MODE", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE10 = SER_D_MODE
            { 10, "SER_D_MODE", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE11 = IMU_C_RESET
            { 11, "IMU_C_RESET", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialHigh ) },
            // GPIOE12 = IMU_C_ISP
            { 12, "IMU_C_ISP", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE13 = ISO_OUT
            { 13, "ISO_OUT", (GPIODriver::Config)( GPIODriver::Config::TypeOutput + GPIODriver::Config::InitialLow ) },
            // GPIOE14 = ISO_IN
            { 14, "ISO_IN", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOE15 = Anonymous
            { 15, "Anonymous", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioe((uint32_t)HWMap::GPIOPort::GPIOE, gpioeConfig, NUM_ELEMS(gpioeConfig), gpioDataHandler);
        Win32GPIODriver::Win32Config gpiohConfig[] = {
            // GPIOH0 = OSC
            { 0, "OSC", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
            // GPIOH1
            { 1, "", (GPIODriver::Config)( GPIODriver::Config::TypeInput ) },
        };
        static Win32GPIODriver gpioh((uint32_t)HWMap::GPIOPort::GPIOH, gpiohConfig, NUM_ELEMS(gpiohConfig), gpioDataHandler);
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOA] = &gpioa;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOB] = &gpiob;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOC] = &gpioc;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOD] = &gpiod;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOE] = &gpioe;
        _pGPIO[(uint32_t)HWMap::GPIOPort::GPIOH] = &gpioh;
    }
    {
        // Win32 ADC Drivers
        static Win32ADCDataHandler adcDataHandler( ioDataHandler );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc1( (uint16_t)HWMap::ADCPort::ADC1, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        // Sampling time: 36 MHz, 492 cycles: 492/36000000 = 0.000013667
        static Win32ADCDriver adc2( (uint16_t)HWMap::ADCPort::ADC2, adcDataHandler, Voltage::FromConstant( 3.3 ) );
        static Win32ISL28023ADCDriver mon_nmea2k( (uint16_t)HWMap::ADCPort::MON_NMEA2K, adcDataHandler );
        static Win32ISL28023ADCDriver mon_ser( (uint16_t)HWMap::ADCPort::MON_SER, adcDataHandler );
        _pADC[(uint32_t)HWMap::ADCPort::ADC1] = &adc1;
        _pADC[(uint32_t)HWMap::ADCPort::ADC2] = &adc2;
        _pADC[(uint32_t)HWMap::ADCPort::MON_NMEA2K] = &mon_nmea2k;
        _pADC[(uint32_t)HWMap::ADCPort::MON_SER] = &mon_ser;
    }
    {
        // Win32 CAN Drivers
        // Schematic name NMEA2K
        char nmea2000DefaultPipe[50];
        BuildChannelName( nmea2000DefaultPipe, "CANNMEA2000" );
        const char* pNMEA2000ChannelName = Configuration::Get("pipe", "CANNMEA2000", NULL, nmea2000DefaultPipe);
        USHORT nmea2000UdpPort = GetUDPPort(pNMEA2000ChannelName);
        if ( nmea2000UdpPort )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine("NMEA2000 UDP ChannelName=%s, Port=%d", pNMEA2000ChannelName, nmea2000UdpPort);
            // In this implementation, Win32Sockets are UDP Sockets:
            static Win32MulticastSocketDriver can1Socket(nmea2000UdpPort);
            static CANOverSocketDriver can1CAN(can1Socket);
            _pCAN[(uint32_t)HWMap::CANPort::NMEA2000] = &can1CAN;
        }
    }
    {
        // Win32 ExternalInterrupt Drivers


        static Win32ExternalInterruptDataHandler externalInterruptDataHandler( ioDataHandler );
        Win32ExternalInterruptDriver::Config internalConfigs[] = {
            // GPIOE.1 = IMU_X_DRDY
            (Win32ExternalInterruptDriver::Config)( (1 & Win32ExternalInterruptDriver::Config::PinMask) + (0x40 & Win32ExternalInterruptDriver::Config::PortMask) + Win32ExternalInterruptDriver::Config::RisingEdge ),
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
        // Schematic name MICRO_B
        {   // USARTPort::MainBMicroLink
            char mainbmicrolinkChannelName[50];
            BuildChannelName( mainbmicrolinkChannelName, "MainBMicroLink" );
            USHORT mainbmicrolinkUdpPort = GetUDPPort(mainbmicrolinkChannelName);
            if (mainbmicrolinkUdpPort)
            {
                static Win32MulticastSocketDriver mainbmicrolinkSocket(mainbmicrolinkUdpPort);
                static USARTOverSocketDriver usart1(mainbmicrolinkSocket);
                _pUSART[(uint32_t)HWMap::USARTPort::MainBMicroLink] = &usart1;
            } //
        }
        {   // USARTPort::Debug - overridden in HALGen to do nothing
            static NullUSARTDriver usart2;
            _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &usart2;
        }
        {   // USARTPort::SER_2
            //static Blocking::Event usart3rx = pEventGroup->MakeEvent();
            USARTDriver::Config usart3Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
                + USARTDriver::Config::FullDuplex
                + USARTDriver::Config::DataBits8
                + USARTDriver::Config::StopBits1
                + USARTDriver::Config::ParityOff
                + USARTDriver::Config::LSBitFirst);
            // Note: USARTOverPipeDriver (raw pipe) is default in Linux, Win32 will default to USARTDriver (formatted messages).
            // This will bite you when you want a Win32USARTOverPipeDriver (raw) or a LinuxUSARTDriver (formatted messages/actual Hardware) in HALGen.
            static Win32USARTDriver usart3((uint32_t)HWMap::USARTPort::SER_2, usart3Config, usartDataHandler, nullptr);
            _pUSART[(uint32_t)HWMap::USARTPort::SER_2] = &usart3;
        } //


        {   // USARTPort::SER_1
            //static Blocking::Event uart4rx = pEventGroup->MakeEvent();
            USARTDriver::Config uart4Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
                + USARTDriver::Config::FullDuplex
                + USARTDriver::Config::DataBits8
                + USARTDriver::Config::StopBits1
                + USARTDriver::Config::ParityOff
                + USARTDriver::Config::LSBitFirst);
            // Note: USARTOverPipeDriver (raw pipe) is default in Linux, Win32 will default to USARTDriver (formatted messages).
            // This will bite you when you want a Win32USARTOverPipeDriver (raw) or a LinuxUSARTDriver (formatted messages/actual Hardware) in HALGen.
            static Win32USARTDriver uart4((uint32_t)HWMap::USARTPort::SER_1, uart4Config, usartDataHandler, nullptr);
            _pUSART[(uint32_t)HWMap::USARTPort::SER_1] = &uart4;
        } //


        {   // USARTPort::IMU_C
            //static Blocking::Event uart5rx = pEventGroup->MakeEvent();
            USARTDriver::Config uart5Config = (USARTDriver::Config)(USARTDriver::Config::AsynchronousMode
                + USARTDriver::Config::FullDuplex
                + USARTDriver::Config::DataBits8
                + USARTDriver::Config::StopBits1
                + USARTDriver::Config::ParityOff
                + USARTDriver::Config::LSBitFirst);
            // Note: USARTOverPipeDriver (raw pipe) is default in Linux, Win32 will default to USARTDriver (formatted messages).
            // This will bite you when you want a Win32USARTOverPipeDriver (raw) or a LinuxUSARTDriver (formatted messages/actual Hardware) in HALGen.
            static Win32USARTDriver uart5((uint32_t)HWMap::USARTPort::IMU_C, uart5Config, usartDataHandler, nullptr);
            _pUSART[(uint32_t)HWMap::USARTPort::IMU_C] = &uart5;
        } //
        // Schematic name MICRO_A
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
        static Win32SPIMasterDriver spi1( (uint32_t)HWMap::SPIPort::IMU_X, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::IMU_X] = &spi1;
        //
        static Win32SPIMasterDriver spi2( (uint32_t)HWMap::SPIPort::Mem, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::Mem] = &spi2;
        //
        static Win32SPIMasterDriver spi3( (uint32_t)HWMap::SPIPort::IMU_I, spiDataHandler );
        _pSPI[(uint32_t)HWMap::SPIPort::IMU_I] = &spi3;
    }
    {
        // NIL over USART Drivers
        static NILOverUSARTDriver nilOverUSART6(_pUSART[(uint32_t)HWMap::USARTPort::MainAMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::MainAMicroLink] = &nilOverUSART6;
        static NILOverUSARTDriver nilOverUSART1(_pUSART[(uint32_t)HWMap::USARTPort::MainBMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::MainBMicroLink] = &nilOverUSART1;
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
    {
        // External VRU Drivers
        // CHIMU Driver
        static CHIMUMicroVRUDriver chimuVRU0(_pUSART[(uint32_t)HWMap::USARTPort::IMU_C], 100, 170);
        // Xsens VRU - Use the Win32VRUDriver
        char vruPipeName[MAX_PATH];
        CreateDataHandlerPipeName( vruPipeName, MAX_PATH, "VRU");
        static Blocking::Event vruRx = pEventGroup->MakeEvent();
        static Blocking::Event vruUp = pEventGroup->MakeEvent();
        static Win32VRUDataHandler vruDataHandler(vruPipeName, &vruRx, &vruUp);
        static Win32VRUDriver xsensVRU1((uint16_t)HWMap::VRUPort::Xsens, vruDataHandler);
        _pVRU[(uint32_t)HWMap::VRUPort::CHIMU] = &chimuVRU0;
        _pIMU[(uint32_t)HWMap::IMUPort::CHIMU] = &chimuVRU0;
        _pVRU[(uint32_t)HWMap::VRUPort::Xsens] = &xsensVRU1;
        _pIMU[(uint32_t)HWMap::IMUPort::Xsens] = &xsensVRU1;
    }
    {
        // GPS Drivers


        static GPSDriver gps(_pUSART[(uint32_t)HWMap::USARTPort::SER_1]);
        _pGPS[(uint32_t)HWMap::GPSPort::GPS] = &gps;
    }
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
        const char* punit = "ACU";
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
                sprintf_s( poutput, len, "%sACU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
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
                sprintf_s( poutput, len, "%sACU%u.", poutput, Configuration::GetUInt( "HW", "unitinstance" ) );
            }
            strcat_s( poutput, len, pinput );
        }
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
    void CreateDataHandlerPipeName( char* poutput, const int len, const char* pdriverType )
    {
        // Note that the hard-coded parts of this string are generated from unit and micro fields of HAL.xml:
        sprintf_s( poutput, len, "%sACU%uac%u.%s", Comms::Pipe::BaseName,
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
        sprintf_s( poutput, len, "%s\\ACU%u\\ac%u%s.bin", Configuration::Get( "HW", "nvstore", "", "." ),
            Configuration::GetUInt( "HW", "unitinstance" ),
            Configuration::GetUInt( "HW", "microinstance" ),
            pname );
        Diagnostics::Trace::WriteLine( "%s", poutput );
    }
}
// Anonymous namespace


