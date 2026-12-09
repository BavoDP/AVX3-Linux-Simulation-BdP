/// Throttle Bias Actuator manages a single throttle bias potentiometer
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
                                                Voltage biasVREF,
                                                Voltage biasDiodeV,
                                                Resistance biasPotentiometerWiperR,
                                                Discrete biasPotentiometerInversion ):
                                        _BiasPotentiometerChannel( biasPotentiometerChannel ),
                                        _BiasPotentiometerInversion( biasPotentiometerInversion ),
                                        _BiasVREF( biasVREF ),
                                        _BiasDiodeV( biasDiodeV ),
                                        _BiasPotentiometerWiperR( biasPotentiometerWiperR ),
                                        _BiasModePotentiometerChannel( (HWMap::PotentiometerChannel)HWMap::ChannelNone ),
                                        _VoltageModePotValue( 0 ),
                                        _CurrentModePotValue( 0 ),
                                        _CurrentModeMin( Current::NotFitted ),
                                        _CurrentModeScaleFactor( 0 )
    {
    }

    bool ThrottleBiasActuator::SetThrottleBias( Voltage targetBiasVoltage, ResistanceHigh inputImpedance )
    {
        bool result = false;
        if ( _BiasPotentiometerChannel != (HWMap::PotentiometerChannel)HWMap::ChannelNone )
        {
            if ( !IsInRange( targetBiasVoltage ) || (targetBiasVoltage == Voltage::Minimum) ||
                    !IsValid( inputImpedance ) )
            {
                // For ANYTHING other than a real, valid non-Zero value (which includes 'Mid-Range' - see #6298), set the Pot to '0'.
                // This is considered the safest course of action.
                result = SetPotentiometer( 0 );
            }
            else
            {
                // OK
                uint32_t potentiometerTargetValue = CalculatePotentiometerValue( targetBiasVoltage, inputImpedance );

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
            if ( targetBiasVoltage == Voltage::NotFitted && inputImpedance == ResistanceHigh::NotFitted )
            {
                result = true;
            }
        }
        return result;
    }

    bool ThrottleBiasActuator::SetThrottleBias( HamJet::Types::HJTypes::CurrentUltraLow targetBiasCurrent )
    {
        // The PCU does not support throttle current bias
        // This is considered a fault if the PCU tries to set this to anything other than NotFitted
        return targetBiasCurrent == CurrentUltraLow::NotFitted;
    }

    uint32_t ThrottleBiasActuator::CalculatePotentiometerValue( Voltage targetBiasVoltage, ResistanceHigh inputImpedance )
    {
        // NOTE:- This function assumes both Parameters have been checked for validity, AND that targetBiasVoltage is 'In-Range'

        // ALL paths assign to this variable - no need to initialise it...
        uint32_t potValue;

        // For anything >= MAXIMUM or 'Not Fitted', assume INFINITE impedance
        if ( !IsInRange( inputImpedance ) || (inputImpedance == ResistanceHigh::Maximum) )
        {
            // INFINITE impedance - Ignore the effects of the Wiper R and the engine Input Z.
            // This is 'cos there will effectively be no current flowing through that circuit, so
            // there will be no voltage drop across these resistances.
            // There is still a diode drop incurred on the Bias Reference however. I'm not 100%
            // sure why or where it comes from, but I have confirmed this effect empirically...
            potValue = ((uint32_t)targetBiasVoltage * (uint32_t)PotentiometerDriver::BaseFSD) / (uint32_t)(_BiasVREF - _BiasDiodeV);
        }
        else
        {
            // Calculate with consideration for voltage drops in the circuitry supplying the
            // Bias...
            // Get all the Resistances in the same Range...
            uint32_t inputZ = Convert::ToInteger<uint32_t>( inputImpedance );
            uint32_t wiperR = Convert::ToInteger<uint32_t>( _BiasPotentiometerWiperR );
            // Calculate the voltage required at the 'Wiper' to get the target Voltage at the output
            Voltage wiperV = ( (targetBiasVoltage * (wiperR + inputZ)) / inputZ ) + _BiasDiodeV;
            // Calculate the Pot value to get the required Wiper Voltage
            potValue = ( (uint32_t)wiperV * (uint32_t)PotentiometerDriver::BaseFSD ) / _BiasVREF;
        }
        return potValue;
    }
}
