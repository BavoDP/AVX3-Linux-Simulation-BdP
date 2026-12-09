/// An axis of control input
///

#pragma once

// Includes
#include "HJTypes/Types.h"


// Types
namespace AVX3
{

// Calibration for Field Value-based Axes
//
struct AxisCalibration
{
public:
    AxisCalibration() = default;

    AxisCalibration( HamJet::Types::HJTypes::FieldValue fieldLow,
                     HamJet::Types::HJTypes::SignalBipolar valueLow,
                     HamJet::Types::HJTypes::FieldValue fieldMid,
                     HamJet::Types::HJTypes::SignalBipolar valueMid,
                     HamJet::Types::HJTypes::FieldValue fieldHigh,
                     HamJet::Types::HJTypes::SignalBipolar valueHigh ) :
        FieldLow( fieldLow ),
        ValueLow( valueLow ),
        FieldMid( fieldMid ),
        ValueMid( valueMid ),
        FieldHigh( fieldHigh ),
        ValueHigh( valueHigh )
    {
        DetermineStatus();
    }

    AxisCalibration( HamJet::Types::HJTypes::FieldValue fieldLow,
                     HamJet::Types::HJTypes::SignalBipolar valueLow,
                     HamJet::Types::HJTypes::FieldValue fieldHigh,
                     HamJet::Types::HJTypes::SignalBipolar valueHigh ) :
        FieldLow( fieldLow ),
        ValueLow( valueLow ),
        FieldHigh( fieldHigh ),
        ValueHigh( valueHigh )
    {
        DetermineStatus();
    }

    // Since the fields are public, they can be manually updated. So we make this public to allow the Status to be updated
    // after doing that...
    void DetermineStatus();

    HamJet::Types::HJTypes::Discrete Status() const { return _status; }
    bool IsThreePoint() const { return _isThreePoint; }

    // We always allow for three calibration points - but using 2 is fine.
    HamJet::Types::HJTypes::FieldValue FieldLow = HamJet::Types::HJTypes::FieldValue::NotFitted;
    HamJet::Types::HJTypes::SignalBipolar ValueLow = HamJet::Types::HJTypes::SignalBipolar::NotFitted;
    HamJet::Types::HJTypes::FieldValue FieldMid = HamJet::Types::HJTypes::FieldValue::NotFitted;
    HamJet::Types::HJTypes::SignalBipolar ValueMid = HamJet::Types::HJTypes::SignalBipolar::NotFitted;
    HamJet::Types::HJTypes::FieldValue FieldHigh = HamJet::Types::HJTypes::FieldValue::NotFitted;
    HamJet::Types::HJTypes::SignalBipolar ValueHigh = HamJet::Types::HJTypes::SignalBipolar::NotFitted;

private:
    HamJet::Types::HJTypes::Discrete _status = HamJet::Types::HJTypes::Discrete::NotFitted;
    bool _isThreePoint = false;
};


class Axis
{
public:
    Axis() :
        Value( HamJet::Types::HJTypes::SignalBipolar::NotFitted ),
        Field( HamJet::Types::HJTypes::FieldValue::NotFitted ),
        Changed(false), Fault(false), OOR(false), OverLimit(false)
    { }

    /// Reads the underlying hardware for the axis
    /// Not abstract so that a 'do nothing' Axis can exist where required
    ///
    virtual void Read() {};

    /// Updates the Value of the axis based on the last reading of the hardware
    /// Handles errors and calibration, and sets the Changed flag.
    /// Not abstract so that a 'do nothing' Axis can exist where required
    ///
    virtual void Update() {};

    /// Sets the axis to a specific value
    /// Not abstract so that a 'do nothing' Axis can exist where required
    ///
    virtual void Set( HamJet::Types::HJTypes::SignalBipolar value ) { (void)value; }

    /// Resets the Changed flag
    ///
    virtual void AcknowledgeChanged() { Changed = false; }

    /// The current value.
    ///
    HamJet::Types::HJTypes::SignalBipolar Value;

    /// The current raw field value.
    /// Public for diagnostics.
    ///
    HamJet::Types::HJTypes::FieldValue Field;

    bool Changed;
    bool Fault;
    bool OOR;
    bool OverLimit;
};

}
