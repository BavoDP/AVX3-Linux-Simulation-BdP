/// An implementation of a rate-of-change control input axis using an ADC
///

// Includes
#include "RateOfChangeAxis.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Class Implementation

void RateOfChangeAxis::Update()
{
    if ( _pAxis == nullptr )
    {
        Value = SignalBipolar::NotFitted;
        Changed = !Fault ? true : Changed;
        Fault = true;
        return;
    }

    // This will update the Value of our pet Axis - the Field of that Axis should be updated by calling Read()
    _pAxis->Update();

    if ( IsInRange( _pAxis->Field ) && !_pAxis->Fault )
    {
        _readFailureCount = 0;

        // The Field of *this* Axis serves as our "last position" of the pet Axis
        if ( !IsInRange( Field ) )
        {
            // Just come good!
            Changed = true;
            Fault = false;
            Value = SignalBipolar::FromConstant( 0 );
            _accumulatedPositionDelta = 0L;
            _accumulatedDeltaTicks = 0;
        }
        else
        {
            // Trust me - this maths works. It handles wrapping like a boss!!!
            // The key bit is casting to int16_t (to get the correct sign) and THEN to int32.
            // If the change is greater than half the span of Field Value (i.e. >= 32768) the change will
            // be misinterpreted as a small change in the opposite direction.
            // However it does depend on our scale being EXACTLY 16 bits...
            static_assert( UINT16_MAX == FieldValue::Maximum, "Incorrect assumption in RateOfChangeAxis - FieldValue MUST be u16" );
            int16_t delta = (int16_t)( _pAxis->Field.BaseValue() - Field.BaseValue() );
            _accumulatedPositionDelta += (int32_t)delta;
            _accumulatedDeltaTicks++;
            // Convert to "% of Span per Rate-Period"
            Value = Convert::FractionTo<SignalBipolar>( _accumulatedPositionDelta * 100LL * _OneFullRatePeriodOfUpdates,
                                                        (int64_t)FieldValue::Span * _accumulatedDeltaTicks, true );

            // If we haven't got a full rate period of updates yet, don't set 'Changed'. The rate could drop quickly.
            Changed = Changed || ( ( _accumulatedDeltaTicks >= _OneFullRatePeriodOfUpdates ) &&
                                   // Fast rate of change ( >= Threshold % )
                                   ( HamJet::RTE::Math::Abs( Value.BaseValue() ) >= _ChangedThreshold ) );
        }
        Field = _pAxis->Field;
    }
    else if ( _OneFullRatePeriodOfUpdates > _readFailureCount )
    {
        ++_readFailureCount;
        if ( IsInRange( Field ) )
        {
            // We are tracking a delta - continue tracking it in case the Axis comes good...
            _accumulatedDeltaTicks++;
            // Convert to "% of Span per Rate-Period"
            Value = Convert::FractionTo<SignalBipolar>( _accumulatedPositionDelta * 100LL * _OneFullRatePeriodOfUpdates,
                                                        (int64_t)FieldValue::Span * _accumulatedDeltaTicks, true );
        }
    }
    else if ( _OneFullRatePeriodOfUpdates == _readFailureCount )
    {
        // Only come through here ONCE
        ++_readFailureCount;
        // Now counted as bung...
        Changed = true;
        Fault = true;
        Value = SignalBipolar::Error;
        Field = FieldValue::Error;
    }
    else
    {
        // Do nothing - we're still bung...
    }
}

void RateOfChangeAxis::AcknowledgeChanged()
{
    Axis::AcknowledgeChanged();
    if ( _pAxis != nullptr )
    {
        _pAxis->AcknowledgeChanged();
    }
    _accumulatedPositionDelta = 0;
    _accumulatedDeltaTicks = 0;
    Value = Fault ? Value
                  : SignalBipolar::FromConstant( 0 );
}
