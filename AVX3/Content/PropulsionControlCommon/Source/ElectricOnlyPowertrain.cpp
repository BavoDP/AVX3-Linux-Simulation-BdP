/// A model of an Electric-Only Hybrid Powertrain.
/// Maps Jet Shaft RPM and Shaft Engagement Demands to the actual Outputs.
///

#include "GearboxMechanics.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HJDataUtilities/Utilities.h"

#include "EngineStateManager.h"
#include "GearboxManager.h"
#include "GearboxMechanics.h"
#include "PropulsionControlParameters.h"

#include "ElectricOnlyPowertrain.h"

using namespace AVX3;
using namespace AVX3::PropulsionControl;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;

ElectricOnlyPowertrain::ElectricOnlyPowertrain()
  : _electricTransmission{ PropulsionControlParameters::ElectricMachineCoupling() == HJTypes::ElectricMachineCoupling::Gearbox },
    _throttleOutput{ PercentageUnipolar::Error },
    _jetShaftOutput{ HJTypes::RPM::Unknown },
    _physicalGearboxOutput{ GearboxState::NotFitted },
    _gearForRatio{ GearboxState::NotFitted }
{
}

void ElectricOnlyPowertrain::UpdateElectricMachineFeedback( ElectricMachineMode mode, RPMBipolar rpm, PowerUltraHighBipolar power )
{
    _feedback.ElectricMachineMode = mode;
    _feedback.ElectricMachineRPM = rpm;
    _feedback.ElectricMachinePower = power;
}

void ElectricOnlyPowertrain::UpdateJetShaftFeedback( JetShaftRPM rpm )
{
    _feedback.JetShaftRPM = rpm;
}

void ElectricOnlyPowertrain::Update( JetShaftRPM rpmOutput,
                                     GearboxState shaftEngagementOutput,
                                     JetShaftRPM inGearRPMThreshold, bool ztesHasBeenActiveRecently )
{
    const bool useGearboxBackflush = PropulsionControlParameters::GearboxBackflushIsFitted();
    const auto currentGear = GearboxManager::Gear();
    const auto output = _electricTransmission.Update( { rpmOutput.Value, shaftEngagementOutput },
                                                        {
                                                            JetShaftEquivalentElectricMachineRPMFeedback().Value,
                                                            currentGear,
                                                            // Auxiliary clutch not supported for Electric-Only
                                                            Discrete::NotFitted
                                                        },
                                                      _feedback.ElectricMachineMode,
                                                      inGearRPMThreshold.Value,
                                                      JetShaftEquivalentGearboxEngageRPMBounds(),
                                                      JetShaftEquivalentGearboxDisengageRPMBounds(),
                                                      useGearboxBackflush,
                                                      ztesHasBeenActiveRecently );
    _jetShaftOutput = JetShaftRPM { Convert::Abs<RPM>( output.RPM ) };
    _throttleOutput = JetMechanics::ShaftRPMToLinearThrottle( _jetShaftOutput );
    _physicalGearboxOutput = output.PhysicalGearbox;

    // If we're already in gear, we should use the gear we're in for determining which ratio to use (even if disengaging)
    // If we're in Neutral, we should use the gear we want to be in
    _gearForRatio = ( ( currentGear == GearboxState::Drive ) || ( currentGear == GearboxState::Backflush ) ) ? currentGear : shaftEngagementOutput;

    if ( !IsInRange( output.RPM ) ||
         ( ( output.RPM == Zero<HJTypes::RPMBipolar> ) && !ztesHasBeenActiveRecently ) )
    {
        // If we're demanding zero RPM (or an invalid value), turn the Electric Machine off.
        // Although Jussi at Danfoss indicated it is OK to hold the EM at zero RPM for prolonged periods, Danfoss
        // also indicated that they expect there to be an operator control that turns the Electric Machine on and off
        // rather than just running it the whole time the control system is powered.
        // So we turn off when the RPM demand is zero, apart from when we are in Zero Thrust Electric Stop.
        // This will pretty much equate to whenever the shaft engagement demand is neutral, but using RPM here rather than the
        // demand avoids having to worry about cases where we have to hold the RPM high to disengage a gearbox (after the shaft engagement is neutral),
        // and means we can ramp the demand down to zero RPM rather than just turning it off immediately (though we don't do that yet).
        // We don't turn off the Electric Machine if we are in Zero Thrust Electric Stop, as that is intended to be a temporary stop from
        // which we need to be able to spin back up as quickly as possible.
        _electricMachine.TurnOff();
    }
    else
    {
        PowerUltraHighBipolar powerOutput = JetMechanics::JetShaftPowerAtRPM( _jetShaftOutput, _gearForRatio );
        _electricMachine.Set( JetShaftRPMToElectricMachine( JetShaftRPMBipolar{ output.RPM }, _gearForRatio ), powerOutput );
    }
    _feedback.ShaftEngagement = output.ShaftEngagement;
}

void ElectricOnlyPowertrain::Disengage()
{
    _throttleOutput = LinearThrottle{ Zero<PercentageUnipolar> };
    if ( PropulsionControlParameters::ElectricMachineCoupling() == HJTypes::ElectricMachineCoupling::Gearbox )
    {
        _physicalGearboxOutput = GearboxState::Neutral;
    }
    else
    {
        _physicalGearboxOutput = GearboxState::NotFitted;
    }
    _electricMachine.TurnOff();
    _feedback.ShaftEngagement = GearboxState::Neutral;
}

bool PropulsionControl::ElectricOnlyPowertrain::ShiftWouldBeInhibited() const
{
    return _electricTransmission.PhysicalGearboxIsFitted() ? GearboxManager::ShiftInhibited( GearboxState::Unknown )
                                                           : _electricTransmission.ShiftWouldBeInhibited();
}

JetShaftRPMBipolar ElectricOnlyPowertrain::JetShaftEquivalentElectricMachineRPMFeedback() const
{
    if ( PropulsionControlParameters::ElectricMachineCoupling() == HJTypes::ElectricMachineCoupling::Gearbox )
    {
        return GearboxMechanics::JetShaftFromInputShaftRPM( InputShaftRPMBipolar{ _feedback.ElectricMachineRPM }, _gearForRatio );
    }
    else
    {
        return JetShaftRPMBipolar{ _feedback.ElectricMachineRPM };
    }
}

RPMBipolar AVX3::PropulsionControl::ElectricOnlyPowertrain::JetShaftRPMToElectricMachine( JetShaftRPMBipolar rpm, GearboxState gear ) const
{
    if ( PropulsionControlParameters::ElectricMachineCoupling() == HJTypes::ElectricMachineCoupling::Gearbox )
    {
        return GearboxMechanics::InputShaftFromJetShaftRPM( rpm, gear ).Value;
    }
    else
    {
        return rpm.Value;
    }
}

Bounds<RPM> ElectricOnlyPowertrain::JetShaftEquivalentGearboxEngageRPMBounds() const
{
    if ( PropulsionControlParameters::ElectricMachineCoupling() == HJTypes::ElectricMachineCoupling::Gearbox )
    {
        // PENDING - Parametrise this as a minimum and maximum engage RPM like for Electric PTI in Parallel Hybrid?
        const auto idleRPM = PropulsionControlParameters::IdleRPM().Value;
        const auto maximumRPM = PropulsionControlParameters::MaximumRPM().Value;
        const auto maximumEngageRPM = Convert::ScaleTo<HJTypes::RPM>( PropulsionControlParameters::ThrottleOutputEngageLimit().Value, idleRPM, maximumRPM );
        // PENDING - Parameter for tolerance
        constexpr auto tolerance = Convert::ConstantTo<RPM>( 50 );
        return Bounds<RPM>( idleRPM, maximumEngageRPM, tolerance );
    }
    return {};
}


Bounds<RPM> ElectricOnlyPowertrain::JetShaftEquivalentGearboxDisengageRPMBounds() const
{
    if ( PropulsionControlParameters::ElectricMachineCoupling() == HJTypes::ElectricMachineCoupling::Gearbox )
    {
        // PENDING - Parametrise this as a minimum and maximum engage RPM like for Electric PTI in Parallel Hybrid?
        const auto idleRPM = PropulsionControlParameters::IdleRPM().Value;
        const auto maximumRPM = PropulsionControlParameters::MaximumRPM().Value;
        const auto maximumDisengageRPM = Convert::ScaleTo<HJTypes::RPM>( PropulsionControlParameters::ThrottleOutputDisengageLimit().Value, idleRPM, maximumRPM );
        // PENDING - Parameter for tolerance
        constexpr auto tolerance = Convert::ConstantTo<RPM>( 50 );
        return Bounds<RPM>( idleRPM, maximumDisengageRPM, tolerance );
    }
    return {};
}


