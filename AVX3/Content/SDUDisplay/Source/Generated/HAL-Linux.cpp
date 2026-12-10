/// HAL configuration for Linux framework
///
/// Linux HAL implementation for the com micro on SDU hardware.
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
///     -t ../../Platform/HJHAL/Templates/HAL-Linux.cpp.tmpl -o Source/Generated/HAL-Linux.cpp ../../Platform/HJHardwareDefinitions/SDUcomiMX6h100HAL.xml Source/SDUcomiMX6h100HALoverride.xml
///


// Includes
#include <stdint.h>
#include <stdio.h>
#include "HWMap.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Extensions/Blocking/LinuxSignalHandler.h"


#include "HJHAL/Extensions/LinuxuPDriver.h"


#include "HJHAL/Extensions/LinuxIPCSignalHandler.h"
#include "HJHAL/Extensions/LinuxUSARTOverPipeDriver.h"
#include "HJHAL/Extensions/NullUSARTDriver.h"


#include "HJHAL/CANOverNILDriver.h"
#include "HJHAL/NILDriver.h"
#include "HJHAL/NILOverUSARTDriver.h"


#include "HJHAL/Extensions/LinuxPipeDriver.h"
#include "HJHAL/Extensions/LinuxPipeOverSocketDriver.h"
#include "HJHAL/Extensions/LinuxClientSocketDriver.h"
#include "HJHAL/Extensions/LinuxServerSocketDriver.h"
#include "HJHAL/Extensions/NullSocketDriver.h"


#include "HJHAL/Extensions/LinuxNVDriver.h"


#include "HJHAL/Extensions/LinuxRTCDriver.h"


using namespace HamJet::RTE;
using namespace HamJet::Drivers;
// Local Data


uPDriver* HAL::_puPBase;
const uint32_t HAL::_naacs =  0;
AACDriver* HAL::_pAAC[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nadcs =  0;
ADCDriver* HAL::_pADC[1];    // Really '0' but we can't have a zero-size array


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


const uint32_t HAL::_ndacs =  0;
DACDriver* HAL::_pDAC[1];    // Really '0' but we can't have a zero-size array


// There is no Linux EthernetDriver yet - implement as needed...
const uint32_t HAL::_nethernets = 0;
EthernetDriver* HAL::_pEthernet[1];    // Really '0' but we can't have a zero-size array


// There is no Linux ExternalInterruptDriver yet - implement as needed...
const uint32_t HAL::_nexternalInterrupts = 0;
ExternalInterruptDriver* HAL::_pExternalInterrupts[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_ngpios = 0;
GPIODriver* HAL::_pGPIO[1];    // Really '0' but we can't have a zero-size array
// Not required for Linux - it doesn't do Boot Instructions
const uint8_t HAL::_StandardGPIOPortIndex[1] = { UINT8_MAX };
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
const uint32_t HAL::_npipes = 2;
PipeDriver* HAL::_pPipe[HAL::_npipes];
const uint32_t HAL::_npotentiometers = 0;
PotentiometerDriver* HAL::_pPotentiometer[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npulseins = 0;
PulseInDriver* HAL::_pPulseIn[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npulseouts = 0;
PulseOutDriver* HAL::_pPulseOut[1];     // Really '0' but we can't have a zero-size array


const uint32_t HAL::_npwms = 0;
PWMDriver* HAL::_pPWM[1];    // Really '0' but we can't have a zero-size array


RTCDriver* HAL::_prtc;
const uint32_t HAL::_nspis = 0;
SPIMasterDriver* HAL::_pSPI[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nusarts = 3;
USARTDriver* HAL::_pUSART[HAL::_nusarts];
const uint32_t HAL::_ngraphics = 0;
GraphicsDriver* HAL::_pGraphic[1];    // Really '0' but we can't have a zero-size array


const uint32_t HAL::_nsockets = 1;
SocketDriver* HAL::_pSocket[HAL::_nsockets];
// Class Implementation


void HAL::Init( Blocking::EventGroup* pEventGroup )
{
    // Create the signal handler for our Pipe and Socket drivers
    // This is a highlander so its creation here is enough
    static LinuxIPCSignalHandler ipcSignalHandler;
    // Explicitly ignore SIGPIPE, which is received when the other end of a FIFO is closed.
    Blocking::SignalHandler::IgnoreSignal( SIGPIPE );
    static LinuxuPDriver uP;
    _puPBase = &uP;
    {
        // Linux CAN Drivers
        // No CAN Drivers in Linux (yet)
    }
    {
        // Linux USART Drivers
        // USARTPort::Debug - overridden in HALGen to do nothing
        static NullUSARTDriver display;
        static Blocking::Event displayaRx = pEventGroup->MakeEvent();
        // Note: USARTOverPipeDriver (raw pipe) is default in Linux, Win32 will default to USARTDriver (formatted messages).
        // This will bite you when you want a Win32USARTOverPipeDriver (raw) or a LinuxUSARTDriver (formatted messages/actual Hardware) in HALGen.
        static LinuxUSARTOverPipeDriver displaya("/tmp/hj/DisplayAMainAMicroLinkRX.fifo", "/tmp/hj/DisplayAMainAMicroLinkTX.fifo", &displayaRx);


        static Blocking::Event displaybRx = pEventGroup->MakeEvent();
        // Note: USARTOverPipeDriver (raw pipe) is default in Linux, Win32 will default to USARTDriver (formatted messages).
        // This will bite you when you want a Win32USARTOverPipeDriver (raw) or a LinuxUSARTDriver (formatted messages/actual Hardware) in HALGen.
        static LinuxUSARTOverPipeDriver displayb("/tmp/hj/DisplayBMainBMicroLinkRX.fifo", "/tmp/hj/DisplayBMainBMicroLinkTX.fifo", &displaybRx);


        _pUSART[(uint32_t)HWMap::USARTPort::Debug] = &display;
        _pUSART[(uint32_t)HWMap::USARTPort::MainAMicroLink] = &displaya;
        _pUSART[(uint32_t)HWMap::USARTPort::MainBMicroLink] = &displayb;
    }
    {
        // NIL over USART Drivers
        static NILOverUSARTDriver nilOverDISPLAYA(_pUSART[(uint32_t)HWMap::USARTPort::MainAMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::MainAMicroLink] = &nilOverDISPLAYA;
        static NILOverUSARTDriver nilOverDISPLAYB(_pUSART[(uint32_t)HWMap::USARTPort::MainBMicroLink]);
        _pNIL[(uint32_t)HWMap::NILPort::MainBMicroLink] = &nilOverDISPLAYB;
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
        // Native Non-Volatile storage
        static LinuxNVDriver storage(131072, "/mnt/small/SDUDisplayStorage");


        _pNV[(uint32_t)HWMap::NVPort::Storage] = &storage;
    }
    {
        // Linux Pipe Drivers
        // Note all Linux pipes are "ByteMode".
        // The connection to the GUI process.
        static Blocking::Event gui_pipeRx = pEventGroup->MakeEvent();
        static LinuxClientSocketDriver gui_pipeSocket("/tmp/hj/gui_pipe");
        static LinuxPipeOverSocketDriver gui_pipe(gui_pipeSocket, &gui_pipeRx);
        // The connection to the Event Logger process.
        static LinuxPipeDriver eventloggerctl(nullptr, "/tmp/hj/eventLoggerCtl.fifo", nullptr);


        _pPipe[(uint32_t)HWMap::PipePort::GUI] = &gui_pipe;
        _pPipe[(uint32_t)HWMap::PipePort::EventLog] = &eventloggerctl;
    }
    static LinuxRTCDriver rtc;
    _prtc = &rtc;
    {
        // Linux Socket Drivers
        // A Socket for communicating privately between the SDUDisplay and SDUSupport Node Apps
        static LinuxClientSocketDriver support("/tmp/hj/Support");


        _pSocket[(uint32_t)HWMap::SocketPort::Support] = &support;
    }
}
