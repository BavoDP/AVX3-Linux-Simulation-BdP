/// Driver for the SPI-based MLX90316 Magnetic Sensor.
/// It masquerades as an ADC Driver.
///
/// NOTE that this driver sets the MLX devices /SS line itself as the current SPI driver doesn't do this.
///

#pragma once

// Includes
#include "HJHAL/ADCDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/GPIODriver.h"


// Types
namespace HamJet::Drivers
{
    /// MLX Magnetic Sensor Driver.
    class MLX90316ADCDriver : public ADCDriver
    {
    public:
        // PENDING: Map MLX flags into a error code
        /// The follow are the fault codes obtained from the Read function if an error occurs.
        /// They are derived from the SPI protocol.
        enum class StatusBits : uint16_t
        {
            SAMPLE_GOOD = ( 1 << 0 ),
            /// ADC Failure
            F_ADCMONITOR = ( 1 << 2 ),
            /// ADC Saturation (Electrical failure or field too strong)
            F_ADCSATURA = ( 1 << 3 ),
            /// Analog Gain Below Trimmed Threshold (Likely reason : field too weak)
            F_RGTOOLOW = ( 1 << 4 ),
            /// Magnetic Field Too Weak
            F_MAGTOOLOW = ( 1 << 5 ),
            /// Magnetic Field Too Strong
            F_MAGTOOHIGH = ( 1 << 6 ),
            /// Analog Gain Above Trimmed Threshold (Likely reason : field too strong)
            F_RGTOOHIGH = ( 1 << 7 ),
            /// Never occurring in serial protocol
            F_FGCLAMP = ( 1 << 8 ),
            /// Analog Chain Rough Offset Compensation : Clipping
            F_ROCLAMP = ( 1 << 9 ),
            /// Device Supply VDD Greater than 7V
            F_MT7V = ( 1 << 10 )
        };

        /// MLXADCDriver Constructor
        ///
        /// @param  spi         SPI peripheral device driver
        /// @param  csPort      GPIO Port driver for the IO pin connected to the devices /SS line
        /// @param  csPin       The Chip Select pin channel
        ///
        MLX90316ADCDriver( SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin );

        /// @see    ADCDriver::Reinitialise() for additional details
        ///
        bool Reinitialise() override;

        bool Read( uint16_t channel, int32_t& reading ) override;
        bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) override;
        bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) override;


        /// Get the FSD value of this type of ADC.
        /// MLX90316 is a 14-bit ADC.
        /// @see    ADCDriver::FSD()
        ///
        uint16_t FSD() const override { return 0x3FFF; }

    private:
        // Only ever 1 channel on a MLX90316
        static const uint_fast16_t _ChannelCapacity = 1;

        SPIMasterDriver& _spiDriver;
        GPIODriver& _csPortDriver;
        const uint32_t _CSPin;

    };

}
// namespace HamJet::Drivers
