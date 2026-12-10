/// A Current Throttle Actuator
///

#pragma once

// Includes
#include "ThrottleActuatorAmplitude.h"


// Types

namespace AVX3
{
    class ThrottleActuatorCurrent : public ThrottleActuatorAmplitude<HamJet::Types::HJTypes::CurrentUltraLow>
    {
    public:
        /// Check in advance whether the parameters are supported.
        /// Invalid parameters may still be used, but the resulting Actuator will have an Invalid Status.
        ///
        static bool ParametersAreSupported( HamJet::Types::HJTypes::CurrentUltraLow closedThrottle,
                                            HamJet::Types::HJTypes::CurrentUltraLow wideOpenThrottle,
                                            HamJet::Drivers::HWMap::AACChannel outputChannel );

        /// Constructor for a Current Throttle Actuator
        ///
        /// @param outputHardware     Hardware for the Actuator Output
        /// @param monitorHardware    Hardware for the Actuator Monitor
        /// @param closedThrottle     Current for 0% throttle
        /// @param wideOpenThrottle   Current for 100% throttle
        /// @param shuntResistance    Resistance of the shunt used for measurement of the output
        ///
        ThrottleActuatorCurrent( const ThrottleOutputHardware& outputHardware,
                                 const ThrottleMonitorHardware& monitorHardware,
                                 HamJet::Types::HJTypes::CurrentUltraLow closedThrottle,
                                 HamJet::Types::HJTypes::CurrentUltraLow wideOpenThrottle,
                                 HamJet::Types::HJTypes::ResistanceVeryLow shuntResistance );

        /// @see ThrottleActuator::UpdateFeedback
        ///
        void UpdateFeedback( bool latchFaultIfPresent, bool selected ) override;

    private:


        const HamJet::Types::HJTypes::ResistanceVeryLow _ThrottleMonitorRShunt;
    };

}
