/// Throttle Bias Manager manages primary and secondary throttle biases
///
/// @file   ThrottleBiasManager.h
/// @date   21/01/2019
///

#ifndef __THROTTLEBIASMANAGER_H__
#define __THROTTLEBIASMANAGER_H__

// Includes
#include "ThrottleBiasActuator.h"

// Defines & Macros

// Types
namespace AVX3
{
    class ThrottleBiasManager
    {
    public:
        static void Init( ThrottleBiasActuator& primaryBiasPotentiometerActuator,
                          ThrottleBiasActuator& secondaryBiasPotentiometerActuator );

        /// Handle a new NodeRecord loaded.
        ///
        /// @attribute Handler(NewParametersLoaded, Function )
        ///
        static void HandleNewParametersLoaded();

        static bool PrimaryBiasSetSuccessfully() { return _primaryBiasSetSuccessfully; };
        static bool SecondaryBiasSetSuccessfully() { return _secondaryBiasSetSuccessfully; };

    private:
        /// Private constructor as this is a static class
        ThrottleBiasManager() = delete;

        static void UpdateThrottleBiases();

        static ThrottleBiasActuator* _pprimaryBiasPotentiometerActuator;
        static ThrottleBiasActuator* _psecondaryBiasPotentiometerActuator;


        static bool _primaryBiasSetSuccessfully;
        static bool _secondaryBiasSetSuccessfully;
    };
}

#endif // __THROTTLEBIASMANAGER_H__