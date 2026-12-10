/// Conversions between RPM, Torque, and Power at different points on an ideal Gearbox.
/// In this model a Gearbox has a Main Clutch that connects (or not) a Prime Mover (usually a Diesel Engine, but may be an Electric Machine) to the
/// Main Input Shaft. There is a Ratio between the Main Input Shaft and the Main Output Shaft, which is connected to the Jet
/// (or an Electric Machine that is then connected to a Jet). This Ratio may be different depending on what Gear the Gearbox is in.
/// There is optionally an Auxiliary Clutch that connects a PTO/PTI device (eg, Fire Pump, Generator, or Electric Machine) to
/// the Main Input Shaft. There is also a Ratio between the PTO/PTI device and the Main Input Shaft.
/// Both Ratios are combined to transfer RPM and Torque between the Main Output Shaft and the Auxiliary Shaft.
///

#pragma once

#include "PropulsionControlTypes.h"

// For all of these methods, 'gear' is used to determine which ratio to apply (Drive/Backflush)
// The Drive ratio will be used for ALL gearbox states apart from Backflush (including Neutral!)
// These functions aren't intended to answer the question "how fast is the jet shaft spinning",
// just to convert from one reference point to another
namespace AVX3::GearboxMechanics
{
    InputShaftRPM InputShaftFromJetShaftRPM( JetShaftRPM rpm, HamJet::Types::HJTypes::GearboxState gear );

    InputShaftRPMBipolar InputShaftFromJetShaftRPM( JetShaftRPMBipolar rpm, HamJet::Types::HJTypes::GearboxState gear );

    // Converts a JetShaft RPM back into an InputShaft RPM for directly coupled (no-gearbox) case.
    InputShaftRPM DirectlyCoupledInputShaftFromJetShaftRPM( JetShaftRPM rpm );

    JetShaftRPM JetShaftFromInputShaftRPM( InputShaftRPM rpm, HamJet::Types::HJTypes::GearboxState gear );

    // Preserves the sign of the input, whatever the gear
    // We expect that the Electric Machine RPM will never be negative if a backflush gear is fitted, but we leave
    // it up to the caller to enforce that
    JetShaftRPMBipolar JetShaftFromInputShaftRPM( InputShaftRPMBipolar rpm, HamJet::Types::HJTypes::GearboxState gear );

    // Preserves the sign of the input, whatever the gear
    JetShaftRPMBipolar JetShaftFromAuxiliaryShaftRPM( AuxiliaryShaftRPMBipolar rpm,
                                                      HamJet::Types::HJTypes::GearboxState gear );

    // Inputs and outputs are always positive, whatever the gear
    JetShaftRPM JetShaftFromAuxiliaryShaftRPM( AuxiliaryShaftRPM rpm,
                                               HamJet::Types::HJTypes::GearboxState gear );

    // Preserves the sign of the input, whatever the gear
    AuxiliaryShaftRPMBipolar AuxiliaryShaftFromJetShaftRPM( JetShaftRPMBipolar rpm,
                                                            HamJet::Types::HJTypes::GearboxState gear );

    HamJet::Types::HJTypes::TorqueBipolar JetShaftFromAuxiliaryShaftTorque( HamJet::Types::HJTypes::TorqueBipolar torque,
                                                                            HamJet::Types::HJTypes::GearboxState gear );

    HamJet::Types::HJTypes::TorqueBipolar AuxiliaryShaftFromJetShaftTorque( HamJet::Types::HJTypes::TorqueBipolar torque,
                                                                            HamJet::Types::HJTypes::GearboxState gear );

}