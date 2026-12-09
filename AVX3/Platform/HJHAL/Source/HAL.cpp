/// Hardware Abstraction Layer interface.
/// Manages hardware initialisation and provides a generic interface to the instantiated uP-specific hardware Drivers.
///

// Includes
#include <stdint.h>

#include "HJHAL/HAL.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Types

namespace
{
    // Local data

    // A null Implementation of Diagnostics interfaces using the default constructor.
    // Used by functions that return references to Diagnostics to provide default values in the event that returning
    // real Diagnostics is impossible.
    static const CANDriverDiagnostics DefaultCANDriverDiagnostics;
    static const ADCDriverDiagnostics DefaultADCDriverDiagnostics;
    static const ADCChannelDiagnostics DefaultADCChannelDiagnostics;
    static const RingDriverDiagnostics DefaultRingDriverDiagnostics;
    static const NILDriverDiagnostics DefaultNILDriverDiagnostics;
    static const USARTDriverDiagnostics DefaultUSARTDriverDiagnostics;
    static const EthernetDriverDiagnostics DefaultEthernetDriverDiagnostics;
}


// Class Implementation

//=========================================================================
// HAL::Init()
// The HAL::Init() function is not provided here. It is expected to be
// provided by the Application consuming this library (and is usually
// generated auto-magically.)
// It should initialise all the uP Hardware, and set up the HAL pointers
// to the Driver instances.
//=========================================================================


// ===== GPIO Interface =====

bool HAL::ReadPin( HWMap::InputPin pin, bool& reading, bool senseAware /*=false*/ )
{
    uint16_t driverNum = GPIOGetDriverNum( pin );
    if ( ( pin < HWMap::ChannelNone ) && ( driverNum < _ngpios ) && ( _pGPIO[driverNum] != nullptr ) )
    {
        if ( _pGPIO[driverNum]->Read( GPIOGetPinNum( pin ), reading ) )
        {
            if ( senseAware && GPIOGetInverted( pin ) )
            {
                reading = !reading;
            }
            return true;
        }
        return false;
    }
    // Illegal Pin or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::WritePin( HWMap::OutputPin pin, bool active, bool senseAware /*=false*/ )
{
    uint16_t driverNum = GPIOGetDriverNum( pin );
    if ( ( pin < HWMap::ChannelNone ) && ( driverNum < _ngpios ) && ( _pGPIO[driverNum] != nullptr ) )
    {
        if ( senseAware && GPIOGetInverted( pin ) )
        {
            active = !active;
        }
        return _pGPIO[driverNum]->Write( GPIOGetPinNum( pin ), active );
    }
    // Illegal Pin or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::TogglePin( HWMap::OutputPin pin )
{
    uint16_t driverNum = GPIOGetDriverNum( pin );
    if ( ( pin < HWMap::ChannelNone ) && ( driverNum < _ngpios ) && ( _pGPIO[driverNum] != nullptr ) )
    {
        return _pGPIO[driverNum]->Toggle( GPIOGetPinNum( pin ) );
    }
    // Illegal Pin or Driver
    _DEBUG_ASSERT_( false );
    return false;
}


// ===== AAC Interface =====

bool HAL::EnableAAC( HWMap::AACChannel channel, bool enable )
{
    uint16_t driverNum = AACGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _naacs ) && ( _pAAC[driverNum] != nullptr ) )
    {
        return _pAAC[driverNum]->Enable( AACGetChannelNum( channel ), enable );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ConfigureAACOutput( HWMap::AACChannel channel, Voltage& maxVoltage, bool isBipolar /*=false*/ )
{
    uint16_t driverNum = AACGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _naacs ) && ( _pAAC[driverNum] != nullptr ) )
    {
        return _pAAC[driverNum]->ConfigureOutput( AACGetChannelNum( channel ), maxVoltage, isBipolar );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ConfigureAACOutput( HWMap::AACChannel channel, CurrentUltraLow& minCurrent, CurrentUltraLow& maxCurrent )
{
    uint16_t driverNum = AACGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _naacs ) && ( _pAAC[driverNum] != nullptr ) )
    {
        return _pAAC[driverNum]->ConfigureOutput( AACGetChannelNum( channel ), minCurrent, maxCurrent );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

void HAL::FlushAllAACs()
{
    for ( uint16_t port = 0; port < _naacs; port++ )
    {
        if ( _pAAC[port] != nullptr )
        {
            _pAAC[port]->Flush();
        }
    }
}

Voltage HAL::AACMaximumVoltage( HWMap::AACChannel channel )
{
    uint16_t driverNum = AACGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _naacs ) && ( _pAAC[driverNum] != nullptr ) )
    {
        return _pAAC[driverNum]->MaximumVoltage();
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return Voltage::Error;
}

CurrentUltraLow HAL::AACMaximumCurrent( HWMap::AACChannel channel )
{
    uint16_t driverNum = AACGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _naacs ) && ( _pAAC[driverNum] != nullptr ) )
    {
        return _pAAC[driverNum]->MaximumCurrent();
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return CurrentUltraLow::Error;
}


// ===== ADC Interface =====

bool HAL::Reinitialise( HWMap::ADCChannel channel )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->Reinitialise();
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ReadADC( HWMap::ADCChannel channel, int32_t& reading )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->Read( ADCGetChannelNum( channel ), reading );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ReadADC( HWMap::ADCChannel channel, VoltageBipolarLong& reading )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->ReadVoltage( ADCGetChannelNum( channel ), reading );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ReadADCBurst( HWMap::ADCChannel channel, int32_t* preadings, uint16_t count )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->ReadBurst( ADCGetChannelNum( channel ), preadings, count );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ReadADCAsync( HWMap::ADCChannel channel, Patterns::IFunctor2<void, bool, int32_t>& callback )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->Read( ADCGetChannelNum( channel ), callback );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

int32_t HAL::DenormaliseADCReading( HWMap::ADCChannel channel, int32_t reading )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->DenormaliseADCReading( ADCGetChannelNum( channel ), reading );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return 0;
}

uint16_t HAL::GetADCFSD( HWMap::ADCChannel channel )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->FSD();
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return 0;
}

uint8_t HAL::GetADCSignBitPosition( HWMap::ADCChannel channel )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( (channel < HWMap::ChannelNone) && (driverNum < _nadcs) && (_pADC[driverNum] != nullptr) )
    {
        return _pADC[driverNum]->SignBitPosition();
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return 0;
}

Voltage HAL::ADCMaximumVoltage( HWMap::ADCChannel channel )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->MaximumVoltage();
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return Voltage::Error;
}

bool HAL::ConfigureADCInput( HWMap::ADCChannel channel, Voltage maxVoltage, bool isBipolar /*= false*/ )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->ConfigureInput( ADCGetChannelNum( channel ), maxVoltage, isBipolar );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

VoltageBipolarLong HAL::FullScaleVoltage( HWMap::ADCChannel channel )
{
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( (channel < HWMap::ChannelNone) && (driverNum < _nadcs) && (_pADC[driverNum] != nullptr) )
    {
        return _pADC[driverNum]->FullScaleVoltage( ADCGetChannelNum( channel ) );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return VoltageBipolarLong::Error;
}

// ===== Capture Interface =====

uint_fast8_t HAL::ReadCapture( HWMap::CaptureChannel channel, uint16_t* presults, uint_fast8_t count )
{
    uint16_t driverNum = CaptureGetDriverNum( channel );
    if ( channel < HWMap::ChannelNone && driverNum < _nCaptures && _pCapture[driverNum] != nullptr )
    {
        return _pCapture[driverNum]->Read( CaptureGetChannelNum( channel ), presults, count );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return 0;
}

uint32_t HAL::GetCaptureReceived( HWMap::CaptureChannel channel )
{
    uint16_t driverNum = CaptureGetDriverNum( channel );
    if ( channel < HWMap::ChannelNone && driverNum < _nCaptures && _pCapture[driverNum] != nullptr )
    {
        return _pCapture[driverNum]->Received( CaptureGetChannelNum( channel ) );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return 0;
}


// ===== ConstantCurrent Interface =====

bool HAL::SetConstantCurrent( HWMap::ConstantCurrentChannel channel, uint16_t milliAmps )
{
    uint16_t driverNum = ConstantCurrentGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nConstantCurrents ) && ( _pConstantCurrents[driverNum] != nullptr ) )
    {
        return ( _pConstantCurrents[driverNum]->SetCurrentDemand( ConstantCurrentGetChannelNum( channel ), milliAmps ) == ErrorOK );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

void HAL::SetConstantCurrentDitherEnabled( HWMap::ConstantCurrentChannel channel, bool enable )
{
    uint16_t driverNum = ConstantCurrentGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nConstantCurrents ) && ( _pConstantCurrents[driverNum] != nullptr ) )
    {
        _pConstantCurrents[driverNum]->SetDitherEnabled( ConstantCurrentGetChannelNum( channel ), enable );
    }
    else
    {
        // Illegal Channel or Driver
        _DEBUG_ASSERT_( false );
    }
}

void HAL::SetConstantCurrentDitherAmplitude( HWMap::ConstantCurrentChannel channel, uint16_t peakToPeakMilliAmps )
{
    uint16_t driverNum = ConstantCurrentGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nConstantCurrents ) && ( _pConstantCurrents[driverNum] != nullptr ) )
    {
        _pConstantCurrents[driverNum]->SetDitherAmplitude( ConstantCurrentGetChannelNum( channel ), peakToPeakMilliAmps );
    }
    else
    {
        // Illegal Channel or Driver
        _DEBUG_ASSERT_( false );
    }
}

bool HAL::GetConstantCurrentDriverProperty( HWMap::ConstantCurrentChannel channel, ConstantCurrentDriver::ChannelProperty property, uint16_t& out )
{
    uint16_t driverNum = ConstantCurrentGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nConstantCurrents ) && ( _pConstantCurrents[driverNum] != nullptr ) )
    {
        return ( _pConstantCurrents[driverNum]->GetChannelProperty( ConstantCurrentGetChannelNum( channel ), property, out ) == ErrorOK );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ConfigureConstantCurrent( HWMap::ConstantCurrentChannel channel, ConstantCurrentDriver::ChannelConfig* pconfig )
{
    uint16_t driverNum = ConstantCurrentGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nConstantCurrents ) && ( _pConstantCurrents[driverNum] != nullptr ) )
    {
        return ( _pConstantCurrents[driverNum]->ConfigureChannel( ConstantCurrentGetChannelNum( channel ), pconfig ) == ErrorOK );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}


// ===== DAC Interface =====

void HAL::SetDAC( HWMap::DACChannel channel, uint16_t value )
{
    uint16_t driverNum = DACGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _ndacs ) && ( _pDAC[driverNum] != nullptr ) )
    {
        _pDAC[driverNum]->Set( DACGetChannelNum( channel ), value );
    }
    else
    {
        // Illegal Channel or Driver
        _DEBUG_ASSERT_( false );
    }
}


// ===== PWM Interface =====

bool HAL::SetPWMFrequency( HWMap::PWMChannel channel, uint32_t hertz )
{
    uint16_t driverNum = PWMGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npwms ) && ( _pPWM[driverNum] != nullptr ) )
    {
        return _pPWM[driverNum]->SetFrequency( hertz );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::SetPWMDutyCycle( HWMap::PWMChannel channel, uint16_t dutyCycle )
{
    uint16_t driverNum = PWMGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npwms ) && ( _pPWM[driverNum] != nullptr ) )
    {
        return _pPWM[driverNum]->SetDutyCycle( PWMGetChannelNum( channel ), dutyCycle );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ReadPWMFrequency( HWMap::PWMChannel channel, uint32_t& hertz )
{
    uint16_t driverNum = PWMGetDriverNum( channel );
    if ( channel < HWMap::ChannelNone && driverNum < _npwms && _pPWM[driverNum] != nullptr )
    {
        return _pPWM[driverNum]->Frequency( channel, hertz );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ReadPWMDutyCycle( HWMap::PWMChannel channel, uint16_t& dutyCycle )
{
    uint16_t driverNum = PWMGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npwms ) && ( _pPWM[driverNum] != nullptr ) )
    {
        return _pPWM[driverNum]->DutyCycle( PWMGetChannelNum( channel ), dutyCycle );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::EnablePWM( HWMap::PWMChannel channel, bool enable )
{
    uint16_t driverNum = PWMGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npwms ) && ( _pPWM[driverNum] != nullptr ) )
    {
        return _pPWM[driverNum]->Enable( PWMGetChannelNum( channel ), enable );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::FlushAllPWMs()
{
    // Default to 'It Worked'
    bool result = true;
    // Pass through Flushing ALL PWMs, and recording if ANY of them fail...
    for ( uint32_t port = 0; port < _npwms; port++ )
    {
        if ( _pPWM[port] != nullptr )
        {
            result = _pPWM[port]->Flush() && result;
        }
    }
    return result;
}

uint32_t HAL::PWMMaximumFrequency( HWMap::PWMChannel channel )
{
    uint16_t driverNum = PWMGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npwms ) && ( _pPWM[driverNum] != nullptr ) )
    {
        return _pPWM[driverNum]->MaxFrequency();
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return 0uL;
}


// ===== Pulse In Interface =====

bool HAL::ReadPulseInFrequency( HWMap::PulseInChannel channel, uint32_t& hertz )
{
    uint16_t driverNum = PulseInGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npulseins ) && ( _pPulseIn[driverNum] != nullptr ) )
    {
        return _pPulseIn[driverNum]->Frequency( PulseInGetChannelNum( channel ), hertz );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::ReadPulseInDutyCycle( HWMap::PulseInChannel channel, uint16_t& dutyCycle )
{
    uint16_t driverNum = PulseInGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npulseins ) && ( _pPulseIn[driverNum] != nullptr ) )
    {
        return _pPulseIn[driverNum]->DutyCycle( PulseInGetChannelNum( channel ), dutyCycle );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}


// ===== Pulse Out Interface =====

bool HAL::SetPulseOutFrequency( HWMap::PulseOutPort port, int32_t milliHertz )
{
    uint32_t pulseNo = (uint32_t)port;
    if ( ( pulseNo < HWMap::PortNone ) && ( pulseNo < _npulseouts ) && ( _pPulseOut[pulseNo] != nullptr ) )
    {
        return _pPulseOut[pulseNo]->SetFrequency( milliHertz );
    }
    // Illegal Port or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::SetPulseOutSequence( HWMap::PulseOutPort port, const uint16_t* psequence, uint_fast8_t sequenceLength )
{
    uint32_t pulseNo = (uint32_t)port;
    if ( ( pulseNo < HWMap::PortNone ) && ( pulseNo < _npulseouts ) && ( _pPulseOut[pulseNo] != nullptr ) )
    {
        return _pPulseOut[pulseNo]->SetSequence( psequence, sequenceLength );
    }
    // Illegal Port or Driver
    _DEBUG_ASSERT_( false );
    return false;
}


// ===== External Interrupt Interface =====

bool HAL::ArmExternalInterrupt( HWMap::ExternalInterruptChannel channel,
                                ExternalInterruptDriver::ExternalInterruptFunctor& callback )
{
    if ( channel < HWMap::ChannelNone )
    {
        uint32_t deviceNum = ExternalInterruptGetDriverNum( channel );
        if ( ( deviceNum < _nexternalInterrupts ) && ( _pExternalInterrupts[deviceNum] != nullptr ) )
        {
            return _pExternalInterrupts[deviceNum]->Arm( ExternalInterruptGetChannelNum( channel ), callback );
        }
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::DisarmExternalInterrupt( HWMap::ExternalInterruptChannel channel )
{
    if ( channel < HWMap::ChannelNone )
    {
        uint32_t deviceNum = ExternalInterruptGetDriverNum( channel );
        if ( ( deviceNum < _nexternalInterrupts ) && ( _pExternalInterrupts[deviceNum] != nullptr ) )
        {
            return _pExternalInterrupts[deviceNum]->Disarm( ExternalInterruptGetChannelNum( channel ) );
        }
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}


// ===== Potentiometer Interface =====

bool HAL::SetPotentiometer( HWMap::PotentiometerChannel channel, uint16_t value )
{
    uint16_t driverNum = PotentiometerGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npotentiometers ) && ( _pPotentiometer[driverNum] != nullptr ) )
    {
        return _pPotentiometer[driverNum]->Set( PotentiometerGetChannelNum( channel ), value );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}

bool HAL::CommitPotentiometer( HWMap::PotentiometerChannel channel, uint16_t value )
{
    uint16_t driverNum = PotentiometerGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _npotentiometers ) && ( _pPotentiometer[driverNum] != nullptr ) )
    {
        return _pPotentiometer[driverNum]->Commit( PotentiometerGetChannelNum( channel ), value );
    }
    // Illegal Channel or Driver
    _DEBUG_ASSERT_( false );
    return false;
}


// ===== RTC Interface =====

bool HAL::Time( UnixTime& currentTime, CentiSeconds& currentCentiSeconds )
{
    if ( !TimeIsValid() )
    {
        return false;
    }
    return _prtc->Time( currentTime, currentCentiSeconds );
}

bool HAL::SetTime( UnixTime currentTime, CentiSeconds currentCentiSeconds )
{
    if ( ( _prtc == nullptr ) ||
            !( ( _prtc->Status() == ErrorOK ) || ( _prtc->Status() == ErrorNotInitialised ) ) )
    {
        return false;
    }
    return _prtc->SetTime( currentTime, currentCentiSeconds );
}

bool HAL::TimeIsValid()
{
    if ( ( _prtc == nullptr ) || ( _prtc->Status() != ErrorOK ) )
    {
        return false;
    }
    return true;
}


// ===== uP Interface =====

void HAL::FeedWatchdog()
{
    if ( _puPBase != nullptr )
    {
        _puPBase->FeedWatchdog();
    }
}

void HAL::Reset( ResetType type )
{
    _DEBUG_ASSERT_( _puPBase != nullptr );
    if ( _puPBase != nullptr )
    {
        _puPBase->Reset( type );
    }
    else
    {
        for ( ;;) { }
    }
}

uint32_t HAL::GetDeviceGUID()
{
    _DEBUG_ASSERT_( _puPBase != nullptr );
    if ( _puPBase != nullptr )
    {
        return _puPBase->GetDeviceGUID();
    }
    return 0xBADC0DE;
}

void HAL::SetInternalADCVref( Voltage referenceV )
{
    _DEBUG_ASSERT_( _puPBase != nullptr );
    if ( _puPBase != nullptr )
    {
        _puPBase->SetInternalADCReference( referenceV );
    }
}

bool HAL::StartedFromWarmReset()
{
    _DEBUG_ASSERT_( _puPBase != nullptr );
    if ( _puPBase != nullptr )
    {
        return uPDriver::ResetTypeIsWarm( uPDriver::LastReset );
    }
    // Assume Cold Reset
    return false;
}

void HAL::WritePinOnWarmReset( HWMap::OutputPin pin, bool active, bool senseAware /*=false*/ )
{
    if ( ( _puPBase != nullptr ) && ( pin != HWMap::ChannelNone ) )
    {
        uint16_t driverNum = GPIOGetDriverNum( pin );
        if ( ( driverNum < _ngpios ) && ( _StandardGPIOPortIndex[driverNum] != UINT8_MAX ) )
        {
            bool state = ( senseAware && GPIOGetInverted( pin ) ) ? !active : active;
            uint16_t pinIndex = GPIOGetPinNum( pin );

            _puPBase->LeaveWritePinBootInstruction( _StandardGPIOPortIndex[driverNum], pinIndex, state );
        }
    }
}

bool HAL::CheckWritePinOnWarmReset( HWMap::OutputPin pin, bool& active, bool senseAware /*=false*/ )
{
    bool set = false;
    if ( ( _puPBase != nullptr ) && ( pin != HWMap::ChannelNone ) )
    {
        uint16_t driverNum = GPIOGetDriverNum( pin );
        if ( ( driverNum < _ngpios ) && ( _StandardGPIOPortIndex[driverNum] != UINT8_MAX ) )
        {
            uint16_t pinIndex = GPIOGetPinNum( pin );
            bool state = false;
            set = _puPBase->ReadWritePinBootInstruction( _StandardGPIOPortIndex[driverNum], pinIndex, state );
            if ( set )
            {
                active = ( senseAware && GPIOGetInverted( pin ) ) ? !state : state;
            }
        }
    }
    return set;
}


// ===== Find 'XxxPort' Interface =====

AACDriver* HAL::AACPort( HWMap::AACPort port )
{
    return (AACDriver*)FindPort( (uint32_t)port, _naacs, (void**)_pAAC );
}

ADCDriver* HAL::ADCPort( HWMap::ADCPort port )
{
    return (ADCDriver*)FindPort( (uint32_t)port, _nadcs, (void**)_pADC );
}

CANDriver* HAL::CANPort( HWMap::CANPort port )
{
    return (CANDriver*)FindPort( (uint32_t)port, _ncans, (void**)_pCAN );
}

CaptureDriver* HAL::CapturePort( HWMap::CapturePort port )
{
    return (CaptureDriver*)FindPort( (uint32_t)port, _nCaptures, (void**)_pCapture );
}

ConstantCurrentDriver* HAL::ConstantCurrentDevice( HWMap::ConstantCurrentDevice device )
{
    return (ConstantCurrentDriver*)FindPort( (uint32_t)device, _nConstantCurrents, (void**)_pConstantCurrents );
}

DACDriver* HAL::DACPort( HWMap::DACPort port )
{
    return (DACDriver*)FindPort( (uint32_t)port, _ndacs, (void**)_pDAC );
}

ExternalInterruptDriver* HAL::ExternalInterruptDevice( HWMap::ExternalInterruptDevice device )
{
    return (ExternalInterruptDriver*)FindPort( (uint32_t)device, _nexternalInterrupts, (void**)_pExternalInterrupts );
}

GPIODriver* HAL::GPIOPort( HWMap::GPIOPort port )
{
    return (GPIODriver*)FindPort( (uint32_t)port, _ngpios, (void**)_pGPIO );
}

GPSDriver* HAL::GPSPort( HWMap::GPSPort port )
{
    return (GPSDriver*)FindPort( (uint32_t)port, _ngpss, (void**)_pGPS );
}

I2CMasterDriver* HAL::I2CPort( HWMap::I2CPort port )
{
    return (I2CMasterDriver*)FindPort( (uint32_t)port, _ni2cs, (void**)_pI2C );
}

IMUDriver* HAL::IMUPort( HWMap::IMUPort port )
{
    return (IMUDriver*)FindPort( (uint32_t)port, _nimus, (void**)_pIMU );
}

NILDriver* HAL::NILPort( HWMap::NILPort port )
{
    return (NILDriver*)FindPort( (uint32_t)port, _nnils, (void**)_pNIL );
}

NVDriver* HAL::NVPort( HWMap::NVPort port )
{
    return (NVDriver*)FindPort( (uint32_t)port, _nnvs, (void**)_pNV );
}

PipeDriver* HAL::PipePort( HWMap::PipePort port )
{
    return (PipeDriver*)FindPort( (uint32_t)port, _npipes, (void**)_pPipe );
}

PotentiometerDriver* HAL::PotentiometerPort( HWMap::PotentiometerPort port )
{
    return (PotentiometerDriver*)FindPort( (uint32_t)port, _npotentiometers, (void**)_pPotentiometer );
}

PulseInDriver* HAL::PulseInPort( HWMap::PulseInPort port )
{
    return (PulseInDriver*)FindPort( (uint32_t)port, _npulseins, (void**)_pPulseIn );
}

PulseInDriver* HAL::PulseInPort( HWMap::PulseInChannel channel )
{
    return (PulseInDriver*)FindPort( PulseInGetDriverNum( channel ), _npulseins, (void**)_pPulseIn );
}

PulseOutDriver* HAL::PulseOutPort( HWMap::PulseOutPort port )
{
    return (PulseOutDriver*)FindPort( (uint32_t)port, _npulseouts, (void**)_pPulseOut );
}

PWMDriver* HAL::PWMPort( HWMap::PWMPort port )
{
    return (PWMDriver*)FindPort( (uint32_t)port, _npwms, (void**)_pPWM );
}

RingDriver* HAL::RingPort( HWMap::RingPort port )
{
    return (RingDriver*)FindPort( (uint32_t)port, _nRings, (void**)_pRing );
}

SPIMasterDriver* HAL::SPIPort( HWMap::SPIPort port )
{
    return (SPIMasterDriver*)FindPort( (uint32_t)port, _nspis, (void**)_pSPI );
}

USARTDriver* HAL::USARTPort( HWMap::USARTPort port )
{
    return (USARTDriver*)FindPort( (uint32_t)port, _nusarts, (void**)_pUSART );
}

VRUDriver* HAL::VRUPort( HWMap::VRUPort port )
{
    return (VRUDriver*)FindPort( (uint32_t)port, _nvrus, (void**)_pVRU );
}
GraphicsDriver* HAL::GraphicPort( HWMap::GraphicPort port )
{
    return (GraphicsDriver*)FindPort( (uint32_t)port, _ngraphics, (void**)_pGraphic );
}

SocketDriver* HAL::SocketPort( HWMap::SocketPort port )
{
    return (SocketDriver*)FindPort( (uint32_t)port, _nsockets, (void**)_pSocket );
}

EthernetDriver* HAL::EthernetPort( HWMap::EthernetPort port )
{
    return (EthernetDriver*)FindPort( (uint32_t)port, _nethernets, (void**)_pEthernet );
}

void* HAL::FindPort( uint32_t port, const uint32_t& nports, void** pports )
{
    if ( port < nports )
    {
        void* pport = pports[port];
        // PENDING: Temporarily comment out while we don't have Win32 drivers for some I2C and SPI devices
        // e.g. need AD7327ADCDriver to read some voltages, but Win32 doesn't have this yet
        //_DEBUG_ASSERT_(pport != nullptr);
        return pport;
    }
    _DEBUG_ASSERT_( false );
    return nullptr;
}

bool HAL::WriteMultiplePinsOnDriver( const Output* poutputs, uint32_t pinCount, uint32_t startIndex, bool senseAware,
                                        Collections::BitArray32& pending, uint32_t* ppinNumbers, bool* pstates )
{
    uint16_t driverNum = GPIOGetDriverNum( poutputs[startIndex].Pin );
    // Get the Driver for the first pending pin
    // Even if the pin or driver is invalid, continue so that we mark all the other invalid ones as handled.
    uint32_t groupedPinCount = 0;
    for ( uint32_t i = startIndex; i < pinCount; i++ )
    {
        // For the first loop around this will be the start pin, so will always be included
        HWMap::OutputPin pin = poutputs[i].Pin;
        if ( driverNum == GPIOGetDriverNum( pin ) )
        {
            ppinNumbers[groupedPinCount] = GPIOGetPinNum( pin );
            if ( senseAware && GPIOGetInverted( pin ) )
            {
                pstates[groupedPinCount] = !poutputs[i].Active;
            }
            else
            {
                pstates[groupedPinCount] = poutputs[i].Active;
            }
            pending.Set( i, false );
            groupedPinCount++;
        }
        else
        {
            // Ignore! It will become the first pending one in a later call...
        }
    }
    // Now check for validity at the last minute...
    if ( ( driverNum < _ngpios ) && ( _pGPIO[driverNum] != nullptr ) )
    {
        return _pGPIO[driverNum]->WriteMultiple( ppinNumbers, pstates, groupedPinCount );
    }
    return false;
}

bool HAL::ReadMultipleADCsOnDriver( uint16_t driverNum, const uint16_t* pchannelNums, int32_t* preadings, uint32_t count )
{
    if ( ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        return _pADC[driverNum]->ReadMultiple( pchannelNums, preadings, count );
    }
    return false;
}


// ===== Find Diagnostics Interface =====

const ADCChannelDiagnostics& HAL::ADCChannelDiagnostics( HWMap::ADCChannel channel )
{
    // NOTE: FQN as needs disambiguating from the function name
    const HamJet::Drivers::ADCChannelDiagnostics* pdiagnostics = nullptr;
    uint16_t driverNum = ADCGetDriverNum( channel );
    if ( ( channel < HWMap::ChannelNone ) && ( driverNum < _nadcs ) && ( _pADC[driverNum] != nullptr ) )
    {
        pdiagnostics = _pADC[driverNum]->ChannelDiagnostics( ADCGetChannelNum( channel ) );
    }
    if ( pdiagnostics == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return DefaultADCChannelDiagnostics;
    }
    return *pdiagnostics;
}

const ADCDriverDiagnostics& HAL::ADCPortDiagnostics( HWMap::ADCPort port )
{
    ADCDriver* pdriver = ADCPort( port );
    if ( pdriver == nullptr )
    {
        return DefaultADCDriverDiagnostics;
    }
    return *pdriver;
}

const CANDriverDiagnostics& HAL::CANPortDiagnostics( HWMap::CANPort port )
{
    CANDriver* pdriver = CANPort( port );
    if ( pdriver == nullptr )
    {
        return DefaultCANDriverDiagnostics;
    }
    return *pdriver;
}

const RingDriverDiagnostics& HAL::RingPortDiagnostics( HWMap::RingPort port )
{
    RingDriver* pdriver = RingPort( port );
    if ( pdriver == nullptr )
    {
        return DefaultRingDriverDiagnostics;
    }
    return *pdriver;
}

const NILDriverDiagnostics& HAL::NILPortDiagnostics( HWMap::NILPort port )
{
    NILDriver* pdriver = NILPort( port );
    if ( pdriver == nullptr )
    {
        return DefaultNILDriverDiagnostics;
    }
    return *pdriver;
}

const USARTDriverDiagnostics& HAL::USARTPortDiagnostics( HWMap::USARTPort port )
{
    USARTDriver* pdriver = USARTPort( port );
    if ( pdriver == nullptr )
    {
        return DefaultUSARTDriverDiagnostics;
    }
    return *pdriver;
}

const EthernetDriverDiagnostics& HAL::EthernetPortDiagnostics( HWMap::EthernetPort port )
{
    EthernetDriver* pdriver = EthernetPort( port );
    if ( pdriver == nullptr )
    {
        return DefaultEthernetDriverDiagnostics;
    }
    return *pdriver;
}
