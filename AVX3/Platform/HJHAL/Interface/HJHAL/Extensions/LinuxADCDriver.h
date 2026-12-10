/// Linux implementation of ADC Driver.
///

#pragma once

// Includes
#include "HJHAL/ADCDriver.h"
#include "LinuxADCDataHandler.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Diagnostics;
// Types

namespace HamJet::Drivers
{
    /// Linux implementation of ADC Driver.
    ///
    class LinuxADCDriver : public ADCDriver
    {
    public:
        LinuxADCDriver( uint16_t port, ILinuxADCDataHandler& dataHandler,
                        HamJet::Types::HJTypes::Voltage fullScaleVoltage = HamJet::Types::HJTypes::Voltage::NotFitted ) :
            _port( port ), _dataHandler( dataHandler ),
            // Preserve "Not Fitted" value if used
            _FullScaleVoltage( HamJet::Data::Utilities::Convert::TypeToWithSpecialValues<HamJet::Types::HJTypes::VoltageBipolarLong>( fullScaleVoltage ) )
        {
            //Trace::WriteLine("%s", "LinuxADCDriver.h - constructor");
            _status = ErrorOK;
        }

        /// @see    ADCDriver::Reinitialise() for additional details
        ///
        bool Reinitialise() override;

        /// Take a singular reading from a single channel with the ADC Device.
        /// All ADCDrivers readings are normalised to be 16-bit (FSD = 0xFFFF).
        ///
        /// @see ADCDriver::Read()
        bool Read( uint16_t channel, int32_t& reading ) override;

        /// Take multiple singular readings from a single ADC channel with the ADC Device.
        /// All ADCDrivers readings are normalised to be 16-bit (FSD = 0xFFFF).
        ///
        /// @see ADCDriver::Read()
        bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) override;

        /// Take multiple readings from multiple ADC channels with the ADC Device.
        /// All ADCDrivers readings are normalised to be 16-bit (FSD = 0xFFFF).
        ///
        /// @see ADCDriver::ReadMultiple()
        bool ReadMultiple( const uint16_t* pchannels, int32_t* preadings, uint32_t count ) override;

        /// Fakes the implementation of an asynchronous read.
        /// This will call the blocking method and execute the callback once finished.
        /// The asynchronous aspect isn't needed in Linux.
        ///
        bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) override;


        /// Report the maximum Voltage reading capability of the ADC Device.
        ///
        /// @see    ADCDriver::MaximumVoltage()
        HamJet::Types::HJTypes::Voltage MaximumVoltage() const override
        {
            return  HamJet::Data::Utilities::Convert::TypeTo<HamJet::Types::HJTypes::Voltage>( _FullScaleVoltage );
        }

        /// Report the full-scale voltage of a specified channel.
        /// Same for ALL channels in this driver.
        ///
        /// @see ADCDriver::FullScaleVoltage()
        HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const override
        {
            return channel < _ChannelCapacity ? _FullScaleVoltage
                                              : HamJet::Types::HJTypes::VoltageBipolarLong::Error;
        }


        /// Get the FSD value of this type of ADC. Used for scaling different ADC resolutions to the resolution used by the application.
        /// E.g A 12-bit ADC has FSD of 0x0FFF.
        ///
        /// @see ADCDriver::FSD()
        /// TODO: Find out from the pipe driver somehow:
        /// For now: Just use the BaseFSD such that the emulator value will be taken as literal
        ///
        uint16_t FSD() const override { return BaseFSD; }

        /// @see ADCDriverDiagnostics::ChannelDiagnostics()
        ///
        const ADCChannelDiagnostics* ChannelDiagnostics( uint16_t channel ) const override;

    protected:
        uint16_t _port;
        ILinuxADCDataHandler& _dataHandler;
        // Store this as the 32-bit VoltageBipolarLong as we expect FullScaleVoltage() to get called a LOT more than MaximumVoltage()...
        const HamJet::Types::HJTypes::VoltageBipolarLong _FullScaleVoltage;

        // PENDING - How big to make this array? The embedded drivers all know their ChannelCount
        // but this isn't the case for Linux. The STM32F4xx and STM32F3xx ADCs have a maximum of
        // 19 channels per port.
        static const uint_fast16_t _ChannelCapacity = 20;
        ADCChannelDiagnostics _channelDiagnostics[_ChannelCapacity];

        /// @see ADCDriverDiagnostics::SetChannelDiagnostics
        ///
        void SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status ) override;

        /// Read data as an ADC value from the Data Handler.
        /// This is 'virtual' to allow for custom data handling (such as for the PGA116 ADC).
        ///
        virtual bool ReadData( uint16_t port, uint16_t channel, uint16_t& reading )
        {
            return _dataHandler.Read( _port, channel, reading );
        }

    };

}
// namespace HamJet::Drivers
