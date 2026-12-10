#pragma once

#include "JetMechanics.h"
#include "PropulsionControlParameters.h"

namespace AVX3::PropulsionControl
{
    struct ParallelHybridOutput
    {
        ParallelHybridOutput() :
            Throttle
            {
                LinearThrottle{ HamJet::Data::Utilities::Zero<HamJet::Types::HJTypes::PercentageUnipolar> },
            },
            ShaftEngagement( HamJet::Types::HJTypes::GearboxState::Unknown ),
            _shaftRPM
            {
                JetShaftRPM{ HamJet::Types::HJTypes::RPM::NotFitted },
            }
        {}

        ParallelHybridOutput( Protected<LinearThrottle> throttle,
                          Protected<JetShaftRPM> shaftRPM,
                          HamJet::Types::HJTypes::GearboxState shaftEngagement ) :
            Throttle( throttle ),
            ShaftEngagement( shaftEngagement ),
            _shaftRPM( shaftRPM )
        {}

        Protected<LinearThrottle> Throttle;
        HamJet::Types::HJTypes::GearboxState ShaftEngagement;

        /// Get the Throttle Output mapped to a Jet Shaft Speed assuming Diesel Only (no Boost) mode
        /// This can then be converted back to a real Engine Throttle Output
        /// by the InternalCombustionPowertrain.
        ///
        /// This will be the Shaft RPM if it is In Range, otherwise it will be the
        /// Throttle mapped to a Jet Shaft RPM assuming Diesel mode.
        ///
        /// Note that it will convert or pass through the Ideal as well as any Limits that are currently applied.
        /// It is the responsibility of the user to apply the limits before actually assigning it to a control surface.
        ///
        Protected<JetShaftRPM> DieselOnlyModeShaftRPM() const
        {
            // Take the shaft RPM if it is InRange, otherwise Transform the Throttle and add the Diesel Only Limit if required.
            auto dieselShaftRPM = ( HamJet::Types::IsInRange( _shaftRPM.Ideal ) ) ? _shaftRPM :
                Throttle.Transform<JetShaftRPM>( &JetMechanics::ThrottleOutputToShaftRPMLinear );

            dieselShaftRPM.AddLimit( PropulsionControlParameters::MaximumDieselOnlyRPM() );
            return dieselShaftRPM;
        }

        /// Get the Throttle Output mapped to a Jet Shaft Speed assuming Boost mode
        /// This can then be converted back to a real Engine Throttle Output
        /// by the InternalCombustionPowertrain.
        ///
        /// This will be the Shaft RPM if it is In Range, otherwise it will be the
        /// Throttle mapped to a Jet Shaft RPM assuming Diesel mode.
        ///
        /// Note that it will convert or pass through the Ideal as well as any Limits that are currently applied.
        /// It is the responsibility of the user to apply the limits before actually assigning it to a control surface.
        ///
        Protected<JetShaftRPM> BoostModeShaftRPM() const
        {
            // Take the shaft RPM if it is InRange, otherwise Transform the Throttle
            auto dieselShaftRPM = ( HamJet::Types::IsInRange( _shaftRPM.Ideal ) ) ? _shaftRPM :
                Throttle.Transform<JetShaftRPM>( &JetMechanics::ThrottleOutputToShaftRPMLinear );

            return dieselShaftRPM;
        }

        /// Get the Throttle Output mapped to an Electric Machine Shaft Speed
        /// This can then be passed to the ElectricMachine.
        ///
        /// This will be the Shaft RPM if it is In Range, otherwise it will be the
        /// Throttle mapped to a Jet Machine Shaft RPM assuming Electric mode.
        ///
        /// Note that it will convert or pass through the Ideal as well as any Limits that are currently applied.
        /// It is the responsibility of the user to apply the limits before actually assigning it to a control surface.
        ///
        Protected<JetShaftRPM> ElectricModeShaftRPM() const
        {
            // Take the shaft RPM if it is InRange, otherwise Transform the Throttle
            return ( HamJet::Types::IsInRange( _shaftRPM.Ideal ) ) ? _shaftRPM :
                Throttle.Transform<JetShaftRPM>( &JetMechanics::ThrottleOutputToElectricModeShaftRPM );
        }

        /// Get the Throttle Output mapped to a Jet Shaft Speed assuming Diesel mode
        /// This can then be converted back to a real Engine Throttle Output
        /// by the InternalCombustionPowertrain
        ///
        /// This will be the Shaft RPM if it is In Range, otherwise it will be the
        /// given Throttle mapped to a Jet Shaft RPM assuming Diesel mode.
        ///
        /// This overload takes an external throttle value (which should be derived from the Throttle field),
        /// that allows for the user to ramp the throttle before using it.
        ///
        /// It is the responsibility of the user to ensure that this throttle value has already had all Limits applied.
        /// If the Shaft RPM is being used instead, any Limits will be applied by this function.
        ///
        JetShaftRPM DieselModeShaftRPM( LinearThrottle throttle, bool limitToDieselOnly ) const
        {
            // Take the shaft RPM if it is InRange, otherwise convert the Throttle to an RPM and add the Diesel Only Limit if required.
            // Just using Protected locally here in the latter case for convenience.
            auto dieselShaftRPM = ( HamJet::Types::IsInRange( _shaftRPM.Limited() ) ) ? _shaftRPM :
                Protected{ JetMechanics::ThrottleOutputToShaftRPMLinear( throttle ) };

            if ( limitToDieselOnly )
            {
                dieselShaftRPM.AddLimit( PropulsionControlParameters::MaximumDieselOnlyRPM() );
            }
            return dieselShaftRPM.Limited();

        }

        /// Get the Throttle Output mapped to a Jet Shaft Speed assuming Electric mode
        ///
        /// This will be the Shaft RPM if it is In Range, otherwise it will be the
        /// given Throttle mapped to a Jet Shaft RPM assuming Electric mode.
        ///
        /// This overload takes an external throttle value (which should be derived from the Throttle field),
        /// that allows for the user to ramp the throttle before using it.
        ///
        /// It is the responsibility of the user to ensure that this throttle value has already had all Limits applied.
        /// If the Shaft RPM is being used instead, any Limits will be applied by this function.
        ///
        JetShaftRPM ElectricModeShaftRPM( LinearThrottle throttle ) const
        {
            if ( const auto limitedShaftRPM = _shaftRPM.Limited();
                 HamJet::Types::IsInRange( limitedShaftRPM ) )
            {
                return limitedShaftRPM;
            }
            else
            {
                return JetMechanics::ThrottleOutputToElectricModeShaftRPM( throttle );
            }
        }

    private:
        Protected<JetShaftRPM> _shaftRPM;
    };

}

