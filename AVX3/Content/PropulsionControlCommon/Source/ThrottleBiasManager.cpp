/// Throttle Bias Manager manages primary and secondary throttle biases
///

// Includes

#include "ThrottleBiasManager.h"
#include "PropulsionControlParameters.h"
#include "MuxManager.h"

using namespace HamJet::Types;

namespace AVX3
{
    // Types

    // External Functions & Data

    // Global data

    // Local data
    ThrottleBiasActuator* ThrottleBiasManager::_pprimaryBiasPotentiometerActuator = nullptr;
    ThrottleBiasActuator* ThrottleBiasManager::_psecondaryBiasPotentiometerActuator = nullptr;

    bool ThrottleBiasManager::_primaryBiasSetSuccessfully = false;
    bool ThrottleBiasManager::_secondaryBiasSetSuccessfully = false;

    // Constant data

    // Local Functions

    // Class Implementation


    void ThrottleBiasManager::Init( ThrottleBiasActuator& primaryBiasPotentiometerActuator,
                                    ThrottleBiasActuator& secondaryBiasPotentiometerActuator )
    {
        _pprimaryBiasPotentiometerActuator = &primaryBiasPotentiometerActuator;
        _psecondaryBiasPotentiometerActuator = &secondaryBiasPotentiometerActuator;
    }

    void ThrottleBiasManager::HandleNewParametersLoaded()
    {
        if ( MuxManager::HaveMux() )
        {
            UpdateThrottleBiases();
        }
    }

    void ThrottleBiasManager::UpdateThrottleBiases()
    {
        // NOTE that we *ALWAYS* call SetThrottleBias() - regardless of the validity or in-range-ed-ness of the Parameters.
        // SetThrottleBias() is meant to deal with that and we actually want to set the Bias to 0V if any of our Parameters are in error.

        // Check for 'nullptr' in case Init() hasn't been called...
        if ( _pprimaryBiasPotentiometerActuator != nullptr )
        {
            if ( PropulsionControlParameters::PrimaryThrottleOutputType() == HJTypes::ThrottleType::Current )
            {
                _primaryBiasSetSuccessfully = _pprimaryBiasPotentiometerActuator->SetThrottleBias( PropulsionControlParameters::PrimaryThrottleCurrentBias() );
            }
            else
            {
                // ALL other Throttle drives are essentially Voltage-based (Voltage, Frequency, PWM)
                // Voltage mode is always supported even if it is not used. This will set the Bias to 0V if any of our Parameters are in error.
                _primaryBiasSetSuccessfully = _pprimaryBiasPotentiometerActuator->SetThrottleBias( PropulsionControlParameters::PrimaryThrottleVoltageBias(),
                                                                                                   PropulsionControlParameters::PrimaryThrottleInputImpedance() );
            }
        }

        if ( _psecondaryBiasPotentiometerActuator != nullptr )
        {
            if ( PropulsionControlParameters::SecondaryThrottleOutputType() == HJTypes::ThrottleType::Current )
            {
                _secondaryBiasSetSuccessfully = _psecondaryBiasPotentiometerActuator->SetThrottleBias( PropulsionControlParameters::SecondaryThrottleCurrentBias() );
            }
            else
            {
                // ALL other Throttle drives are essentially Voltage-based (Voltage, Frequency, PWM)
                // Voltage mode is always supported even if it is not used. This will set the Bias to 0V if any of our Parameters are in error.
                _secondaryBiasSetSuccessfully = _psecondaryBiasPotentiometerActuator->SetThrottleBias( PropulsionControlParameters::SecondaryThrottleVoltageBias(),
                                                                                                       PropulsionControlParameters::SecondaryThrottleInputImpedance() );
            }
        }
    }
}
