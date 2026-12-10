/// A model of a Parallel Hybrid Powertrain.
/// Maps Jet Shaft RPM, Gear, and optionally Generation load or Boost torque Demands to the actual Outputs,
/// as well as providing the ability to hand-over between Propulsion Line Power Modes.
/// It is composed of a mix of models of real, physical outputs such as the Internal Combustion Powertrain and Electric Machine,
/// as well as intermediate components that model the desired behaviour such as the Electric Transmission and Generation/Boost Clutches.
///

#include "ParallelHybridPowertrain.h"
#include "PropulsionControlParameters.h"
#include "EngineStateManager.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HamRTime/Physics/Physics.h"
#include "HJDataUtilities/Utilities.h"

using namespace AVX3;
using namespace AVX3::PropulsionControl;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;

namespace
{
    /// Convert a set of Bounds given at the Auxiliary Shaft to Jet Shaft RPMs
    Bounds<RPM> BoundsAtJetShaft( AuxiliaryShaftRPM minimum,
                                  AuxiliaryShaftRPM maximum,
                                  AuxiliaryShaftRPM tolerance )
    {
        // PENDING: Auxiliary Clutch Hybrid with Backflush. For now, Drive only.
        // There is a NRC check against this.
        return
        {
            GearboxMechanics::JetShaftFromAuxiliaryShaftRPM( minimum, GearboxState::Drive ).Value,
            GearboxMechanics::JetShaftFromAuxiliaryShaftRPM( maximum, GearboxState::Drive ).Value,
            GearboxMechanics::JetShaftFromAuxiliaryShaftRPM( tolerance, GearboxState::Drive ).Value,
        };
    }

    TorqueBipolar TorqueAtRPM( float rpm, const PowerCurve& powerCurve )
    {
        float power = 0.0f;
        ErrorNo result = powerCurve.YFromX( rpm, power );
        if ( result == ErrorOK )
        {
            // Note - power is in Watts
            const float torque = HamJet::RTE::Physics::ToTorque( rpm, power );
            return Convert::FloatTo<TorqueBipolar>( torque );
        }
        return TorqueBipolar::Error;
    }

    TorqueBipolar DetermineBoostTorque( JetShaftRPM output, JetShaftRPM feedback, const PropulsionControl::PowerCurve& powerCurve )
    {
        // Take the maximum torque to avoid dropping load onto an under-boosted engine at high RPM,
        // even on a transient, when going to a low RPM. This shouldn't really have any effect as
        // the slew rates on boost should handle this for us. But it allows us to guarantee we
        // will never operate the engine above its torque curve.
        // This will still allow "over-boosting" and potentially even motoring at low RPM when going to a high RPM.
        // But we think this is OK. It happens on prop boats going down waves after all...
        // This is effectively the inverse of the logic for Generation.
        const auto idealBoost = TorqueAtRPM( Convert::ToFloat( output.Value ), powerCurve );
        const auto minimumBoost = TorqueAtRPM( Convert::ToFloat( feedback.Value ), powerCurve );
        if ( IsInRange( idealBoost ) && IsInRange( minimumBoost ) )
        {
            return Max( idealBoost, minimumBoost );
        }
        return TorqueBipolar::NotFitted;
    }
}

ParallelHybridPowertrain::ParallelHybridPowertrain( ElectricMachineCoupling coupling )
    : _throttleOutput{ HamJet::Types::HJTypes::PercentageUnipolar::Error },
    _jetShaftOutput{ HJTypes::RPM::Unknown }
{
    // We should not be able to change this configuration while Engaged
    // (the PCU should not be Stoppable with the Aux Clutch Engaged).
    _DEBUG_ASSERT_( !( _auxiliaryClutch.has_value() && ( _auxiliaryClutch.value().Output != Discrete::On ) ) );
    // Parallel Hybrid only supports direct or auxiliary-clutch couplings. We expect Node Record checks to enforce this for us.
    _DEBUG_ASSERT_( coupling == ElectricMachineCoupling::Direct || coupling == ElectricMachineCoupling::AuxiliaryClutch );

    if ( coupling == ElectricMachineCoupling::AuxiliaryClutch )
    {
        // We'll need one of these... a fresh emplace will overwrite any existing value,
        // which will reset the state to Disengaged... but we should already be Disengaged.
        _auxiliaryClutch.emplace();
    }
    else
    {
        // Get rid of the Aux Clutch, if we have one
        _auxiliaryClutch.reset();
    }
}

bool ParallelHybridPowertrain::HasElectricMachineAuxiliaryClutch() const
{
    return _auxiliaryClutch.has_value();
}

void ParallelHybridPowertrain::UpdateElectricMachineFeedback( ElectricMachineMode mode,
                                                              RPMBipolar rpm,
                                                              TorqueBipolar torque,
                                                              PowerUltraHighBipolar power )
{
    _feedback.ElectricMachineMode = mode;
    _feedback.ElectricMachineRPM = rpm;
    _feedback.ElectricMachineTorque = torque;
    _feedback.ElectricMachinePower = power;
}

void ParallelHybridPowertrain::UpdateInternalCombustionFeedback( EngineRPM rpm )
{
    _feedback.InternalCombustionRPM = rpm;
}

void ParallelHybridPowertrain::UpdateJetShaftFeedback( JetShaftRPM rpm )
{
    _feedback.JetShaftRPM = rpm;
}

PowertrainStatus ParallelHybridPowertrain::UpdateElectric( JetShaftRPM rpmOutput,
                                                           GearboxState shaftEngagementOutput,
                                                           JetShaftRPM inGearRPMThreshold,
                                                           bool forceFeedbackDriveIfDemandingDrive )
{
    _plastBoostPowerCurve = nullptr;

    _throttleOutput = JetMechanics::ShaftRPMToLinearThrottle( rpmOutput );

    // Disengage Boost:
    {
        const auto status = EnsureBoostClutchIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    // Disengage Generation:
    {
        const auto status = EnsureGenerationClutchIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    const auto electric = _electricTransmission.Engage( { rpmOutput.Value, shaftEngagementOutput },
                                                        {
                                                            JetShaftEquivalentElectricMachineRPMFeedback().Value,
                                                            GearboxManager::Gear(),
                                                            ElectricMachineAuxiliaryClutchFeedback()
                                                        },
                                                        _feedback.ElectricMachineMode,
                                                        inGearRPMThreshold.Value,
                                                        JetShaftEquivalentAuxiliaryClutchPTIEngageRPMBounds(),
                                                        JetShaftEquivalentAuxiliaryClutchPTIDisengageRPMBounds(),
                                                        forceFeedbackDriveIfDemandingDrive );
    Update( electric );
    return _electricTransmission.Status();
}

PowertrainStatus ParallelHybridPowertrain::UpdateDiesel( JetShaftRPM rpmOutput,
                                                         GearboxState shaftEngagementOutput )
{
    _plastBoostPowerCurve = nullptr;

    _throttleOutput = JetMechanics::ShaftRPMToLinearThrottle( rpmOutput );

    // Disengage Electric:
    {
        const auto status = EnsureElectricTransmissionIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    // Disengage Boost:
    {
        const auto status = EnsureBoostClutchIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    // Disengage Generation:
    {
        const auto status = EnsureGenerationClutchIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    Update( rpmOutput, shaftEngagementOutput );
    return PowertrainStatus::Ready;
}

PowertrainStatus ParallelHybridPowertrain::UpdateGeneration( JetShaftRPM rpmOutput,
                                                             GearboxState shaftEngagementOutput,
                                                             PowerUltraHighBipolar generationPower )
{
    _plastBoostPowerCurve = nullptr;

    _throttleOutput = JetMechanics::ShaftRPMToLinearThrottle( rpmOutput );
    // Disengage Electric:
    {
        const auto status = EnsureElectricTransmissionIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    // Disengage Boost:
    {
        const auto status = EnsureBoostClutchIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    const auto engageBounds = EngageGenerationJetShaftRPMBounds();
    const auto disengageBounds = DisengageGenerationJetShaftRPMBounds();
    const auto generation = _generationClutch.Engage( { generationPower, shaftEngagementOutput },
                                                      {
                                                          JetShaftEquivalentElectricMachinePowerFeedback(),
                                                          GearboxManager::Gear(),
                                                          ElectricMachineAuxiliaryClutchFeedback()
                                                      },
                                                      PropulsionControlParameters::GenerationIsDisengagedThreshold(),
                                                      _feedback.ElectricMachineMode,
                                                      engageBounds.IsBounded( _feedback.JetShaftRPM.Value ),
                                                      disengageBounds.IsBounded( _feedback.JetShaftRPM.Value )
                                                    );
    Update( rpmOutput, generation );
    return _generationClutch.Status();
}

PowertrainStatus ParallelHybridPowertrain::UpdateBoost( JetShaftRPM rpmOutput,
                                                        GearboxState shaftEngagementOutput,
                                                        const PowerCurve& powerCurve )
{
    _plastBoostPowerCurve = &powerCurve;

    _throttleOutput = JetMechanics::ShaftRPMToLinearThrottle( rpmOutput );

    // Disengage Electric:
    {
        const auto status = EnsureElectricTransmissionIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    // Disengage Generation:
    {
        const auto status = EnsureGenerationClutchIsDisengaged( rpmOutput, shaftEngagementOutput );
        if ( status != PowertrainStatus::Ready )
        {
            return status;
        }
    }

    TorqueBipolar boostTorque = DetermineBoostTorque( rpmOutput, SelectedJetShaftRPMFeedback(), powerCurve );

    const auto boost = _boostClutch.Engage( { boostTorque, shaftEngagementOutput },
                                            {
                                                JetShaftEquivalentElectricMachineTorqueFeedback(),
                                                GearboxManager::Gear(),
                                                ElectricMachineAuxiliaryClutchFeedback(),
                                            },
                                            PropulsionControlParameters::BoostIsDisengagedThreshold(),
                                            _feedback.ElectricMachineMode,
                                            // PENDING: Boost Auxiliary Clutch engage/disengage limits
                                            false,
                                            false
                                           );
    Update( rpmOutput, boost );
    return _boostClutch.Status();
}

PowertrainStatus ParallelHybridPowertrain::HandoverDieselToElectric( JetShaftRPM rpmOutput,
                                                                     JetShaftRPM matchRPM,
                                                                     GearboxState shaftEngagementOutput,
                                                                     JetShaftRPM inGearRPMThreshold,
                                                                     TorqueBipolar matchedJetShaftTorqueTolerance )
{
    if ( _auxiliaryClutch.has_value() )
    {
        // PENDING: Implement. This is guarded by a Node Record Content check.
        return PowertrainStatus::Invalid;
    }
    else
    {
        /// Engage the Electric Gearbox Emulator and disengage the physical Gearbox
        /// Diesel to Electric
        /// Generation to Electric
        /// Boost to Electric

        // Note - we expect the caller to take care of ramping down RPM to the maximum Electric RPM,
        // and for telling us when the ramp is complete. We start the handover even while this is going on so that we
        // can ensure the Generation clutch is disengaged.

        Trace::WriteLine( "%s: Handover Diesel to Electric, RPM Output: %u",
                          __FUNCTION__, rpmOutput );

        auto status = EnsureGenerationClutchIsDisengaged( rpmOutput, shaftEngagementOutput );

        // Match the torque to completely de-load the Diesel (and Gearbox), and once matched, disengage the gearbox
        // We use the lower of the rpmOutput and the match RPM here because we use this while the RPM is ramping down
        // (unless we're coming from boost) and we don't want to put in more torque than we'll need at the match point,
        // but if we've been limited due to some other reason just use the torque at that RPM.
        // We use output rather than the feedback because as when the EM starts to take the load the diesel engine
        // will likely spin up a bit - the throttle controller will take care of this, and the worst thing to do is add yet more torque!
        // Note that if the RPM is negative, we set the torque to Error.
        // This will never engage the boost clutch, which is much better than treating the backflush RPM as forward RPM!
        auto matchTorque = ( matchRPM.Value >= 0 && rpmOutput.Value > 0 ) ?
            JetMechanics::JetShaftTorqueAtRPM( Min( matchRPM, rpmOutput ) ) :
            TorqueBipolar::Error;


        if ( status != PowertrainStatus::Ready )
        {
            // Wait for the Generation Clutch to disengage before proceeding
        }
        else if ( rpmOutput.Value > matchRPM.Value )
        {
            // Wait for the throttle ramp to complete before proceeding
            status = PowertrainStatus::WaitingForThrottleRamp;

            // We can start engaging the Boost Clutch and ramping up the torque though.

            // When coming from Boost, we need to follow the power curve as we ramp down to avoid overloading the
            // engine during the ramp, but don't ever drop below the matchTorque (to avoid ramping down then back up).
            // When coming from Diesel or Generation, _plastBoostPowerCurve will be nullptr, so we just use the matchTorque.
            TorqueBipolar curveTorque = ( _plastBoostPowerCurve != nullptr ) ?
                                        DetermineBoostTorque( rpmOutput, SelectedJetShaftRPMFeedback(), *_plastBoostPowerCurve ) :
                                        Zero<TorqueBipolar>;

            TorqueBipolar rampTorque = Max( matchTorque, curveTorque );


            const auto boost = _boostClutch.Engage( { rampTorque, shaftEngagementOutput },
                                                    {
                                                        JetShaftEquivalentElectricMachineTorqueFeedback(),
                                                        GearboxManager::Gear(),
                                                        ElectricMachineAuxiliaryClutchFeedback()
                                                    },
                                                    PropulsionControlParameters::BoostIsDisengagedThreshold(),
                                                    _feedback.ElectricMachineMode,
                                                    // PENDING: Boost Auxiliary Clutch engage/disengage limits
                                                    false,
                                                    false
                                                  );

            Update( rpmOutput, boost );
        }
        else if ( GearboxManager::Gear() != GearboxState::Neutral )
        {
            // Wait until the Gearbox is disengaged before driving in RPM mode
            auto match = _boostClutch.Engage( { matchTorque, shaftEngagementOutput },
                                              {
                                                  JetShaftEquivalentElectricMachineTorqueFeedback(),
                                                  GearboxManager::Gear(),
                                                  ElectricMachineAuxiliaryClutchFeedback()
                                              },
                                              PropulsionControlParameters::BoostIsDisengagedThreshold(),
                                              _feedback.ElectricMachineMode,
                                               // PENDING: Boost Auxiliary Clutch engage/disengage limits
                                               false,
                                               false
                                             );

            if ( _boostClutch.IsEngaged() )
            {
                if ( IsWithinTolerance( JetShaftEquivalentElectricMachineTorqueFeedback(), matchTorque, matchedJetShaftTorqueTolerance ) )
                {
                    // Go to Neutral now
                    match.PhysicalGearbox = GearboxState::Neutral;
                    status = PowertrainStatus::WaitingForGearboxDisengagement;
                }
                else
                {
                    // Boost clutch is engaged, but we're still waiting for the torque match
                    status = PowertrainStatus::WaitingForElectricMachine;
                }
            }
            else
            {
                status = _boostClutch.Status();
            }
            Update( rpmOutput, match );
        }
        else
        {
            // Not using EnsureBoostClutchIsDisengaged as we want to break the rules a little
            // We want to go to RPM control in Neutral WITHOUT spinning down Boost first.
            _boostClutch.DisengageImmediately();

            const auto electric = _electricTransmission.Engage( { rpmOutput.Value, shaftEngagementOutput },
                                                                {
                                                                    JetShaftEquivalentElectricMachineRPMFeedback().Value,
                                                                    GearboxManager::Gear(),
                                                                    ElectricMachineAuxiliaryClutchFeedback()
                                                                },
                                                                _feedback.ElectricMachineMode,
                                                                inGearRPMThreshold.Value,
                                                                JetShaftEquivalentAuxiliaryClutchPTIEngageRPMBounds(),
                                                                JetShaftEquivalentAuxiliaryClutchPTIDisengageRPMBounds(),
                                                                // No ZTES during a handover
                                                                false );
            Update( electric );
            // Once the Electric Gearbox is Engaged (which requires the physical gearbox to be in Neutral) we are ready to go to UpdateElectric.
            status = _electricTransmission.Status();
        }

        // Continue to fake the gearbox feedback during the handover
        // to prevent transiently flashing N
        _feedback.ShaftEngagement = shaftEngagementOutput;

        return status;
    }
}

PowertrainStatus ParallelHybridPowertrain::HandoverDieselToElectricUnmatched( Protected<JetShaftRPM> rpmOutput,
                                                                              GearboxState shaftEngagementOutput,
                                                                              JetShaftRPM inGearRPMThreshold,
                                                                              JetShaftRPM maximumHandoverRPM )
{
    /// Handover without matching torque by disengaging the physical Gearbox and then engage the Electric Transmission
    /// Diesel to Electric Unmatched
    /// Generation to Electric Unmatched (Phase 2)
    ///

    // Limit to the maximum handover RPM. This should be below the gearbox shift inhibit threshold - if it
    // isn't the gear shift will just be inhibited and the transition will fail.
    rpmOutput.AddLimit( maximumHandoverRPM );
    const auto rpm = rpmOutput.Limited();

    // PENDING - also apply the _handoverToElectricRPM ramp here?

    auto status = EnsureGenerationClutchIsDisengaged( rpm, shaftEngagementOutput );
    if ( status == PowertrainStatus::Ready )
    {
        // Update( electric ) will set the diesel to idle and disengage the gearbox.
        // The Electric Transmission will ensure it doesn't spin the Jet Shaft while the Gearbox is not in Neutral.
        // This allows the Electric Machine to be primed earlier in the case that there is an Auxiliary Clutch.
        const auto electric = _electricTransmission.Engage( { rpm.Value, shaftEngagementOutput },
                                                                {
                                                                    JetShaftEquivalentElectricMachineRPMFeedback().Value,
                                                                    GearboxManager::Gear(),
                                                                    ElectricMachineAuxiliaryClutchFeedback()
                                                                },
                                                            _feedback.ElectricMachineMode,
                                                            inGearRPMThreshold.Value,
                                                            JetShaftEquivalentAuxiliaryClutchPTIEngageRPMBounds(),
                                                            JetShaftEquivalentAuxiliaryClutchPTIDisengageRPMBounds(),
                                                             // No ZTES during a handover
                                                            false );
        Update( electric );
        status = _electricTransmission.Status();
    }

    // Continue to fake the gearbox feedback during the handover
    // to prevent transiently flashing N
    _feedback.ShaftEngagement = shaftEngagementOutput;

    return status;
}

PowertrainStatus ParallelHybridPowertrain::HandoverElectricToDiesel( Protected<JetShaftRPM> rpmOutput,
                                                                     GearboxState gearboxOutput,
                                                                     JetShaftRPM inGearRPMThreshold,
                                                                     JetShaftRPM maximumElectricRPM,
                                                                     TorqueBipolar matchedJetShaftTorqueTolerance )
{
    if ( _auxiliaryClutch.has_value() )
    {
        // PENDING: Implement. This is guarded by a Node Record Content check.
        return PowertrainStatus::Invalid;
    }
    else
    {
        /// Disengage the Electric Gearbox Emulator and engage the physical Gearbox
        /// Electric to Diesel
        /// Electric to Generation (Phase 1)
        /// Electric to Boost (Phase 1)

        if ( gearboxOutput == GearboxState::Neutral )
        {
            // Easy case - just disengage the electric transmission
            // It doesn't actually matter what RPM we pass here as we've already identified we don't have an auxiliary clutch,
            // the Electric Transmission will just spin to Zero.
            return EnsureElectricTransmissionIsDisengaged( rpmOutput.Limited(), gearboxOutput );
        }


        // Not using EnsureElectricClutchIsDisengaged or engaging the Boost clutch as
        // we want to switch to torque mode while the physical gearbox is still in neutral
        // Engaging the boost clutch immediately doesn't have the desired effect as it will
        // still spin the torque down to zero when it detects the gearbox isn't in Drive
        _electricTransmission.DisengageImmediately();

        // Limit RPM to maximum electric RPM
        rpmOutput.AddLimit( maximumElectricRPM );

        // Hard-coded to startRamp=true here, which in combination with the handover RPM output's rising edge start detection means
        // that a ramp will be started on the first call, and subsequent calls will just continue the ramp.
        // A new ramp will only start once this output is updated with startRamp=false in the UpdateElectric function, which should always
        // be called before we start a handover here. This also serves the purpose of keeping the start point of this ramp up to date when
        // not in use.
        auto dieselRPMOutput = _handoverToDieselRPM.UpdateAndGetRampedValue( rpmOutput, true );

        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "Handover E->D RPMOutput %u DieselRPMOutput %u",
                                                      (uint32_t)rpmOutput.Limited().Value, (uint32_t)dieselRPMOutput.Value );

        // Engage the gearbox once the electric-machine has spun up to the required
        // torque and the Gearbox Manager is indicating that the shift won't be
        // inhibited (which will happen when the shaft RPMs match within
        // tolerance).

        auto matchTorque = JetMechanics::JetShaftTorqueAtRPM( rpmOutput.Limited() );
        PowertrainStatus status = PowertrainStatus::Invalid;
        if ( ( _feedback.ElectricMachineMode != ElectricMachineMode::Torque ) ||
             !IsWithinTolerance( JetShaftEquivalentElectricMachineTorqueFeedback(), matchTorque, matchedJetShaftTorqueTolerance ) ||
             GearboxManager::ShiftInhibited( HJTypes::GearboxState::Drive ) )
        {
            // Not in torque mode yet, or in torque mode but not within tolerance
            BoostClutch::Output neutralTorque = { matchTorque, GearboxState::Neutral, Discrete::NotFitted };
            Update( dieselRPMOutput, neutralTorque );
            status = PowertrainStatus::WaitingForElectricMachine;
        }
        else
        {
            // In torque mode and within tolerance - engage the physical gearbox
            BoostClutch::Output engagedTorque = { matchTorque, GearboxState::Drive, Discrete::NotFitted };
            Update( dieselRPMOutput, engagedTorque );
            status = ( GearboxManager::Gear() == GearboxState::Drive ) ? PowertrainStatus::Ready : PowertrainStatus::WaitingForGearboxEngagement;
        }
        // Continue to fake the gearbox feedback during the handover
        // to prevent transiently flashing N
        _feedback.ShaftEngagement = gearboxOutput;

        // Wait for the gearbox to engage
        // Note that after handover NO transmission will be engaged
        return status;
    }
}

PowertrainStatus ParallelHybridPowertrain::HandoverElectricToDieselUnmatched( Protected<JetShaftRPM> rpmOutput,
                                                                            GearboxState gearboxOutput,
                                                                            JetShaftRPM maximumHandoverRPM )
{
    bool safeToEngageGearbox = false;
    if ( _auxiliaryClutch.has_value() )
    {
        // We need to properly disengage here before the Electric Machine can be turned off.
        // We have no choice but to wait for the Auxiliary Clutch to disconnect.
        // Use the Limited value so we honour any safety limits that are already in place,
        // however do note that this does not include the limit to Maximum Handover RPM for this step, or any handover ramping:
        // the handover doesn't begin in earnest until the Electric Transmission is disengaged.
        if ( const auto electricTransmissionStatus = EnsureElectricTransmissionIsDisengaged( rpmOutput.Limited(), gearboxOutput );
             electricTransmissionStatus != PowertrainStatus::Ready )
        {
            return electricTransmissionStatus;
        }
        // else: continue as normal, the Electric Transmission has been properly disengaged
        Trace::WriteLineIf( _Trace, "%s: ElectricTransmissionDisengaged", __FUNCTION__ );
        safeToEngageGearbox = true;
    }
    else
    {
        // Disengage electric transmission immediately. We don't want to wait for the shaft to spin down, just turn the machine off.
        if ( _electricTransmission.IsEngaged() )
        {
            _electricTransmission.DisengageImmediately();
        }
        safeToEngageGearbox = ( _feedback.ElectricMachineMode == ElectricMachineMode::Off );
    }

    // Limit to the maximum handover RPM. This should be below the gearbox shift inhibit threshold - if it
    // isn't the gear shift will just be inhibited and the transition will fail.
    rpmOutput.AddLimit( maximumHandoverRPM );

    // Hold the gearbox in Neutral until the EM has turned off
    auto physicalGearboxOutput = safeToEngageGearbox ? gearboxOutput : GearboxState::Neutral;
    // Hard-coded to startRamp=true here, which in combination with the handover RPM output's rising edge start detection means
    // that a ramp will be started on the first call, and subsequent calls will just continue the ramp.
    // A new ramp will only start once this output is updated with startRamp=false in the UpdateElectric function, which should always
    // be called before we start a handover here. This also serves the purpose of keeping the start point of this ramp up to date when
    // not in use.
    auto dieselRPMOutput = _handoverToDieselRPM.UpdateAndGetRampedValue( rpmOutput, true );

    Update( dieselRPMOutput, physicalGearboxOutput );

    // Continue to fake the gearbox feedback during the handover
    // to prevent transiently flashing N
    _feedback.ShaftEngagement = gearboxOutput;

    if ( !safeToEngageGearbox )
    {
        // Must be waiting for the EM to disengage in a setup without an auxiliary clutch
        return PowertrainStatus::WaitingForElectricMachine;
    }
    else if ( const auto gearboxFeedback = GearboxManager::Gear();
              gearboxFeedback != gearboxOutput )
    {
        return ( gearboxFeedback == GearboxState::Neutral ) ? PowertrainStatus::WaitingForGearboxEngagement : PowertrainStatus::WaitingForGearboxDisengagement;
    }
    else
    {
        return PowertrainStatus::Ready;
    }
}

PowertrainStatus ParallelHybridPowertrain::HandoverFailsafeToDiesel( GearboxState gearboxOutput )
{
    if ( const auto status = EnsureSafeForDiesel(); status != PowertrainStatus::Ready )
    {
        return status;
    }

    _electricMachine.TurnOff();
    UpdateAuxiliaryClutchOutput( Discrete::Off );

    _internalCombustion.SetIdle();
    _internalCombustion.Gearbox = gearboxOutput;

    const auto gearboxFeedback = GearboxManager::Gear();
    _feedback.ShaftEngagement = GearboxManager::Gear();

    if ( gearboxFeedback != gearboxOutput )
    {
        return PowertrainStatus::WaitingForGearboxEngagement;
    }
    else
    {
        return PowertrainStatus::Ready;
    }
}

bool ParallelHybridPowertrain::DisengageAllTransmissions()
{
    _throttleOutput.Value = Zero<LinearThrottle::BaseType>;
    _internalCombustion.SetIdle();
    const JetShaftRPM idleRPM{ PropulsionControlParameters::IdleRPM() };
    // Ignore auxiliary-clutch lower disengage limits to allow transmissions to be
    // disengaged while the shaft is stopped if necessary
    if ( ( EnsureElectricTransmissionIsDisengaged( idleRPM, GearboxState::Neutral, true ) == PowertrainStatus::Ready ) &&
         // PENDING: Auxiliary clutch disengage limits for boost
         ( EnsureBoostClutchIsDisengaged( idleRPM, _internalCombustion.Gearbox ) == PowertrainStatus::Ready ) &&
         ( EnsureGenerationClutchIsDisengaged( idleRPM, _internalCombustion.Gearbox, true ) == PowertrainStatus::Ready ) &&
         ( EnsureSafeForDiesel() == PowertrainStatus::Ready ) )
    {
        // All done! We leave the physical gearbox in whatever state it's currently in, which may mean forcing Neutral
        // if we got here by failing to engage the gearbox: http://hamctl/trac/ticket/8544
        _electricMachine.TurnOff();
        const auto physicalGearboxState = GearboxManager::Gear();
        _internalCombustion.Gearbox = physicalGearboxState;
        _feedback.ShaftEngagement = physicalGearboxState;
        Trace::WriteLineIf( _Trace, "%s: Powertrain Disengaged In Failsafe", __FUNCTION__ );
        return true;
    }

    return false;
}

bool ParallelHybridPowertrain::IsAtSpeed() const
{
    // The throttle-threshold parameters are always interpreted as a percentage of the Diesel Idle to Maximum RPM range
    LinearThrottle thresholdWithGrace{ AddWithClamp( PropulsionControlParameters::AtSpeedThrottleThreshold().Value, _AtSpeedRPMGrace.Value ) };
    JetShaftRPM shaftRPMThreshold = JetMechanics::ThrottleOutputToShaftRPMLinear( thresholdWithGrace );

    // At speed if either the shaft is spinning faster than the threshold as an RPM, or the Diesel throttle (on the
    // linear scale) is higher than the threshold (to prevent transitions in Neutral with high throttle)
    return ( ( IsInRange( _feedback.JetShaftRPM ) && IsInRange( shaftRPMThreshold ) &&
               Abs( _feedback.JetShaftRPM.Value ) >= shaftRPMThreshold.Value ) ||
             WouldBeAtSpeed( _throttleOutput ) );
}

std::optional<Discrete> ParallelHybridPowertrain::ElectricMachineAuxiliaryClutchOutput() const
{
    if ( _auxiliaryClutch.has_value() )
    {
        return _auxiliaryClutch.value().Output;
    }
    else
    {
        return {};
    }
}

JetShaftRPM ParallelHybridPowertrain::SelectedJetShaftRPMFeedback() const
{
    const auto fromElectricMachine = [&]() -> JetShaftRPM
    {
        // The Electric Machine may be attached to the shaft either directly or via an engaged Aux Clutch.
        // By treating Error as engaged, we determine that the Electric Machine is attached if the Feedback isn't explicitly Off.
        // If it's not attached, don't use the Electric Machine Feedback at all.
        if ( ElectricMachineAuxiliaryClutchFeedback() == Discrete::Off )
        {
            return JetShaftRPM{ JetShaftRPM::NotFitted };
        }
        // If the resolver is missing, or we've lost ESIU feedback, this may be out of Range, in which case we will fall back to the Jet sensor.
        // We will not return the value if it is OOR, so we do not need to
        // preserve special values here.
        return JetShaftEquivalentElectricMachineRPMFeedback().AbsoluteValue();
    }();

    const auto fromEngine = [&]() -> JetShaftRPM
    {
        if ( !InternalCombustionIsControllingShaftRPM() )
        {
            return JetShaftRPM{ JetShaftRPM::NotFitted };
        }
        // Safely goes to Error on OOR. We will not return the value if it is OOR, so we do not need to
        // preserve special values here.
        return GearboxMechanics::JetShaftFromInputShaftRPM( _feedback.InternalCombustionRPM,
                                                            GearboxManager::Gear() );
    }( );

    const auto fromJet = _feedback.JetShaftRPM;

    // The sensors may report '0 RPM' on Sensor failure.
    // They will only be OOR if not engaged, not configured, the Source is lost, or some detectable fault occurs.
    // Therefore, if any one reports a running RPM, we assume that the jet shaft is actually running and can second guess
    // any that aren't running.
    // If multiple are running, prefer the Electric Machine, then the Jet Shaft Sensor, before the Engine RPM sensor.
    // If all are OOR, return the Jet Shaft RPM (as that is the one that should always be "engaged")
    const JetShaftRPM candidates[] = { fromElectricMachine, fromJet, fromEngine };
    const auto isRunning = []( const JetShaftRPM& rpm ) -> bool
    {
        // Hardcoded: We could use a Parameter, but don't we have enough?
        // When stopped with a resolver failure, the Electric Machine may report +/-10RPM, so keep this above that known noise.
        constexpr auto threshold = JetShaftRPM::FromConstant( 50 );
        return IsAboveOrEqual( rpm, threshold );
    };
    return FindFirstOrElseInRange<JetShaftRPM>( { candidates }, isRunning ).value_or( fromJet );
}

Bounds<RPM> ParallelHybridPowertrain::EngageGenerationJetShaftRPMBounds() const
{
    return
    {
        PropulsionControlParameters::MinimumGenerationEngageRPM(),
        PropulsionControlParameters::MaximumGenerationEngageRPM(),
        // The tolerance is used both in determine when the demand is considered to be in-bounds
        // to allow a transition that requires engagement, and to determine whether jet-shaft speed feedback
        // is in bounds to allow the actual engagement.
        // If the RPM demand is strictly outside the bounds but within tolerance, the RPM demand will be moved to be in-bounds
        PropulsionControlParameters::GenerationEngageRPMTolerance(),
    };
}

Bounds<RPM> ParallelHybridPowertrain::DisengageGenerationJetShaftRPMBounds( bool ignoreLowerLimit /*= false*/) const
{
    return
    {
        (ignoreLowerLimit) ? Zero<RPM> : PropulsionControlParameters::MinimumGenerationDisengageRPM(),
        PropulsionControlParameters::MaximumGenerationDisengageRPM(),
        // The tolerance is used both in determine when the demand is considered to be in-bounds
        // to allow a transition that requires disengagement, and to determine whether jet-shaft speed feedback
        // is in bounds to allow the actual disengagement.
        // If the RPM demand is strictly outside the bounds but within tolerance, the RPM demand will be moved to be in-bounds
        PropulsionControlParameters::GenerationDisengageRPMTolerance(),
    };
}

bool ParallelHybridPowertrain::ElectricMachineIsControllingShaftRPM() const
{
    // The Electric Machine may be attached to the shaft either directly or via an engaged Aux Clutch.
    // By treating Error as engaged, we determine that the Electric Machine is attached if the Feedback isn't explicitly Off.
    return ( ( ElectricMachineAuxiliaryClutchFeedback() != Discrete::Off ) &&
             ( ElectricMachineModeFeedback() == ElectricMachineMode::RPM ) );

}

bool ParallelHybridPowertrain::InternalCombustionIsControllingShaftRPM() const
{
    // Treat NotFitted as Internal Combustion controlling shaft RPM: A parallel hybrid with no Gearbox
    // could exist and have Boost/Generation, but never Electric-only mode.
    return ( GearboxManager::RawGearboxFeedback() != GearboxState::Neutral );
}

void ParallelHybridPowertrain::ForceNeutral()
{
    _forceNeutral = true;
}

bool ParallelHybridPowertrain::IsForcingNeutral()
{
    // Force neutral is one-shot. Once we've told someone they need to do it
    // we assume they'll keep trying until it is achieved
    bool isForcingNeutral = _forceNeutral;
    _forceNeutral = false;
    return isForcingNeutral;
}

JetShaftRPMBipolar ParallelHybridPowertrain::JetShaftEquivalentElectricMachineRPMFeedback() const
{
    if ( _auxiliaryClutch.has_value() )
    {
        // PENDING: Auxiliary Clutch Hybrid with Backflush. For now, Drive only.
        // There is a NRC check against this.
        return GearboxMechanics::JetShaftFromAuxiliaryShaftRPM( AuxiliaryShaftRPMBipolar{ _feedback.ElectricMachineRPM }, GearboxState::Drive );
    }
    else
    {
        return JetShaftRPMBipolar{ _feedback.ElectricMachineRPM };
    }
}

TorqueBipolar ParallelHybridPowertrain::JetShaftEquivalentElectricMachineTorqueFeedback() const
{
    if ( _auxiliaryClutch.has_value() )
    {
        // PENDING: Auxiliary Clutch Hybrid with Backflush. For now, Drive only.
        // There is a NRC check against this.
        return GearboxMechanics::JetShaftFromAuxiliaryShaftTorque( _feedback.ElectricMachineTorque, GearboxState::Drive );
    }
    else
    {
        return _feedback.ElectricMachineTorque;
    }
}

PowerUltraHighBipolar ParallelHybridPowertrain::JetShaftEquivalentElectricMachinePowerFeedback() const
{
    return _feedback.ElectricMachinePower;
}

bool ParallelHybridPowertrain::WouldBeAtSpeed( Unlimited<LinearThrottle> throttleOutput ) const
{
    // The At-Speed Throttle Threshold be lower than the lowest of the ThrottleOutputEngageLimit() and ThrottleOutputDisengageLimit(),
    // to avoid the case where we attempt a low speed transition that then gets blocked by a shift inhibit.
    const auto atSpeedThreshold = PropulsionControlParameters::AtSpeedThrottleThreshold();
    return IsInRange( throttleOutput ) && IsInRange( atSpeedThreshold ) && ( throttleOutput >= atSpeedThreshold );
}

bool ParallelHybridPowertrain::InDieselOnly() const
{
    return ( _feedback.ElectricMachineMode == ElectricMachineMode::Off ) ||
           ( _feedback.ElectricMachineMode == ElectricMachineMode::Unknown );
}

bool ParallelHybridPowertrain::GearboxEngageInhibit() const
{
    // Disallow gearbox engagement when in RPM or an Unknown Mode,
    // to prevent a failure in the third party ECS from causing us to break a Gearbox or Engine.
    // Torque mode is safe to engage, the Transition is responsible for ensuring a torque match if required.
    // Off and NotFitted are also safe, assuming that the third party integration is providing reliable feedback.
    // Power Mode is not expected to be used without the Gearbox engaged, however it should be safe.
    const auto mode = ElectricMachineModeFeedback();
    const bool okToEngageElectricMachine = ( ( mode != ElectricMachineMode::Unknown ) &&
                                             ( mode != ElectricMachineMode::RPM ) );

    if ( _auxiliaryClutch.has_value() )
    {
        // Inhibit engagement of the Main clutch when the Aux Clutch is already Engaged and the Mode is Unknown or RPM,
        // but only if the Electric Machine is connected via an Auxiliary Clutch.
        // PENDING: Reintjes: Check behaviour
        return ( ( GearboxManager::AuxiliaryClutchFeedback() == Discrete::On ) && !okToEngageElectricMachine );
    }
    else if ( const auto jetShaftRPM = SelectedJetShaftRPMFeedback();
              IsInRange( jetShaftRPM ) )
    {
        // PENDING: This logic is only really the case for through-shaft Hybrids. PTI Hybrids will have different logic.
        // Use the same criteria as ElectricTransmission Disengaged.
        // The reason we can't just use _powertrain.ElectricTransmissionIsEngaged() is that the DisengageImmediately
        // function will bypass this check. We also want to use the jet shaft RPM directly, as we may not have or be able to trust
        // the Electric Machine Feedback in this failure mode.
        const bool shaftIsStopped = IsNearZero( Convert::TypeTo<RPMBipolar>( jetShaftRPM.Value ),
                                                PropulsionControlParameters::ElectricMachineIsStoppedThreshold() );

        return ( !shaftIsStopped && !okToEngageElectricMachine );
    }
    else
    {
        // No Jet Shaft RPM, prefer to allow the shift
        return false;
    }
}

PowertrainStatus ParallelHybridPowertrain::EnsureElectricTransmissionIsDisengaged( JetShaftRPM rpmOutput, GearboxState shaftEngagementOutput,
                                                                                   bool ignoreAuxiliaryClutchDisengageLowerLimit /* = false*/ )
{
    if ( _electricTransmission.IsEngaged() || ( _electricTransmission.Status() != PowertrainStatus::Ready ) )
    {
        auto rpmFeedback = JetShaftEquivalentElectricMachineRPMFeedback().Value;
        if ( !IsInRange( rpmFeedback ) )
        {
            // The electric machine feedback is out of range!
            // This is most likely because due to an ECS fault or loss of comms
            // In this case, fall back to Jet Shaft RPM so that we can determine if it is safe to
            // disengage the electric transmission
            // The RPM to RPMBipolar conversion is safe here, because it is just used for checking bounds
            // which are based off unipolar RPMs anyway
            rpmFeedback = Convert::TypeTo<RPMBipolar>( _feedback.JetShaftRPM.Value );
        }
        const auto electric = _electricTransmission.Disengage(
            {
                rpmOutput.Value,
                shaftEngagementOutput,
            },
            {
                rpmFeedback,
                GearboxManager::Gear(),
                ElectricMachineAuxiliaryClutchFeedback(),
            },
            Convert::Depolarise<RPM>( PropulsionControlParameters::ElectricMachineIsStoppedThreshold() ),
            JetShaftEquivalentAuxiliaryClutchPTIDisengageRPMBounds( ignoreAuxiliaryClutchDisengageLowerLimit ),
            // No ZTES while disengaging Electric
            false );
        Update( electric );
    }
    auto status = _electricTransmission.Status();
    if ( ( status == PowertrainStatus::Ready ) && _electricTransmission.IsEngaged() )
    {
        // Should never happen, but protects against a logic error in ElectricTransmission that
        // would cause us to report that the transmission is Disengaged when it isn't, which would
        // be very bad
        _DEBUG_ASSERT_( false );
        status = PowertrainStatus::Invalid;
    }
    return status;
}

PowertrainStatus ParallelHybridPowertrain::EnsureBoostClutchIsDisengaged( JetShaftRPM rpmOutput, GearboxState shaftEngagementOutput )
{
    if ( _boostClutch.IsEngaged() || ( _boostClutch.Status() != PowertrainStatus::Ready ) )
    {
        // Either engaged, or disengaged but not in a Ready state (i.e. were previously engaging) - need to get to fully disengaged
        const auto boost = _boostClutch.Disengage(
            GearboxState::Neutral,
            {
                JetShaftEquivalentElectricMachineTorqueFeedback(),
                GearboxManager::Gear(),
                ElectricMachineAuxiliaryClutchFeedback(),
            },
            PropulsionControlParameters::BoostIsDisengagedThreshold(),
            // PENDING: Auxiliary clutch disengage limits for boost
            true
        );
        Update( rpmOutput, boost );
    }
    auto status = _boostClutch.Status();
    if ( ( status == PowertrainStatus::Ready ) && _boostClutch.IsEngaged() )
    {
        // Should never happen, but protects against a logic error in Clutch that
        // would cause us to report that the transmission is Disengaged when it isn't, which would
        // be very bad
        _DEBUG_ASSERT_( false );
        status = PowertrainStatus::Invalid;
    }
    return status;
}

PowertrainStatus ParallelHybridPowertrain::EnsureGenerationClutchIsDisengaged( JetShaftRPM rpmOutput, GearboxState shaftEngagementOutput,
                                                                               bool ignoreAuxiliaryClutchDisengageLowerLimit /*= false*/ )
{
    if ( _generationClutch.IsEngaged() || ( _generationClutch.Status() != PowertrainStatus::Ready ) )
    {
        // Either engaged, or disengaged but not in a Ready state (i.e. were previously engaging) - need to get to fully disengaged
        if ( !HasElectricMachineAuxiliaryClutch() && !PropulsionControlParameters::GenerationPowerControlIsFitted() )
        {
            // Since we don't control the power output, or have an Auxiliary Clutch to disengage, we can disengage immediately
            _generationClutch.DisengageImmediately();
        }
        else
        {
            const auto disengageBounds = DisengageGenerationJetShaftRPMBounds( ignoreAuxiliaryClutchDisengageLowerLimit );

            const auto generation = _generationClutch.Disengage(
                shaftEngagementOutput,
                {
                    JetShaftEquivalentElectricMachinePowerFeedback(),
                    GearboxManager::Gear(),
                    ElectricMachineAuxiliaryClutchFeedback(),
                },
                PropulsionControlParameters::GenerationIsDisengagedThreshold(),
                disengageBounds.IsBounded( _feedback.JetShaftRPM.Value ) );

            // Ensure the RPM Output is held to the Disengage RPM Bounds *whenever* we are Disengaging the Generation Clutch.
            // It's the Output Controller's job to ensure that scenarios where doing this would be surprising are blocked appropriately.
            rpmOutput.Value = disengageBounds.Apply( rpmOutput.Value );

            Update( rpmOutput, generation );
        }
    }
    auto status = _generationClutch.Status();
    if ( ( status == PowertrainStatus::Ready ) && _generationClutch.IsEngaged() )
    {
        // Should never happen, but protects against a logic error in Clutch that
        // would cause us to report that the transmission is Disengaged when it isn't, which would
        // be very bad
        _DEBUG_ASSERT_( false );
        status = PowertrainStatus::Invalid;
    }
    return status;
}

PowertrainStatus ParallelHybridPowertrain::EnsureSafeForDiesel()
{
    // This is a final check to be used when exiting failsafe that everything is safe
    // for Diesel mode. This is necessary to ensure safety in the case that a node takes over Leadership
    // while in Failsafe and without all the transmission state being in sync with its peer

    _electricMachine.TurnOff();

    // We still need to respect the auxiliary clutch disengage upper bound
    const auto disengageBounds = JetShaftEquivalentAuxiliaryClutchPTIDisengageRPMBounds( true );
    if ( disengageBounds.IsBounded( _feedback.JetShaftRPM.Value ) )
    {
        UpdateAuxiliaryClutchOutput( Discrete::Off );
    }

    auto status = PowertrainStatus::Invalid;
    if ( ElectricMachineAuxiliaryClutchFeedback() == Discrete::On )
    {
        status = PowertrainStatus::WaitingForAuxiliaryClutchDisengagement;
    }
    else if ( !_auxiliaryClutch.has_value() && ( _feedback.ElectricMachineMode == ElectricMachineMode::RPM ) )
    {
        status = PowertrainStatus::WaitingForElectricMachine;
    }
    else
    {
        status = PowertrainStatus::Ready;
    }

    return status;
}

void ParallelHybridPowertrain::Update( JetShaftRPM rpm, GearboxState physicalGearboxOutput )
{
    _internalCombustion.Set( rpm, _feedback.InternalCombustionRPM, true, physicalGearboxOutput );
    _internalCombustion.Gearbox = physicalGearboxOutput;
    _electricMachine.TurnOff();
    _feedback.ShaftEngagement = GearboxManager::Gear();
    UpdateAuxiliaryClutchOutput( Discrete::Off );
    _jetShaftOutput = rpm;
}

void ParallelHybridPowertrain::Update( AuxiliaryElectricTransmission::Output output )
{
    // Use the Gearbox Emulator while in Electric, and set the physical Gearbox to Neutral
    _internalCombustion.SetIdle();
    _internalCombustion.Gearbox = GearboxState::Neutral;
    _feedback.ShaftEngagement = output.ShaftEngagement;
    UpdateAuxiliaryClutchOutput( output.AuxiliaryClutch );
    // Keep the handover throttle primed so that the ramp on handover to Diesel from Electric will start from the correct value.
    // Take the absolute value so that if the Electric Machine is in Backflush it will still be updated with the equivalent JetShaftRPM for Diesel.
    _handoverToDieselRPM.CancelRamp();
    const JetShaftRPM equivalentDieselRPM = JetShaftRPMBipolar{ output.RPM }.AbsoluteValue();
    (void)_handoverToDieselRPM.UpdateAndGetRampedValue( Protected{ equivalentDieselRPM }, false );
    _jetShaftOutput = equivalentDieselRPM;
    PowerUltraHighBipolar powerOutput = JetMechanics::JetShaftPowerAtRPM( _jetShaftOutput, output.ShaftEngagement );
    _electricMachine.Set( JetShaftRPMToElectricMachine( JetShaftRPMBipolar{ output.RPM } ), powerOutput );
}

void ParallelHybridPowertrain::Update( JetShaftRPM rpm, BoostClutch::Output output )
{
    // Limit to Diesel Only RPM while Boost is not yet engaged
    _internalCombustion.Set( rpm, _feedback.InternalCombustionRPM, !BoostIsEngaged(), output.PhysicalGearbox );
    _internalCombustion.Gearbox = output.PhysicalGearbox;
    _electricMachine.Set( JetShaftTorqueToElectricMachine( output.Quantity ) );
    _feedback.ShaftEngagement = GearboxManager::Gear();
    UpdateAuxiliaryClutchOutput( output.AuxiliaryClutch );
    _jetShaftOutput = rpm;
}

void ParallelHybridPowertrain::Update( JetShaftRPM rpm, GenerationClutch::Output output )
{
    _internalCombustion.Set( rpm, _feedback.InternalCombustionRPM, true, output.PhysicalGearbox );
    _internalCombustion.Gearbox = output.PhysicalGearbox;
    _electricMachine.Set( JetShaftPowerToElectricMachine( output.Quantity ) );
    _feedback.ShaftEngagement = GearboxManager::Gear();
    UpdateAuxiliaryClutchOutput( output.AuxiliaryClutch );
    _jetShaftOutput = rpm;
}

 void ParallelHybridPowertrain::UpdateAuxiliaryClutchOutput( Discrete output )
{
    if ( _auxiliaryClutch.has_value() )
    {
        _auxiliaryClutch.value().Output = output;
    }
    else
    {
        // May be NotFitted or Off, but this will simply be ignored.
        _DEBUG_ASSERT_( output != Discrete::On );
    }
}

Discrete ParallelHybridPowertrain::ElectricMachineAuxiliaryClutchFeedback() const
{
    if ( _auxiliaryClutch.has_value() )
    {
        return GearboxManager::AuxiliaryClutchFeedback();
    }
    return Discrete::NotFitted;
}

RPMBipolar ParallelHybridPowertrain::JetShaftRPMToElectricMachine( JetShaftRPMBipolar rpm ) const
{
    if ( _auxiliaryClutch.has_value() )
    {
        // PENDING: Auxiliary Clutch Hybrid with Backflush. For now, Drive only.
        // There is a NRC check against this.
        return GearboxMechanics::AuxiliaryShaftFromJetShaftRPM( rpm, GearboxState::Drive ).Value;
    }
    return rpm.Value;
}

TorqueBipolar ParallelHybridPowertrain::JetShaftTorqueToElectricMachine( TorqueBipolar torque ) const
{

    if ( _auxiliaryClutch.has_value() )
    {
        // PENDING: Auxiliary Clutch Hybrid with Backflush. For now, Drive only.
        // There is a NRC check against this.
        return GearboxMechanics::AuxiliaryShaftFromJetShaftTorque( torque, GearboxState::Drive );
    }
    return torque;
}

PowerUltraHighBipolar ParallelHybridPowertrain::JetShaftPowerToElectricMachine( PowerUltraHighBipolar power ) const
{
    return power;
}

Bounds<RPM> ParallelHybridPowertrain::JetShaftEquivalentAuxiliaryClutchPTIEngageRPMBounds() const
{
    if ( _auxiliaryClutch.has_value() )
    {
        // PENDING: Auxiliary Clutch Hybrid with Backflush. For now, Drive only.
        // There is a NRC check against this.
        return BoundsAtJetShaft( AuxiliaryShaftRPM{ PropulsionControlParameters::AuxiliaryClutchMinimumPTIEngageRPM() },
                                 AuxiliaryShaftRPM{ PropulsionControlParameters::AuxiliaryClutchMaximumPTIEngageRPM() },
                                 AuxiliaryShaftRPM{ PropulsionControlParameters::AuxiliaryClutchPTIEngageRPMTolerance() } );
    }
    return {};
}

Bounds<RPM> ParallelHybridPowertrain::JetShaftEquivalentAuxiliaryClutchPTIDisengageRPMBounds( bool ignoreLowerLimit /* = false */) const
{
    if ( _auxiliaryClutch.has_value() )
    {
        return BoundsAtJetShaft( AuxiliaryShaftRPM{ (ignoreLowerLimit) ? Zero<RPM> : PropulsionControlParameters::AuxiliaryClutchMinimumPTIDisengageRPM() },
                                 AuxiliaryShaftRPM{ PropulsionControlParameters::AuxiliaryClutchMaximumPTIDisengageRPM() },
                                 AuxiliaryShaftRPM{ PropulsionControlParameters::AuxiliaryClutchPTIDisengageRPMTolerance() } );
    }
    return {};
}
