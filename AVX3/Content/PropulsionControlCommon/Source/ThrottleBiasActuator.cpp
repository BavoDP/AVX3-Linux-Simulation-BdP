/// Common functionality for Throttle Bias Actuator
///

// Includes
#include "ThrottleBiasActuator.h"
#include "HJHAL/PotentiometerDriver.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{
    bool ThrottleBiasActuator::SetPotentiometer( uint16_t potentiometerTargetValue )
    {
        // Invert the target value if the Potentiometer is inverted
        if ( _BiasPotentiometerInversion == Discrete::On )
        {
            potentiometerTargetValue = PotentiometerDriver::BaseFSD - potentiometerTargetValue;
        }
        else if ( _BiasPotentiometerInversion == Discrete::Off )
        {
            // All good
        }
        else
        {
            // Not Fitted or Error - do nothing
            Trace::WriteLineIf( _Trace, "%s: UNKNOWN Bias Pot Inversion", __FUNCTION__ );
            // The setup is incorrect do not try and write to the potentiometer
            return false;
        }
        Trace::WriteLineIf( _Trace, "%s:%s channel %d, ( %d )", __FUNCTION__, ( _BiasPotentiometerInversion == Discrete::On ) ? "Invert:" : "",
                                                                                    _BiasPotentiometerChannel, potentiometerTargetValue );

        for ( uint_fast8_t i = 0; i < _SetPotentiometerMaxRetries; i++ )
        {
            // Stop trying if we are successful
            if ( HAL::CommitPotentiometer( _BiasPotentiometerChannel, potentiometerTargetValue ) )
            {
                return true;
            }
        }
        return false;
    }


}
