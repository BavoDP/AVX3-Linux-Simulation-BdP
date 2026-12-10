/// Driver for the SPI-based MLX90333 Magnetic Sensor.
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
    class MLX90333ADCDriver : public ADCDriver
    {
    public:
        /// MLXADCDriver Constructor
        ///
        /// @param  spi         SPI peripheral device driver
        /// @param  csPort      GPIO Port driver for the IO pin connected to the devices /SS line
        /// @param  csPin       The Chip Select pin channel
        ///
        MLX90333ADCDriver( SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin );

        /// @see    ADCDriver::Reinitialise() for additional details
        ///
        bool Reinitialise() override;

        bool Read( uint16_t channel, int32_t& reading ) override;
        bool ReadMultiple( const uint16_t* pchannels, int32_t* preadings, uint32_t count ) override;
        bool ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count ) override;
        bool Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback ) override;


        /// Get the FSD value of this type of ADC.
        /// MLX90333 is a 16-bit ADC.
        /// @see    ADCDriver::FSD()
        ///
        uint16_t FSD() const override { return 0xFFFF; }

    private:
        // 3 channels on a MLX90333
        static const uint_fast16_t _ChannelCapacity = 3;

        // Timing requirements - Slow Mode (see the data sheet, section 15.8):
        // Time between SS LOW and the first clock edge (t6: 6.9us)
        // This is also the time between the last clock edge and SS HIGH (t4: 6.9us)
        static constexpr uint_fast8_t SSDelayInMicroSeconds = 7u;
        // The delay required by the MLX between StartByte and Byte0 (t7: 45us).
        static constexpr uint_fast8_t DelayBetweenStartAndBtye0InMicroSeconds = 45u;
        // The delay required by the MLX between any other bytes (t2: 38us).
        static constexpr uint_fast8_t DelayBetweenOtherBytesInMicroSeconds = 38u;
        // Time to deactivate SS to synchronize communication (t5: 1500us).
        static constexpr uint_fast16_t SyncCommsDelayInMicroSeconds = 1500u;
        // Timing requirements - Slow Mode - END

        SPIMasterDriver& _spiDriver;
        GPIODriver& _csPortDriver;
        const uint32_t _CSPin;

    };
}
// namespace HamJet::Drivers
