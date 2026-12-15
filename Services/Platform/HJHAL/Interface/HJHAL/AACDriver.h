/// Base class definition for AAC Driver (Analog-to-Analog Converter Driver).
///

#pragma once

// Includes
#include "HamRTime/ErrorNo.h"
#include "HJTypes/Types.h"


// Types

namespace HamJet::Drivers
{
    /// Generic AAC driver interface. The actual implementation is made available elsewhere.
    ///
    class AACDriver
    {
    public:

        /// Initialises all of the counters on this driver
        ///
        AACDriver() : _status( ErrorNotInitialised ) { }

        /// Enable the selected AAC channel. Disabled channels are equivalent to 0 (i.e - steady inactive state).
        ///
        /// @param  channel     The Channel to enable/disable
        /// @param  enable      True to enable, false to disable
        ///
        /// @return Returns true for success, false otherwise.
        ///
        virtual bool Enable( uint16_t channel, bool enable ) = 0;

        /// Configure a unipolar output range of the AAC for the desired Maximum Voltage.
        ///
        /// This is the desired pattern instead of having a defaulted parameter in the
        /// virtual function (i.e. "bool isBipolar =false").
        bool ConfigureOutput( uint16_t channel, HamJet::Types::HJTypes::Voltage& maxVoltage )
        {
            return ConfigureOutput( channel, maxVoltage, false );
        }

        /// Configure the output range of the AAC for the desired Maximum Voltage.
        /// If voltage is invalid or the range cannot be achieved, returns 'false' and sets maxVoltage to 'Voltage::Error'.
        /// The device is then disabled and cannot be enabled until a valid configuration has been applied.
        ///
        /// @param  channel     The Channel to configure
        /// @param  maxVoltage  Desired Maximum Voltage - on success this will hold the actual Maximum Voltage the AAC is
        ///                     configured for (this may be more than asked for, but will never be less).
        ///                     If voltage is invalid or the range cannot be achieved, will be 'Error'.
        /// @param  isBipolar   True if the desired range is +/- maxVoltage - false otherwise
        ///
        /// @return True if the requested range could be accommodated by the device - false if not
        ///
        virtual bool ConfigureOutput( uint16_t channel,
                                      HamJet::Types::HJTypes::Voltage& maxVoltage,
                                      bool isBipolar ) = 0;

        /// Configure the output range of the AAC for the desired Min/Max Currents.
        /// If currents are invalid or the range cannot be achieved, returns 'false' and sets max/minCurrent to 'CurrentUltraLow::Error'.
        /// The device is then disabled and cannot be enabled until a valid configuration has been applied.
        ///
        /// @param  channel     The Channel to configure
        /// @param  minCurrent  Desired Minimum Current - on success this will hold the actual Minimum Current the AAC is
        ///                     configured for (this may be less than asked for, but will never be more).
        ///                     If current is invalid or the range cannot be achieved, will be 'Error'.
        /// @param  maxCurrent  Desired Maximum Current - on success this will hold the actual Maximum Current the AAC is
        ///                     configured for (this may be more than asked for, but will never be less).
        ///                     If current is invalid or the range cannot be achieved, will be 'Error'.
        ///
        /// @return True if the requested range could be accommodated by the device - false if not
        ///
        virtual bool ConfigureOutput( uint16_t channel,
                                      HamJet::Types::HJTypes::CurrentUltraLow& minCurrent,
                                      HamJet::Types::HJTypes::CurrentUltraLow& maxCurrent ) = 0;

        /// Apply any changes that have been made. This guarantees that the state of the AACs
        /// are up to date, but not calling it does not guarantee that the state will not change.
        /// Some implementations will apply changes automatically.
        ///
        virtual void Flush() = 0;

        /// Report the maximum Voltage capability of the AAC Device
        ///
        virtual HamJet::Types::HJTypes::Voltage MaximumVoltage() const = 0;

        /// Report the maximum Current capability of the AAC Device
        ///
        virtual HamJet::Types::HJTypes::CurrentUltraLow MaximumCurrent() const = 0;

        /// The high level status of this driver. Used to report initialisation and run-time errors.
        ///
        virtual ErrorNo Status() const { return _status; }

    protected:
        ErrorNo _status;
    };

}
// namespace HamJet::Drivers
