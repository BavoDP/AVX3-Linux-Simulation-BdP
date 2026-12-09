/// Conversions between RPM, Torque, and Power at different points on an ideal Gearbox.
/// In this model a Gearbox has a Main Clutch that connects (or not) an external device (usually a Diesel Engine) to the
/// Main Input Shaft. There is a Ratio between the Main Input Shaft and the Main Output Shaft, which is connected to the Jet
/// (or an Electric Machine that is then connected to a Jet). This Ratio may be different depending on what Gear the Gearbox is in.
/// There is optionally an Auxiliary Clutch that connects a PTO/PTI device (eg, Fire Pump, Generator, or Electric Machine) to
/// the Main Input Shaft. There is also a Ratio between the PTO/PTI device and the Main Input Shaft.
/// Both Ratios are combined to transfer RPM and Torque between the Main Output Shaft and the Auxiliary Shaft.
///

#include "GearboxMechanics.h"
#include "PropulsionControlParameters.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

namespace
{
    HJTypes::RatioHigh GearboxRatio( HJTypes::GearboxState gear )
    {
        // Use the drive ratio in all cases apart from backflush
        // Note that this includes Neutral... this method isn't intended to answer the question "how fast is the jet shaft spinning",
        // just to convert from one scale to the other
        // For example a 0.8 GB Ratio means the jet shaft spins 1/0.8 (1.25) times the speed of the Engine
        return ( gear != HJTypes::GearboxState::Backflush ) ? PropulsionControlParameters::GearboxDriveRatio() :
                                                              PropulsionControlParameters::GearboxBackflushRatio();
        // PENDING: FiFi: Consider GearboxDriveHighRatio()??? Does this need to handle that???
    }
}

InputShaftRPM GearboxMechanics::InputShaftFromJetShaftRPM( JetShaftRPM rpm, HJTypes::GearboxState gear )
{
    return InputShaftRPM{ Convert::MultiplyByRatio( rpm.Value, GearboxRatio( gear ) ) };
}

InputShaftRPMBipolar GearboxMechanics::InputShaftFromJetShaftRPM( JetShaftRPMBipolar rpm, HJTypes::GearboxState gear )
{
    return InputShaftRPMBipolar{ Convert::MultiplyByRatio( rpm.Value, GearboxRatio( gear ) ) };
}

InputShaftRPM GearboxMechanics::DirectlyCoupledInputShaftFromJetShaftRPM( JetShaftRPM rpm )
{
    _DEBUG_ASSERT_( !PropulsionControlParameters::GearboxInterfaceIsFitted() );
    return InputShaftRPM{ rpm.Value };
}

JetShaftRPM GearboxMechanics::JetShaftFromInputShaftRPM( InputShaftRPM rpm, HJTypes::GearboxState gear )
{
    return JetShaftRPM{ Convert::DivideByRatio( rpm.Value, GearboxRatio( gear ) ) };
}

JetShaftRPMBipolar GearboxMechanics::JetShaftFromInputShaftRPM( InputShaftRPMBipolar rpm, HJTypes::GearboxState gear )
{
    return JetShaftRPMBipolar{ Convert::DivideByRatio( rpm.Value, GearboxRatio( gear ) ) };
}

JetShaftRPMBipolar GearboxMechanics::JetShaftFromAuxiliaryShaftRPM( AuxiliaryShaftRPMBipolar rpm, HJTypes::GearboxState gear )
{
    return JetShaftRPMBipolar
    {
        Convert::DivideByRatios( rpm.Value, GearboxRatio( gear ), PropulsionControlParameters::GearboxAuxiliaryRatio() )
    };
}

JetShaftRPM GearboxMechanics::JetShaftFromAuxiliaryShaftRPM( AuxiliaryShaftRPM rpm, HamJet::Types::HJTypes::GearboxState gear )
{
    return JetShaftRPM
    {
        Convert::DivideByRatios( rpm.Value, GearboxRatio( gear ), PropulsionControlParameters::GearboxAuxiliaryRatio() )
    };
}

AuxiliaryShaftRPMBipolar GearboxMechanics::AuxiliaryShaftFromJetShaftRPM( JetShaftRPMBipolar rpm, HJTypes::GearboxState gear )
{
    return AuxiliaryShaftRPMBipolar
    {
        Convert::MultiplyByRatios( rpm.Value, GearboxRatio( gear ), PropulsionControlParameters::GearboxAuxiliaryRatio() )
    };
}

HJTypes::TorqueBipolar GearboxMechanics::JetShaftFromAuxiliaryShaftTorque( HJTypes::TorqueBipolar torque, HJTypes::GearboxState gear )
{
    return Convert::MultiplyByRatios( torque, GearboxRatio( gear ), PropulsionControlParameters::GearboxAuxiliaryRatio() );
}

HJTypes::TorqueBipolar GearboxMechanics::AuxiliaryShaftFromJetShaftTorque( HJTypes::TorqueBipolar torque, HJTypes::GearboxState gear )
{
    return Convert::DivideByRatios( torque, GearboxRatio( gear ), PropulsionControlParameters::GearboxAuxiliaryRatio() );
}
