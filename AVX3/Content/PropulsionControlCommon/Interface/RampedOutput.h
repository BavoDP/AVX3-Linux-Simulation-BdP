/// An Output that supports Ramping Protected values.
/// It does this by combining both the RampControl and the SlewRateLimited classes,
/// so that any Ramps are entirely handled locally.
/// Ramps will be cancelled as per usual, when the demand changes or is reached,
/// however very importantly they will NOT be cancelled when the Limit changes.
/// This is to prevent ramps being cancelled by non-user actions.
///

#pragma once

#include "JetMechanics.h"
#include "RampControl.h"
#include "SlewRateLimited.h"

namespace AVX3::PropulsionControl
{
    template <typename T>
    class RampedOutput
    {
    public:
        RampedOutput() :
            _value{ T{ T::BaseType::Minimum } },
            _lastStartRamp( false )
        {};

        void Update( Protected<T> value, bool startRamp )
        {
            _value = value;

            if ( startRamp && !_lastStartRamp )
            {
                // The Ramp Control Logic uses the Ideal (non-Limited) value, so that changes
                // to the limit don't cancel the ramp
                _rampControl.StartRamp( _value.Ideal.Value );
            }
            else
            {
                // Continue/Finish the Ramp
            }
            _lastStartRamp = startRamp;
        }

        /// Note: not const! The ramp and ramp control are updated when getting the output value.
        /// This is because a ramp may need to be started (in Update) before the output can actually be driven,
        /// in which case the ramp must be postponed.
        ///
        T RampedValue()
        {
            // Note that the SlewRateLimited Output will obey the Limit set by the Protected _value,
            // even if the Ideal value isn't Limited the slewed Output may be.
            // So this is both ramped and limited.
            // We need to re-map the Protected<T> _value into a Protected<T::BaseType> to pass it into the Output.
            // CrossWorks needs the extra template decoration here, and the error message isn't helpful, so if you change this, check it again.
            const auto valueInTermsOfBaseType = _value.template Transform<typename T::BaseType>( []( T value ) { return value.Value; } );
            // And then once it's through the Output, back into T (the Protection has been applied for us by the Output):
            const T rampedAndLimitedValue{ _output.Update( valueInTermsOfBaseType, _rampControl.IsRamping() ) };

            // The RampControl however still uses the Ideal value as the target, so that changes in the Limit do not cancel the Ramp.
            _rampControl.Update( rampedAndLimitedValue.Value, _value.Ideal.Value );
            return rampedAndLimitedValue;
        }

        /// Get the last updated Value. Note that this is pre-ramp and also contains any Limits that were passed in.
        /// It is the responsibility of the user to apply the limits before actually assigning it to a control surface.
        ///
        Protected<T> Value() const
        {
            return _value;
        }

        /// In cases where the output is always controlled, or we don't need to worry about ramps while the output is not controllable,
        /// users can Update and get the Ramped and Limited value in one call.
        ///
        T UpdateAndGetRampedValue( Protected<T> value, bool startRamp )
        {
            Update( value, startRamp );
            return RampedValue();
        }

        bool IsRamping() const
        {
            return _rampControl.IsRamping();
        }

        void SetMaxRampTime( HamJet::Types::HJTypes::TimeInterval rampTime,
                             HamJet::Types::HJTypes::TimeInterval updatePeriod,
                             typename T::BaseType min = T::BaseType::Minimum,
                             typename T::BaseType max = T::BaseType::Maximum )
        {
            _output.SetMaxRampTime( rampTime, updatePeriod, min, max );
        }

        void CancelRamp()
        {
            _rampControl.Cancel();
            _lastStartRamp = false;
        }

    private:
        SlewRateLimited<typename T::BaseType> _output;
        RampControl<typename T::BaseType> _rampControl;
        Protected<T> _value;
        bool _lastStartRamp;
    };


    using RampedThrottleOutput = RampedOutput<LinearThrottle>;
    using RampedJetShaftRPMOutput = RampedOutput<JetShaftRPM>;
}