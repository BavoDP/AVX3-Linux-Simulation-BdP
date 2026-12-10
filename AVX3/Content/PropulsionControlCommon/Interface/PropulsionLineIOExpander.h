/// A static class that reads and writes extended inputs and outputs via messaging.
///

#pragma once

#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Collections/Pair.h"
#include "HamRTime/Utilities/ChangeDetection.h"


namespace AVX3
{
    class PropulsionLineIOExpander
    {
    public:
        enum DIOPin : uint_fast8_t
        {
            DIO1 = 0,
            DIO2,
            DIO3,
            DIO4,
            DIO5,
            DIO6,
            DIO7,
            DIO8,
            DIO9,
            DIO10,
            DIOCount
        };

        enum RelayOutputPin : uint_fast8_t
        {
            RelayOutput1 = DIOPin::DIOCount,
            RelayOutput2,
            RelayCount
        };

        enum AnalogOutputPin : uint_fast8_t
        {
            AOUT1 = 0,
            AOUT2,
            AOUTCount
        };

        enum AnalogInputPin : uint_fast8_t
        {
            AIN1 = 0,
            AIN2,
            AIN3,
            AIN4,
            AINCount
        };

        /// Enable IO Expander
        ///
        static void Enable( bool enable );

        /// Set the given digital pin as input.
        /// Note that `pin` is expected to be a DIOPin value (but is `uint_fast8_t` for use with DIO).
        ///
        static void SetAsInput( uint_fast8_t pin );

        /// Write multiple digital output and relay output pins
        ///
        static bool WriteMultiple( const HamJet::RTE::Collections::Pair<uint_fast8_t, bool>* ppinStatePairs, uint_fast8_t count );

        /// Read the state of the digital input pin.
        /// Note that `pin` is expected to be a DIOPin value (but is `uint_fast8_t` for use with DIO).
        ///
        static bool Read( uint_fast8_t pin, bool& reading );

        /// Set the value of the analog output.
        /// Note that `pin` is expected to be an AnalogOutputPin value (but is `uint_fast8_t` for use with AIO).
        /// This interface uses a generic 'PercentageUnipolar' - the actual physical implementation may have a lower resolution.
        ///
        static bool Set( uint_fast8_t pin, HamJet::Types::HJTypes::PercentageUnipolar value );

        /// Read the value of the analog input.
        /// Note that `pin` is expected to be an AnalogInputPin value (but is `uint_fast8_t` for use with AIO).
        /// This interface uses a generic 'Signal' - the actual physical implementation may have a lower resolution.
        ///
        static bool Read( uint_fast8_t pin, HamJet::Types::HJTypes::Signal& reading );

        /// @attribute Handler(CommandTick, 100)
        ///
        static void SendPropulsionLineExtendedOutput();

    private:
        /// Private constructor and destructor as this is a static class
        PropulsionLineIOExpander() = delete;
        ~PropulsionLineIOExpander() = delete;

        // Count any change greater than 1% as a 'Change worthy of sending'
        static constexpr HamJet::Types::HJTypes::PercentageShortishish _AnalogOutChangedTolerance =
                                                                                HamJet::Types::HJTypes::PercentageShortishish::FromConstant( 1 );

        static bool _enabled;
        static bool _hasPendingChange;
        static HamJet::Protocols::AVX3Protocol::PropulsionLineExtendedOutput _extendedIO;
        // We need to record what we last sent so that we can detect a long slow change, while still also
        // sending out the latest value on the 1-second send...
        static HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::PercentageShortishish> _lastSentAOUTs[AOUTCount];

    };

}
