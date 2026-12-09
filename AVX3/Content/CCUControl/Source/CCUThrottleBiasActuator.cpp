/// Throttle Bias Actuator manages a dual potentiometer for setting bias mode (Voltage/Current) and throttle bias value
///

// Includes
#include "ThrottleBiasActuator.h"
#include "HJHAL/PotentiometerDriver.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


namespace AVX3
{
    ThrottleBiasActuator::ThrottleBiasActuator( HWMap::PotentiometerChannel biasPotentiometerChannel,
                                                HWMap::PotentiometerChannel biasModePotentiometerChannel,
                                                Discrete biasPotentiometerInversion,
                                                Voltage voltageModeSettableMax,
                                                CurrentUltraLow currentModeSettableMax,
                                                uint16_t voltageModePotValue,
                                                uint16_t currentModePotValue,
                                                CurrentUltraLow currentModeMin ) :
                                        _BiasPotentiometerChannel( biasPotentiometerChannel ),
                                        _BiasPotentiometerInversion( biasPotentiometerInversion ),
                                        _BiasModePotentiometerChannel( biasModePotentiometerChannel ),
                                        _VoltageModePotValue( voltageModePotValue ),
                                        _CurrentModePotValue( currentModePotValue ),
                                        _CurrentModeMin( currentModeMin ),
                                        _VoltageModeSettableMax( voltageModeSettableMax ),
                                        _CurrentModeScaleFactor( PotentiometerDriver::BaseFSD / Convert::ToInteger<uint32_t>( currentModeSettableMax, 1000 ) )
    {
        // The hardware and systems requirement for the throttle bias accuracy is that the voltage is within 0.1V and current within 0.1mA.
        // Given the CCU PCB 117904B1 the following hardware values:
        // BiasVREF = 4.5           ThrottleActuatorVREF = 4.095
        // BiasRefRHigh = 12KOhms   BiasPotR = 10KOhms
        // And the AD5142 Potentiometer having a 8 bit range give us a 0.008V step resolution
        // For the AD5751 using the 0-10V range gives us resolution of 0.02V and with the current range of 0-24mA we have a resolution of 0.047mA
        // With this resolution for setting the bias we can be confident we can be accurate enough
    }

    bool ThrottleBiasActuator::SetThrottleBias( Voltage targetBiasVoltage, ResistanceHigh inputImpedance )
    {
        bool result = false;
        // inputImpedance is not used by the CCU
        if ( ( _BiasPotentiometerChannel != (HWMap::PotentiometerChannel)HWMap::ChannelNone ) &&
             ( _BiasModePotentiometerChannel != (HWMap::PotentiometerChannel)HWMap::ChannelNone ) )
        {
            // Set the Bias mode
            if ( SetBiasMode( _VoltageModePotValue ) )
            {
                if ( !IsInRange( targetBiasVoltage ) || ( targetBiasVoltage == Voltage::Minimum ) )
                {
                    // For ANYTHING other than a real, valid non-Zero value (which includes 'Mid-Range' - see #6298), set the Pot to '0'.
                    // This is considered the safest course of action.
                    result = SetPotentiometer( 0 );
                }
                else
                {
                    uint32_t potentiometerTargetValue = CalculatePotentiometerValue( targetBiasVoltage, inputImpedance );

                    // It is possible that the Calculated value is over the Potentiometer range - limit to that
                    if ( potentiometerTargetValue > PotentiometerDriver::BaseFSD )
                    {
                        potentiometerTargetValue = PotentiometerDriver::BaseFSD;
                    }
                    result = SetPotentiometer( potentiometerTargetValue );
                }
            }
        }
        else
        {
            // The hardware does not Support setting a Bias. If the passed in configuration agrees then
            // we don't consider this a fault
            if ( targetBiasVoltage == Voltage::NotFitted && inputImpedance == ResistanceHigh::NotFitted )
            {
                result = true;
            }
        }
        return result;
    }

    bool ThrottleBiasActuator::SetThrottleBias( CurrentUltraLow targetBiasCurrent )
    {
        bool result = false;
        if ( ( _BiasPotentiometerChannel != (HWMap::PotentiometerChannel)HWMap::ChannelNone ) &&
             ( _BiasModePotentiometerChannel != (HWMap::PotentiometerChannel)HWMap::ChannelNone ) )
        {
            // Set the Bias mode
            if ( SetBiasMode( _CurrentModePotValue ) )
            {

                // ALL paths assign to this variable - no need to initialise it...
                uint32_t potentiometerTargetValue;

                if ( !IsInRange( targetBiasCurrent ) || ( targetBiasCurrent <= _CurrentModeMin ) )
                {
                    // If the target is below the minimum settable then set to the minimum
                    potentiometerTargetValue = 0;
                }
                else
                {
                    CurrentUltraLow offsetCurrent = targetBiasCurrent - _CurrentModeMin;
                    potentiometerTargetValue = (uint32_t)( _CurrentModeScaleFactor * ( Convert::ToFloat( offsetCurrent ) * 1000 ) );
                }

                // It is possible that the Calculated value is over the Potentiometer range - limit to that
                if ( potentiometerTargetValue > PotentiometerDriver::BaseFSD )
                {
                    potentiometerTargetValue = PotentiometerDriver::BaseFSD;
                }

                result = SetPotentiometer( potentiometerTargetValue );
            }
        }
        else
        {
            // The hardware does not Support setting a Bias. If the passed in configuration agrees then
            // we don't consider this a fault
            if ( targetBiasCurrent == CurrentUltraLow::NotFitted )
            {
                result = true;
            }
        }
        return result;
    }

    uint32_t ThrottleBiasActuator::CalculatePotentiometerValue( Voltage targetBiasVoltage, ResistanceHigh inputImpedance )
    {
        // NOTE:- This function assumes both Parameters have been checked for validity, AND that targetBiasVoltage is 'In-Range'
        // inputImpedance is not used by the CCU

        // ALL paths assign to this variable - no need to initialise it...
        uint32_t potValue;

        if ( targetBiasVoltage > _VoltageModeSettableMax )
        {
            potValue = PotentiometerDriver::BaseFSD;
        }
        else
        {
            potValue = ( (uint32_t)targetBiasVoltage * PotentiometerDriver::BaseFSD ) / (uint32_t)_VoltageModeSettableMax;

        }
        return potValue;
    }

    bool ThrottleBiasActuator::SetBiasMode( uint16_t mode )
    {
        for ( uint_fast8_t i = 0; i < _SetPotentiometerMaxRetries; i++ )
        {
            // Stop trying if we are successful
            if ( HAL::CommitPotentiometer( _BiasModePotentiometerChannel, mode ) )
            {
                return true;
            }
        }
        return false;
    }
}
