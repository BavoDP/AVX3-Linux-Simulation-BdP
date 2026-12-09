/// An axis of control input
///

#include "Axis.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


// Field Value-based Axis calibration

void AxisCalibration::DetermineStatus()
{
    _isThreePoint = ( FieldMid != FieldValue::NotFitted ) && ( ValueMid != SignalBipolar::NotFitted );

    if ( ( FieldValue::NotFitted == FieldLow ) && ( SignalBipolar::NotFitted == ValueLow ) &&
         ( FieldValue::NotFitted == FieldMid ) && ( SignalBipolar::NotFitted == ValueMid ) &&
         ( FieldValue::NotFitted == FieldHigh ) && ( SignalBipolar::NotFitted == ValueHigh ) )
    {
        _status = Discrete::NotFitted;
    }
    else if ( !IsInRange( FieldLow ) || !IsInRange( ValueLow ) ||
              ( _isThreePoint && ( !IsInRange( FieldMid ) || !IsInRange( ValueMid ) ) ) ||
              !IsInRange( FieldHigh ) || !IsInRange( ValueHigh ) )
    {
        _status = Discrete::Error;
    }
    else
    {
        // These checks are to avoid potential divide-by-zero errors in 3-point Calibrations later
        _DEBUG_ASSERT_INFO_( !_isThreePoint || ( ValueMid != ValueLow ), "Invalid 3-Point Calibration: Mid must not equal Low!" );
        _DEBUG_ASSERT_INFO_( !_isThreePoint || ( ValueHigh != ValueMid ), "Invalid 3-Point Calibration: Mid must not equal High!" );

        if ( ( !_isThreePoint || ( ValueMid != ValueLow ) ) &&
             ( !_isThreePoint || ( ValueHigh != ValueMid ) ) )
        {
            // All is well...
            _status = Discrete::On;
        }
        else
        {
            // That's a Nope...
            _status = Discrete::Error;
        }
    }
}
