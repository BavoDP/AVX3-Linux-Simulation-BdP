/// Base class definition for ADC Driver.
///
/// This provides an interface to both 'Blocking' and 'Non-blocking' (interrupt or DMA-driven) operations.
/// Some drivers may not implement all of the functions (some may only implement the 'Blocking' operations).
///

#pragma once

// Includes
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "ADCDriverDiagnostics.h"


// Types

namespace HamJet::Drivers
{
    /// Generic ADC driver interface. The actual implementation is made available elsewhere.
    ///
    class ADCDriver : public ADCDriverDiagnostics
    {
    public:
        /// Initialises all of the counters on this driver
        ///
        ADCDriver() :
            _status( ErrorNotInitialised )
        { }

        /// Reinitialise the ADC Device.
        /// Reinitialise the device in situations where it has stopped working or has failed to fully initialise.
        /// NOTE: This is mainly here due to the ISL28023 not always fully initialising.
        ///
        /// @return             'true' on a successful reinitialisation, 'false' on error
        ///
        virtual bool Reinitialise() = 0;

        /// Take a singular reading from a single channel with the ADC Device.
        /// All ADCDrivers readings are normalised to 16-bit (FSD = 0xFFFF).
        ///
        /// @param  channel     ADC Channel number (0 = AIN0, 7 = AIN7, etc).
        /// @param  reading     On exit, holds value read as 16-bit normalised to FSD inside a 32-bit signed integer
        ///                     or device-specific Error Code on error.
        ///                     Note that for signed channels the FSD is not per pole, and is instead the range, such that +100% is FSD/2
        ///                     For example:
        ///                     Unsigned: 100% = 0x0000FFFF (+65535), 0% = 0x00000000
        ///                     Signed:   100% = 0x00007FFF (+32767), 0% = 0x00000000, -100% = 0xFFFF8000 (-32768)
        ///
        /// @return             'true' on success, 'false' on error
        ///
        virtual bool Read( uint16_t channel, int32_t& reading ) = 0;

        /// Take multiple singular readings from a single ADC channel with the ADC Device.
        /// All ADCDrivers readings are normalised to be 16-bit (FSD = 0xFFFF).
        ///
        /// @param  channel     ADC Channel number (0 = AIN0, 7 = AIN7, etc).
        /// @param  preadings   Pointer to storage for values read. Must have at least 'count' elements.
        /// @param  count       Number of readings to take.
        ///
        /// @return             'true' on success, 'false' on error
        ///
        virtual bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) = 0;

        /// Take multiple readings from multiple channels with the ADC Device.
        ///
        /// NOTE: This only supports multiple channels read from the same ADC device!
        /// It will try to read all given channels from the same device.
        /// Implement yourself if you want to read from multiple devices.
        ///
        /// All ADCDrivers readings are normalised to 16-bit (FSD = 0xFFFF).
        ///
        /// @param  pchannels   ADC Channel numbers (0 = AIN0, 7 = AIN7, etc).
        /// @param  preadings   On exit, holds values read as 16-bit normalised to FSD inside a 32-bit signed integer
        ///                     or device-specific Error Code on error.
        ///                     Note that for signed channels the FSD is not per pole, and is instead the range, such that +100% is FSD/2
        ///                     For example:
        ///                     Unsigned: 100% = 0x0000FFFF (+65535), 0% = 0x00000000
        ///                     Signed:   100% = 0x00007FFF (+32767), 0% = 0x00000000, -100% = 0xFFFF8000 (-32768)
        /// @param count        Number of channels to read.
        ///
        /// @return             'true' on success on ALL channels read, 'false' on error
        ///
        virtual bool ReadMultiple( const uint16_t* pchannels, int32_t* preadings, uint32_t count )
        {
            return false;
        }

        /// Start an asynchronous read from a single channel with the ADC Device.
        ///
        /// @param channel      ADC Channel number (0 = AIN0, 7 = AIN7, etc).
        /// @param callback     A function to call on completion of a read which takes a boolean and int32_t as parameters.
        ///                     The boolean indicates whether the read was successful or not and the int32_t is the reading.
        ///
        /// @return             'true' on a successful start of an asynchronous read, 'false' on error
        ///
        virtual bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) = 0;

        /// Take a singular reading from a single channel with the ADC Device and supply it as a (bipolar) Voltage.
        /// Some ADCs can do this natively, others require to be initialised with their Reference V. Some do
        /// not support it at all (such as Melexis Hall-effect rotation sensors).
        ///
        /// NOTE: I really wanted this to be another overload of Read() - but there are problems having overloads of pure
        /// virtual functions that are not themselves pure virtual. The compiler gets very confused...
        ///
        /// @param  channel     ADC Channel number (0 = AIN0, 7 = AIN7, etc).
        /// @param  reading     On exit, holds value read as a (bipolar) Voltage, or 'Error' on error.
        ///
        /// @return             'true' on success, 'false' on error
        ///
        bool ReadVoltage( uint16_t channel, HamJet::Types::HJTypes::VoltageBipolarLong& reading );


        /// Configure the input range of the specified channel of the ADC to accommodate the desired Maximum Voltage in a unipolar mode.
        ///
        /// This is the desired pattern instead of having a defaulted parameter in the virtual function (i.e. "bool isBipolar =false").
        ///
        /// @param  channel     ADC Channel to configure (0 = AIN0, 7 = AIN7, etc).
        /// @param  maxVoltage  Desired Maximum Voltage.
        ///
        /// @return             'true' if the requested range could be accommodated by the device, 'false' if not
        ///
        bool ConfigureInput( uint16_t channel, HamJet::Types::HJTypes::Voltage maxVoltage )
        {
            return ConfigureInput( channel, maxVoltage, false );
        }

        /// Configure the input range of the specified channel of the ADC to accommodate the desired Maximum Voltage.
        /// If voltage is invalid or the range cannot be achieved, returns 'false'.
        /// The channel is then disabled and cannot be enabled until a valid configuration has been applied.
        /// May not be supported by all devices.
        ///
        /// @param  channel     ADC Channel to configure (0 = AIN0, 7 = AIN7, etc).
        /// @param  maxVoltage  Desired Maximum Voltage.
        /// @param  isBipolar   True if the desired range is +/- maxVoltage - false otherwise
        ///
        /// @return             'true' if the requested range could be accommodated by the device, 'false' if not
        ///
        virtual bool ConfigureInput( uint16_t channel, HamJet::Types::HJTypes::Voltage maxVoltage, bool isBipolar )
        {
            return maxVoltage <= MaximumVoltage();
        }


        /// Report the maximum Voltage reading capability of the ADC Device.
        /// Default is "Not applicable to this device - it doesn't measure voltage".
        ///
        virtual HamJet::Types::HJTypes::Voltage MaximumVoltage() const
        {
            return HamJet::Types::HJTypes::Voltage::NotFitted;
        }

        /// Report the full-scale voltage of a specified channel. May be the same for ALL channels or may be channel-dependent.
        /// Corresponds to *BaseFSD* for the channel and is required to support `ReadVoltage()` function.
        /// Defaults to the Maximum Voltage. If that is "not supported" `ReadVoltage()` function will return 'Error'.
        ///
        /// @param  channel     ADC Channel number (0 = AIN0, 7 = AIN7, etc).
        ///
        virtual HamJet::Types::HJTypes::VoltageBipolarLong FullScaleVoltage( uint_fast16_t channel ) const
        {
            return HamJet::Data::Utilities::Convert::TypeTo<HamJet::Types::HJTypes::VoltageBipolarLong>( MaximumVoltage() );
        }

        /// Returns the denormalised ADC value in signed 32-bit form.
        /// If unsigned, max is uint16_t. If signed, max is int16_t.
        /// to represent both, this needs to return int32_t.
        ///
        virtual int32_t DenormaliseADCReading( uint16_t channel, int32_t reading ) const;

        /// Force the implementation of a FSD() function.
        /// NOTE that unlike the Base FSD this is the ACTUAL FSD of the device, so for a bipolar 13-bit ADC (12-bit + sign) this
        /// would return 0xFFF.
        ///
        /// And Yes, this looks weird, but it is legal - it is known as a "pure virtual overrider".
        /// This allows us to avoid making ADCDriverDiagnostics abstract (and therefore we can instantiate a default), while
        /// still forcing individual ADCDrivers to implement FSD().
        ///
        /// @see ADCDriverDiagnostics::FSD()
        ///
        uint16_t FSD() const override = 0;

        /// @see ADCDriverDiagnostics::Status()
        ///
        ErrorNo Status() const override { return _status; }

        /// Base FSD of all ADC Drivers. All readings are normalised to this.
        ///
        /// Note that for signed ADCs the Base FSD is not per pole, and is instead the range, such that +100% is FSD/2
        /// For example:
        ///     Unsigned: 100% = 0x0000FFFF (+65535), 0% = 0x00000000
        ///     Signed:   100% = 0x00007FFF (+32767), 0% = 0x00000000, -100% = 0xFFFF8000 (-32768)
        ///
        static constexpr uint16_t BaseFSD = 0xFFFF;

        /// Position of the sign bit (1-16)
        /// If the driver is always unsigned, this returns 0.
        ///
        virtual uint8_t SignBitPosition() const { return 0u; }

    protected:
        /// Return `true` if this ADC provides all measurements as 'Bipolar' - in which case the ADCDriver's Base FSD is actually the range.
        /// I.e. 100% = 0x00007FFF, 0% = 0x00000000, -100% = 0xFFFF8000
        /// Essentially has no effect for ADCDrivers that are natively 16-bit.
        ///
        /// Done as a virtual function as this turns out cleaner than a `const bool` member variable in implementation, although
        /// it does cost a tiny amount more in Code Size and RAM usage (maybe 10's of bytes).
        /// Note that only ONE of our existing ADCDrivers is bipolar - the AD7327. The ISL28023 is kind'a bipolar, but is also natively
        /// 16-bit so it doesn't matter.
        virtual bool IsBipolar() const { return false; }

        /// Normalise a signed 32-bit raw reading from a device's channel to the ADCDriver 'Base' FSD.
        ///
        /// Available as a static function for maximum flexibility. Believe it or not, some devices actually have
        /// different FSD values PER CHANNEL! I shit you not! I'm looking at you here, AD7327...
        /// Experimentation has shown this to be the most efficient way of allowing for this (in terms of code size anyway).
        ///
        /// Note that 'isBipolar' here means the Base FSD is regarded as bipolar.
        //  When isBipolar=true, the Base FSD is not per pole, and is instead the range.
        /// For example:
        ///     -100% maps to -BaseFSD/2, 0% = 0, +100% maps to BaseFSD/2
        /// If the channel is unipolar but we want to normalise the reading to a bipolar Base FSD, make sure to set 'fsd' at +100%.
        ///
        static int32_t NormaliseToBaseFSD( int32_t reading, int32_t fsd, bool isBipolar = false );

        /// Denormalise an ADC reading which has been normalised to Base FSD.
        ///
        static int32_t DenormaliseADCReading( int32_t reading, int32_t fsd, bool isBipolar );

        ErrorNo _status;

    };

}
// namespace HamJet::Drivers
