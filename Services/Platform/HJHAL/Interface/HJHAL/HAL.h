/// Hardware Abstraction Layer interface.
/// Manages hardware initialisation and provides a generic interface to the instantiated uP-specific hardware Drivers.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Collections/BitArray.h"

#include "HJHAL/uPDriver.h"
#include "HJHAL/AACDriver.h"
#include "HJHAL/ADCDriver.h"
#include "HJHAL/VRUDriver.h"
#include "HJHAL/CANDriver.h"
#include "HJHAL/RingDriver.h"
#include "HJHAL/CaptureDriver.h"
#include "HJHAL/ConstantCurrentDriver.h"
#include "HJHAL/DACDriver.h"
#include "HJHAL/ExternalInterruptDriver.h"
#include "HJHAL/GPIODriver.h"
#include "HJHAL/GPSDriver.h"
#include "HJHAL/I2CMasterDriver.h"
#include "HJHAL/IMUDriver.h"
#include "HJHAL/NILDriver.h"
#include "HJHAL/NVDriver.h"
#include "HJHAL/PipeDriver.h"
#include "HJHAL/PotentiometerDriver.h"
#include "HJHAL/PulseInDriver.h"
#include "HJHAL/PulseOutDriver.h"
#include "HJHAL/PWMDriver.h"
#include "HJHAL/RTCDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/USARTDriver.h"
#include "HJHAL/GraphicsDriver.h"
#include "HJHAL/SocketDriver.h"
#include "HJHAL/EthernetDriver.h"

#include "HJHAL/ADCChannelDiagnostics.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet::Drivers
{
    /// Forward-declarations of enums used by the HAL
    namespace HWMap
    {
        enum InputPin : uint32_t;
        enum OutputPin : uint32_t;
        enum AACChannel : uint32_t;
        enum ADCChannel : uint32_t;
        enum CaptureChannel : uint32_t;
        enum ConstantCurrentChannel : uint32_t;
        enum DACChannel : uint32_t;
        enum ExternalInterruptChannel : uint32_t;
        enum PotentiometerChannel : uint32_t;
        enum PWMChannel : uint32_t;
        enum PulseInChannel : uint32_t;

        static const uint32_t ChannelNone = 0xFFFFFFFF;

        enum I2CAddress : uint16_t;

        static const uint16_t AddressNone = 0xFFFF;

        enum class AACPort : uint32_t;
        enum class ADCPort : uint32_t;
        enum class VRUPort : uint32_t;
        enum class CANPort : uint32_t;
        enum class RingPort : uint32_t;
        enum class CapturePort : uint32_t;
        enum class ConstantCurrentDevice : uint32_t;
        enum class DACPort : uint32_t;
        enum class ExternalInterruptDevice : uint32_t;
        enum class GPIOPort : uint32_t;
        enum class GPSPort : uint32_t;
        enum class I2CPort : uint32_t;
        enum class IMUPort : uint32_t;
        enum class NILPort : uint32_t;
        enum class NVPort : uint32_t;
        enum class PipePort : uint32_t;
        enum class PotentiometerPort : uint32_t;
        enum class PulseInPort : uint32_t;
        enum class PulseOutPort : uint32_t;
        enum class PWMPort : uint32_t;
        enum class SPIPort : uint32_t;
        enum class USARTPort : uint32_t;
        enum class GraphicPort : uint32_t;
        enum class SocketPort : uint32_t;
        enum class EthernetPort : uint32_t;

        static const uint32_t PortNone = UINT32_MAX;
    }

    /// The Hardware Abstraction Layer (HAL) class.
    /// Manages hardware initialisation and provides a generic interface to the
    /// instantiated uP-specific hardware Drivers.
    ///
    class HAL
    {
    public:
        /// Initialise the uP Hardware.
        /// This function must be provided by the Application consuming this
        /// library (and is usually generated auto-magically).
        static void Init( HamJet::RTE::Blocking::EventGroup* peventGroup );

        static bool ReadPin( HWMap::InputPin pin, bool& reading, bool senseAware = false );
        static bool WritePin( HWMap::OutputPin pin, bool active, bool senseAware = false );

        struct Output
        {
            Output() :
                Pin( HWMap::OutputPin{ HWMap::ChannelNone } ), Active( false )
            { }

            Output( HWMap::OutputPin pin, bool active ) :
                Pin( pin ), Active( active )
            { }

            HWMap::OutputPin Pin;
            bool Active;
        };

        // Note: This will handle all pins whether they are on the same driver, or not.
        // Of course, this will only be advantageous when they are on the same driver,
        // and the driver has an optimised implementation of WriteMultiple.
        // It would be simpler if it could be guaranteed that all pins are on the same driver,
        // but correctly dispatching multiple calls is easier than verifying that constraint...
        // In any case this may still be useful short-hand for writing a set of pins.
        //
        // Note that this version allows the count to be flexible, even as the maximum size is fixed.
        static constexpr uint32_t MaximumWriteMultiplePinCapacity = 32;
        template<uint32_t Capacity>
        static bool WriteMultiplePins( const Output* poutputs, uint32_t count, bool senseAware )
        {
            static_assert( Capacity <= MaximumWriteMultiplePinCapacity, "Can only support up to 32 pins" );
            // If count is greater than capacity, any Outputs after Capacity will be ignored.
            _DEBUG_ASSERT_( count <= Capacity );
            bool success = true;
            HamJet::RTE::Collections::BitArray32 pending;
            // Only the actual count, not the Capacity. We cannot attempt to Write ChannelNone (it will never succeed, so will block forever).
            pending.SetFirst( count, true );

            // WriteMultiplePinsOnDriver will greedily call WriteMultiple on each group of Output pins belonging to the same driver,
            // and update the set of pending pins for us based on what it can do.
            // All we have to do is tell it where to start each time.
            for ( uint32_t i = 0; i != HamJet::RTE::Collections::BitArray32::NotFound; i = pending.NextOneBit( i ) )
            {
                uint32_t pinNumbers[Capacity]{};
                bool states[Capacity]{};
                if ( !WriteMultiplePinsOnDriver( poutputs, count, i, senseAware,
                                                 pending, pinNumbers, states ) )
                {
                    success = false;
                }
            }
            return success;
        }

        /// If you have a compile time known, fixed capacity, that is always full, this function can be called more simply.
        ///
        template<uint32_t Capacity>
        static bool WriteMultiplePins( const Output( &outputs )[Capacity], bool senseAware )
        {
            return WriteMultiplePins<Capacity>( outputs, Capacity, senseAware );
        }

        static bool TogglePin( HWMap::OutputPin pin );

        static bool EnableAAC( HWMap::AACChannel channel, bool enable );
        static bool ConfigureAACOutput( HWMap::AACChannel channel, HamJet::Types::HJTypes::Voltage& maxVoltage,
                                                                   bool isBipolar = false );
        static bool ConfigureAACOutput( HWMap::AACChannel channel, HamJet::Types::HJTypes::CurrentUltraLow& minCurrent,
                                                                   HamJet::Types::HJTypes::CurrentUltraLow& maxCurrent );
        static void FlushAllAACs();
        static HamJet::Types::HJTypes::Voltage AACMaximumVoltage( HWMap::AACChannel channel );
        static HamJet::Types::HJTypes::CurrentUltraLow AACMaximumCurrent( HWMap::AACChannel channel );

        static bool Reinitialise( HWMap::ADCChannel channel );
        static bool ReadADC( HWMap::ADCChannel channel, int32_t& reading );
        static bool ReadADC( HWMap::ADCChannel channel, HamJet::Types::HJTypes::VoltageBipolarLong& reading );

        template<uint32_t Capacity>
        static bool ReadMultipleADCs( const HWMap::ADCChannel( &channels )[Capacity], int32_t( &readings )[Capacity] )
        {
            if ( ( Capacity <= 0 ) || ( channels[0] == HWMap::ChannelNone ) )
            {
                return false;
            }

            /// NOTE! This only supports multiple channels read from the same ADC device!
            /// It will try to read all given channels from the same device.
            /// Implement yourself if you want to read from multiple devices.
            uint16_t driverNum = ADCGetDriverNum( channels[0] );
            uint16_t channelNums[Capacity];
            for ( uint32_t i = 0; i < Capacity; i++ )
            {
                channelNums[i] = ADCGetChannelNum( channels[i] );
                _DEBUG_ASSERT_INFO_( driverNum == ADCGetDriverNum( channels[i] ),
                                     "ReadMultipleADCs: Not all channels are from the same ADC device!" );
            }
            return ReadMultipleADCsOnDriver( ADCGetDriverNum( channels[0] ), channelNums, readings, Capacity );
        }

        static bool ReadADCBurst( HWMap::ADCChannel channel, int32_t* preadings, uint16_t count );
        static bool ReadADCAsync( HWMap::ADCChannel channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback );
        static int32_t DenormaliseADCReading( HWMap::ADCChannel channel, int32_t reading );
        static uint16_t GetADCFSD( HWMap::ADCChannel channel );
        static uint8_t GetADCSignBitPosition( HWMap::ADCChannel channel );
        static HamJet::Types::HJTypes::Voltage ADCMaximumVoltage( HWMap::ADCChannel channel );
        static bool ConfigureADCInput( HWMap::ADCChannel channel, HamJet::Types::HJTypes::Voltage maxVoltage,
                                       bool isBipolar = false );
        static HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( HWMap::ADCChannel channel );

        static uint_fast8_t ReadCapture( HWMap::CaptureChannel channel, uint16_t* presults, uint_fast8_t count );
        static uint32_t GetCaptureReceived( HWMap::CaptureChannel channel );

        static bool SetConstantCurrent( HWMap::ConstantCurrentChannel channel, uint16_t milliAmps );
        static void SetConstantCurrentDitherEnabled( HWMap::ConstantCurrentChannel channel, bool enable );
        static void SetConstantCurrentDitherAmplitude( HWMap::ConstantCurrentChannel channel, uint16_t peakToPeakMilliAmps );
        static bool GetConstantCurrentDriverProperty( HWMap::ConstantCurrentChannel channel, ConstantCurrentDriver::ChannelProperty property,
                                                                                             uint16_t& out );
        static bool ConfigureConstantCurrent( HWMap::ConstantCurrentChannel channel, ConstantCurrentDriver::ChannelConfig* pconfig );

        static void SetDAC( HWMap::DACChannel channel, uint16_t value );

        static bool SetPWMFrequency( HWMap::PWMChannel channel, uint32_t hertz );
        static bool SetPWMDutyCycle( HWMap::PWMChannel channel, uint16_t dutyCycle );
        static bool ReadPWMFrequency( HWMap::PWMChannel channel, uint32_t& hertz );
        static bool ReadPWMDutyCycle( HWMap::PWMChannel channel, uint16_t& dutyCycle );
        static bool EnablePWM( HWMap::PWMChannel channel, bool enable );
        static bool FlushAllPWMs();
        static uint32_t PWMMaximumFrequency( HWMap::PWMChannel channel );

        static bool ReadPulseInFrequency( HWMap::PulseInChannel channel, uint32_t& hertz );
        static bool ReadPulseInDutyCycle( HWMap::PulseInChannel channel, uint16_t& dutyCycle );

        static bool SetPulseOutFrequency( HWMap::PulseOutPort port, int32_t milliHertz );
        static bool SetPulseOutSequence( HWMap::PulseOutPort port, const uint16_t* psequence, uint_fast8_t seqLength );

        static bool ArmExternalInterrupt( HWMap::ExternalInterruptChannel channel, ExternalInterruptDriver::ExternalInterruptFunctor& callback );
        static bool DisarmExternalInterrupt( HWMap::ExternalInterruptChannel channel );

        static bool SetPotentiometer( HWMap::PotentiometerChannel channel, uint16_t value );
        static bool CommitPotentiometer( HWMap::PotentiometerChannel channel, uint16_t value );

        static bool Time( HamJet::Types::HJTypes::UnixTime& currentTime, HamJet::Types::HJTypes::CentiSeconds& currentCentiSeconds );
        static bool SetTime( HamJet::Types::HJTypes::UnixTime currentTime, HamJet::Types::HJTypes::CentiSeconds  currentCentiSeconds );
        static bool TimeIsValid();

        static void FeedWatchdog();
        static void Reset( HamJet::Types::HJTypes::ResetType type );
        static uint32_t GetDeviceGUID();
        // Update the uP's ADC Vref - allows calibration after construction (HAL is initialised *WELL* before AVX3Calibration/Population)
        static void SetInternalADCVref( HamJet::Types::HJTypes::Voltage referenceV );

        static bool StartedFromWarmReset();

        /// Configures the Boot-Loader to set the state of the given pin on a warm reset.
        /// Repeated instructions to set the same pin will over-write the existing one.
        /// The instruction will be lost on a cold reset.
        ///
        static void WritePinOnWarmReset( HWMap::OutputPin pin, bool active, bool senseAware = false );
        /// Check whether the Boot-Loader has been configured to set the state of the given pin on a warm reset.
        /// Returns 'true' if the instruction has been set, 'false' otherwise.
        ///
        static bool CheckWritePinOnWarmReset( HWMap::OutputPin pin, bool& active, bool senseAware = false );


        static HamJet::Drivers::AACDriver* AACPort( HWMap::AACPort port );
        static HamJet::Drivers::ADCDriver* ADCPort( HWMap::ADCPort port );
        static HamJet::Drivers::CANDriver* CANPort( HWMap::CANPort port );
        static HamJet::Drivers::CaptureDriver* CapturePort( HWMap::CapturePort port );
        static HamJet::Drivers::ConstantCurrentDriver* ConstantCurrentDevice( HWMap::ConstantCurrentDevice device );
        static HamJet::Drivers::DACDriver* DACPort( HWMap::DACPort port );
        static HamJet::Drivers::ExternalInterruptDriver* ExternalInterruptDevice( HWMap::ExternalInterruptDevice device );
        static HamJet::Drivers::GPIODriver* GPIOPort( HWMap::GPIOPort port );
        static HamJet::Drivers::GPSDriver* GPSPort( HWMap::GPSPort port );
        static HamJet::Drivers::I2CMasterDriver* I2CPort( HWMap::I2CPort port );
        static HamJet::Drivers::IMUDriver* IMUPort( HWMap::IMUPort port );
        static HamJet::Drivers::NILDriver* NILPort( HWMap::NILPort port );
        static HamJet::Drivers::NVDriver* NVPort( HWMap::NVPort port );
        static HamJet::Drivers::PipeDriver* PipePort( HWMap::PipePort port );
        static HamJet::Drivers::PotentiometerDriver* PotentiometerPort( HWMap::PotentiometerPort port );
        static HamJet::Drivers::PulseInDriver* PulseInPort( HWMap::PulseInPort port );
        static HamJet::Drivers::PulseInDriver* PulseInPort( HWMap::PulseInChannel channel );
        static HamJet::Drivers::PulseOutDriver* PulseOutPort( HWMap::PulseOutPort port );
        static HamJet::Drivers::PWMDriver* PWMPort( HWMap::PWMPort port );
        // Note that a CAN RingPort is also a CANPort, but the Ring interface only gives Diagnostics
        static HamJet::Drivers::RingDriver* RingPort( HWMap::RingPort port );
        static HamJet::Drivers::SPIMasterDriver* SPIPort( HWMap::SPIPort port );
        static HamJet::Drivers::USARTDriver* USARTPort( HWMap::USARTPort port );
        static HamJet::Drivers::VRUDriver* VRUPort( HWMap::VRUPort port );
        static HamJet::Drivers::GraphicsDriver* GraphicPort( HWMap::GraphicPort port );
        static HamJet::Drivers::SocketDriver* SocketPort( HWMap::SocketPort port );
        static HamJet::Drivers::EthernetDriver* EthernetPort( HWMap::EthernetPort port );

        // Diagnostics Interfaces
        static const HamJet::Drivers::ADCDriverDiagnostics& ADCPortDiagnostics( HWMap::ADCPort port );
        static const HamJet::Drivers::ADCChannelDiagnostics& ADCChannelDiagnostics( HWMap::ADCChannel channel );
        static const HamJet::Drivers::CANDriverDiagnostics& CANPortDiagnostics( HWMap::CANPort port );
        static const HamJet::Drivers::RingDriverDiagnostics& RingPortDiagnostics( HWMap::RingPort port );
        static const HamJet::Drivers::NILDriverDiagnostics& NILPortDiagnostics( HWMap::NILPort port );
        static const HamJet::Drivers::USARTDriverDiagnostics& USARTPortDiagnostics( HWMap::USARTPort port );
        static const HamJet::Drivers::EthernetDriverDiagnostics& EthernetPortDiagnostics( HWMap::EthernetPort port );

    private:

        static void* FindPort( uint32_t port, const uint32_t& nports, void** pports );

        /// Given: A slice of an array of Outputs, defined by a pointer to the start of the array,
        ///        the total count, and the index from which to start,
        ///        whether to treat these writes as sense aware or not,
        ///        A reference to a BitArray to set false once a pin has been handled, indexed from the start of ppins/pactive.
        ///        Some working memory to satisfy the GPIODriver::WriteMultiple interface (guaranteed to be sufficiently sized)
        ///
        /// Calls WriteMultiple for the driver corresponding to the pin at startIndex, as well as all the other pins that belong to the same driver.
        ///
        static bool WriteMultiplePinsOnDriver( const Output* poutputs, uint32_t pinCount, uint32_t startIndex, bool senseAware,
                                               HamJet::RTE::Collections::BitArray32& pending, uint32_t* ppinNumbers, bool* pstates );

        static bool ReadMultipleADCsOnDriver( uint16_t driverNum, const uint16_t* pchannelNums, int32_t* preadings, uint32_t count );

        static uint16_t GPIOGetDriverNum( HWMap::OutputPin pin )
        {
            return (uint16_t)( ( pin & 0x7FFF0000 ) >> 16 );
        }

        static uint16_t GPIOGetDriverNum( HWMap::InputPin pin )
        {
            return (uint16_t)( ( pin & 0x7FFF0000 ) >> 16 );
        }

        static bool GPIOGetInverted( HWMap::OutputPin pin )
        {
            return ( ( pin & 0x80000000 ) != 0 );
        }

        static bool GPIOGetInverted( HWMap::InputPin pin )
        {
            return ( ( pin & 0x80000000 ) != 0 );
        }

        static uint16_t GPIOGetPinNum( HWMap::OutputPin pin )
        {
            return (uint16_t)( pin & 0xFFFF );
        }

        static uint16_t GPIOGetPinNum( HWMap::InputPin pin )
        {
            return (uint16_t)( pin & 0xFFFF );
        }

        static uint16_t AACGetDriverNum( HWMap::AACChannel channel )
        {
            return (uint16_t)( ( channel & 0x7FFF0000 ) >> 16 );
        }

        static uint16_t AACGetChannelNum( HWMap::AACChannel channel )
        {
            return (uint16_t)( channel & 0xFFFF );
        }

        static uint16_t ADCGetDriverNum( HWMap::ADCChannel channel )
        {
            return (uint16_t)( ( channel & 0x7FFF0000 ) >> 16 );
        }

        static uint16_t ADCGetChannelNum( HWMap::ADCChannel channel )
        {
            return (uint16_t)( channel & 0xFFFF );
        }

        static uint16_t CaptureGetDriverNum( HWMap::CaptureChannel channel )
        {
            return (uint_fast8_t)( ( channel & 0x7FFF00000 ) >> 16 );
        }
        static uint16_t CaptureGetChannelNum( HWMap::CaptureChannel channel )
        {
            return (uint_fast8_t)( channel & 0x0000FFFF );
        }

        static uint16_t ConstantCurrentGetDriverNum( HWMap::ConstantCurrentChannel channel )
        {
            return (uint16_t)( ( channel & 0x7FFF0000 ) >> 16 );
        }

        static uint16_t ConstantCurrentGetChannelNum( HWMap::ConstantCurrentChannel channel )
        {
            return (uint16_t)( channel & 0xFFFF );
        }

        static uint16_t DACGetDriverNum( HWMap::DACChannel channel )
        {
            return (uint16_t)( ( channel & 0x7FFF0000 ) >> 16 );
        }

        static uint16_t DACGetChannelNum( HWMap::DACChannel channel )
        {
            return (uint16_t)( channel & 0xFFFF );
        }

        static uint16_t PotentiometerGetDriverNum( HWMap::PotentiometerChannel channel )
        {
            return (uint16_t)( ( channel & 0x7FFF0000 ) >> 16 );
        }

        static uint16_t PotentiometerGetChannelNum( HWMap::PotentiometerChannel channel )
        {
            return (uint16_t)( channel & 0xFFFF );
        }

        static uint16_t PWMGetDriverNum( HWMap::PWMChannel channel )
        {
            return (uint16_t)( ( channel & 0x7FFF0000 ) >> 16 );
        }

        static uint16_t PWMGetChannelNum( HWMap::PWMChannel channel )
        {
            return (uint16_t)( channel & 0xFFFF );
        }

        static uint16_t PulseInGetDriverNum( HWMap::PulseInChannel channel )
        {
            return (uint16_t)( ( channel & 0x7FFF0000 ) >> 16 );
        }

        static uint16_t PulseInGetChannelNum( HWMap::PulseInChannel channel )
        {
            return (uint16_t)( channel & 0xFFFF );
        }

        static uint32_t ExternalInterruptGetDriverNum( HWMap::ExternalInterruptChannel channel )
        {
            return ( channel & 0xFFFF0000 ) >> 16;
        }

        static uint32_t ExternalInterruptGetChannelNum( HWMap::ExternalInterruptChannel channel )
        {
            return (uint32_t)( channel & 0xFFFF );
        }

        // Private pointers & counts for use in local public functions
        // Definition of these items is usually generated auto-magically
        static HamJet::Drivers::uPDriver* _puPBase;

        static HamJet::Drivers::RTCDriver* _prtc;

        static const uint32_t _naacs;
        static HamJet::Drivers::AACDriver* _pAAC[];
        static const uint32_t _nadcs;
        static HamJet::Drivers::ADCDriver* _pADC[];
        static const uint32_t _ncans;
        static HamJet::Drivers::CANDriver* _pCAN[];
        static const uint32_t _nCaptures;
        static HamJet::Drivers::CaptureDriver* _pCapture[];
        static const uint32_t _nConstantCurrents;
        static HamJet::Drivers::ConstantCurrentDriver* _pConstantCurrents[];
        static const uint32_t _ndacs;
        static HamJet::Drivers::DACDriver* _pDAC[];
        static const uint32_t _nexternalInterrupts;
        static HamJet::Drivers::ExternalInterruptDriver* _pExternalInterrupts[];
        static const uint32_t _ngpios;
        static HamJet::Drivers::GPIODriver* _pGPIO[];
        /// This maps GPIODriver indexes (i.e. GPIOPort enums) to 'Standard' GPIO Port Indexes.
        /// The 'Standard' GPIO Port index is the numeric location of the letter of the port - E.g. A:0, B:1, F:5, etc.
        /// The value will be UINT8_MAX for an unsupported port (one not in the particular HAL).
        /// Used for communicating with the Boot-Loader as it has a stripped down HAL without the nice GPIOPort enum
        static const uint8_t _StandardGPIOPortIndex[];
        static const uint32_t _ngpss;
        static HamJet::Drivers::GPSDriver* _pGPS[];
        static const uint32_t _ni2cs;
        static HamJet::Drivers::I2CMasterDriver* _pI2C[];
        static const uint32_t _nimus;
        static HamJet::Drivers::IMUDriver* _pIMU[];
        static const uint32_t _nnils;
        static HamJet::Drivers::NILDriver* _pNIL[];
        static const uint32_t _nnvs;
        static HamJet::Drivers::NVDriver* _pNV[];
        static const uint32_t _npipes;
        static HamJet::Drivers::PipeDriver* _pPipe[];
        static const uint32_t _npotentiometers;
        static HamJet::Drivers::PotentiometerDriver* _pPotentiometer[];
        static const uint32_t _npulseins;
        static HamJet::Drivers::PulseInDriver* _pPulseIn[];
        static const uint32_t _npulseouts;
        static HamJet::Drivers::PulseOutDriver* _pPulseOut[];
        static const uint32_t _npwms;
        static HamJet::Drivers::PWMDriver* _pPWM[];
        static const uint32_t _nRings;
        static HamJet::Drivers::RingDriver* _pRing[];
        static const uint32_t _nspis;
        static HamJet::Drivers::SPIMasterDriver* _pSPI[];
        static const uint32_t _nusarts;
        static HamJet::Drivers::USARTDriver* _pUSART[];
        static const uint32_t _nvrus;
        static HamJet::Drivers::VRUDriver* _pVRU[];
        static const uint32_t _ngraphics;
        static HamJet::Drivers::GraphicsDriver* _pGraphic[];
        static const uint32_t _nsockets;
        static HamJet::Drivers::SocketDriver* _pSocket[];
        static const uint32_t _nethernets;
        static HamJet::Drivers::EthernetDriver* _pEthernet[];
    };

}
// namespace HamJet::Drivers
