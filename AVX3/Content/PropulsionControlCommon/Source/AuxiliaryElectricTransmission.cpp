/// An Electric Transmission is a (virtual) Transmission that transmits (Bipolar) RPM.
/// This is a model of the desired behaviour, the actual Outputs responsible for achieving this
/// behaviour are modelled elsewhere.
///

#include "AuxiliaryElectricTransmission.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Arithmetic.h"

#include "JetMechanics.h"


using AVX3::PropulsionControl::AuxiliaryElectricTransmission;
using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

AuxiliaryElectricTransmission::AuxiliaryElectricTransmission() :
    _emulatedGearbox()
{}

AuxiliaryElectricTransmission::Output AuxiliaryElectricTransmission::Engage( Demand demand, Feedback feedback,
                                                                             ElectricMachineMode modeFeedback,
                                                                             RPM inGearRPMThreshold,
                                                                             Bounds<RPM> auxiliaryClutchEngageRPMBounds,
                                                                             Bounds<RPM> auxiliaryClutchDisengageRPMBounds,
                                                                             bool forceFeedbackDriveIfDemandingDrive )
{
    return ( feedback.AuxiliaryClutch == Discrete::NotFitted ) ?
        EngageWithoutAuxClutch( demand, feedback, modeFeedback, inGearRPMThreshold, forceFeedbackDriveIfDemandingDrive ) :
        EngageWithAuxClutch( demand, feedback, modeFeedback, inGearRPMThreshold,
                             auxiliaryClutchEngageRPMBounds, auxiliaryClutchDisengageRPMBounds,
                             forceFeedbackDriveIfDemandingDrive );
}

AuxiliaryElectricTransmission::Output AuxiliaryElectricTransmission::Disengage( Demand demand, Feedback feedback,
                                                                                RPM disengagedThreshold,
                                                                                Bounds<RPM> auxiliaryClutchDisengageRPMBounds,
                                                                                bool forceFeedbackDriveIfDemandingDrive )
{
    // Disengage Without Aux Clutch does not need the RPM demand, as it just spins down.
    // With the Aux Clutch, the demanded RPM will be maintained (within the disengage bounds) while the
    // Aux Clutch is being disengaged.
    return ( feedback.AuxiliaryClutch == Discrete::NotFitted ) ?
        DisengageWithoutAuxClutch( feedback, disengagedThreshold, demand.ShaftEngagement ) :
        DisengageWithAuxClutch( demand, feedback, disengagedThreshold, auxiliaryClutchDisengageRPMBounds, forceFeedbackDriveIfDemandingDrive );
}

AuxiliaryElectricTransmission::Output AuxiliaryElectricTransmission::EngageWithoutAuxClutch( Demand demand, Feedback feedback,
                                                                                             ElectricMachineMode modeFeedback,
                                                                                             RPM inGearRPMThreshold,
                                                                                             bool forceFeedbackDriveIfDemandingDrive )
{
    Output output{};

    if ( IsEngaged() )
    {
        if ( feedback.PhysicalGearbox == GearboxState::Neutral )
        {
            const auto emulatedGearboxState = _emulatedGearbox.Step( demand.Quantity,
                                                                     demand.ShaftEngagement,
                                                                     feedback.Quantity,
                                                                     inGearRPMThreshold,
                                                                     forceFeedbackDriveIfDemandingDrive );
            output.RPM = emulatedGearboxState.RPMOutput;
            output.ShaftEngagement = emulatedGearboxState.Feedback;
        }
        else
        {
            // We don't care what the gearbox demand is here, our problem is that the gearbox is no longer in Neutral!
            // Hopefully we've spun down already, but in any case, make sure we Disengage NOW
            output.RPM = RPMBipolar::Error;
            output.ShaftEngagement = feedback.PhysicalGearbox;
            SetDisengaged();
            Trace::WriteLineIf( _Trace, "%s: Electric Transmission Disengaged", __FUNCTION__ );
        }
    }
    else
    {
        if ( feedback.PhysicalGearbox == GearboxState::Neutral )
        {
            // Try to engage
            const auto emulatedGearboxState = _emulatedGearbox.Step( demand.Quantity,
                                                                     demand.ShaftEngagement,
                                                                     feedback.Quantity,
                                                                     inGearRPMThreshold,
                                                                     forceFeedbackDriveIfDemandingDrive );
            output.RPM = emulatedGearboxState.RPMOutput;
            output.ShaftEngagement = emulatedGearboxState.Feedback;
            if ( ( demand.ShaftEngagement == GearboxState::Drive ) ||
                 ( demand.ShaftEngagement == GearboxState::Backflush ) )
            {
                if ( ( modeFeedback == ElectricMachineMode::RPM ) && ( output.ShaftEngagement == demand.ShaftEngagement ) )
                {
                    SetEngaged();
                    Trace::WriteLineIf( _Trace, "%s: Electric Transmission Engaged", __FUNCTION__ );
                }
                else
                {
                    SetWaitingForElectricMachine();
                }
            }
            else
            {
                if ( modeFeedback == ElectricMachineMode::RPM )
                {
                    SetEngaged();
                    Trace::WriteLineIf( _Trace, "%s: Electric Transmission Engaged", __FUNCTION__ );
                }
                else
                {
                    SetWaitingForElectricMachine();
                }
            }
        }
        else
        {
            // Don't even think about it.
            // Just wait.
            output.RPM = RPMBipolar::Error;
            output.ShaftEngagement = feedback.PhysicalGearbox;
            SetWaitingForGearboxDisengagement();
        }
    }
    return output;
}

AuxiliaryElectricTransmission::Output AuxiliaryElectricTransmission::EngageWithAuxClutch( Demand demand, Feedback feedback,
                                                                                          ElectricMachineMode modeFeedback,
                                                                                          RPM inGearRPMThreshold,
                                                                                          Bounds<RPM> engageRPMBounds,
                                                                                          Bounds<RPM> disengageRPMBounds,
                                                                                          bool forceFeedbackDriveIfDemandingDrive )
{
    Output output{};

    if ( IsEngaged() )
    {
        if ( feedback.PhysicalGearbox == GearboxState::Neutral )
        {
            if ( ( demand.ShaftEngagement == GearboxState::Drive ) ||
                 ( demand.ShaftEngagement == GearboxState::Backflush ) )
            {
                if ( feedback.AuxiliaryClutch == Discrete::On )
                {
                    const auto emulatedGearboxState = _emulatedGearbox.Step( demand.Quantity,
                                                                             demand.ShaftEngagement,
                                                                             feedback.Quantity,
                                                                             inGearRPMThreshold,
                                                                             forceFeedbackDriveIfDemandingDrive );
                    // PENDING: Alternative option: On vessels with an auxiliary clutch, the reported shaft engagement in Electric should
                    // just follow the aux clutch state. It aligns better with what we do in Diesel, and I think would be closer to the
                    // user expectation. One difference with Diesel though is that if it's not spinning, there's something the user can do
                    // (start the engine), and if the engine isn't spinning then the gearbox (usually) won't engage. So it depends what we
                    // want to show if the Electric Machine doesn't make speed.
                    output.RPM = emulatedGearboxState.RPMOutput;
                    output.ShaftEngagement = emulatedGearboxState.Feedback;
                    output.AuxiliaryClutch = Discrete::On;
                }
                else
                {
                    const auto engageRPM = engageRPMBounds.Apply( demand.Quantity );
                    output.RPM = _emulatedGearbox.Step( engageRPM,
                                                        demand.ShaftEngagement,
                                                        feedback.Quantity,
                                                        inGearRPMThreshold,
                                                        forceFeedbackDriveIfDemandingDrive ).RPMOutput;
                    // The emulated gearbox may be engaged, but if the aux clutch isn't engaged we're not transmitting!
                    output.ShaftEngagement = GearboxState::Neutral;
                    if ( ( modeFeedback == ElectricMachineMode::RPM ) &&
                           JetMechanics::IsWithinBounds( demand.ShaftEngagement, feedback.Quantity, engageRPMBounds ) )
                    {
                        output.AuxiliaryClutch = Discrete::On;
                    }
                    else
                    {
                        output.AuxiliaryClutch = Discrete::Off;
                    }
                }
            }
            else
            {
                if ( feedback.AuxiliaryClutch == Discrete::Off )
                {
                    output.RPM = _emulatedGearbox.Step( demand.Quantity,
                                                        demand.ShaftEngagement,
                                                        feedback.Quantity,
                                                        inGearRPMThreshold,
                                                        forceFeedbackDriveIfDemandingDrive ).RPMOutput;
                    // The emulated gearbox may be engaged, but if the aux clutch isn't engaged we're not transmitting!
                    output.ShaftEngagement = GearboxState::Neutral;
                    output.AuxiliaryClutch = Discrete::Off;
                }
                else
                {
                    const auto disengageRPM = disengageRPMBounds.Apply( demand.Quantity );
                    // Maintain the current Shaft Engagement demand but spin to the Disengage RPM:
                    output.RPM = _emulatedGearbox.Step( disengageRPM,
                                                        _emulatedGearbox.Output(),
                                                        feedback.Quantity,
                                                        inGearRPMThreshold,
                                                        forceFeedbackDriveIfDemandingDrive ).RPMOutput;
                    // And keep the Feedback at the current Shaft Engagement
                    // PENDING - Is this what we want? This is the Wainakarua behaviour, but when engaging we feedback Neutral
                    // until the aux clutch is engaged AND the EM is spinning above threshold. If the disengage RPM is below threshold,
                    // should we feedback Neutral as soon as the RPM drops below that?
                    output.ShaftEngagement = _emulatedGearbox.Output();
                    if ( ( modeFeedback == ElectricMachineMode::RPM ) &&
                           JetMechanics::IsWithinBounds( _emulatedGearbox.Output(), feedback.Quantity, disengageRPMBounds ) )
                    {
                        output.AuxiliaryClutch = Discrete::Off;
                    }
                    else
                    {
                        output.AuxiliaryClutch = Discrete::On;
                    }
                }
            }
        }
        else
        {
            // We don't care what the gearbox demand is here, our problem is that the gearbox is no longer in Neutral!
            // Hopefully we've spun down already, but in any case, make sure we Disengage NOW
            output.RPM = RPMBipolar::Error;
            output.ShaftEngagement = feedback.PhysicalGearbox;
            // Fail-set:
            output.AuxiliaryClutch = Discrete::NotFitted;
            SetDisengaged();
            Trace::WriteLineIf( _Trace, "%s: Electric Transmission Disengaged", __FUNCTION__ );
        }
    }
    else
    {
        if ( feedback.PhysicalGearbox == GearboxState::Neutral )
        {
            // Try to engage

            if ( ( demand.ShaftEngagement == GearboxState::Drive ) ||
                 ( demand.ShaftEngagement == GearboxState::Backflush ) )
            {
                if ( feedback.AuxiliaryClutch == Discrete::On )
                {
                    const auto emulatedGearboxState = _emulatedGearbox.Step( demand.Quantity,
                                                                             demand.ShaftEngagement,
                                                                             feedback.Quantity,
                                                                             inGearRPMThreshold,
                                                                             forceFeedbackDriveIfDemandingDrive );
                    output.RPM = emulatedGearboxState.RPMOutput;
                    output.ShaftEngagement = emulatedGearboxState.Feedback;
                    if ( ( modeFeedback == ElectricMachineMode::RPM ) && ( output.ShaftEngagement == demand.ShaftEngagement ) )
                    {
                        SetEngaged();
                        Trace::WriteLineIf( _Trace, "%s: Electric Transmission Engaged", __FUNCTION__ );
                    }
                    else
                    {
                        SetWaitingForElectricMachine();
                    }
                    output.AuxiliaryClutch = Discrete::On;
                }
                else
                {
                    const auto engageRPM = engageRPMBounds.Apply( demand.Quantity );
                    output.RPM = _emulatedGearbox.Step( engageRPM,
                                                        demand.ShaftEngagement,
                                                        feedback.Quantity,
                                                        inGearRPMThreshold,
                                                        forceFeedbackDriveIfDemandingDrive ).RPMOutput;
                    output.ShaftEngagement = GearboxState::Neutral;
                    if ( ( modeFeedback == ElectricMachineMode::RPM ) &&
                           JetMechanics::IsWithinBounds( demand.ShaftEngagement, feedback.Quantity, engageRPMBounds ) )
                    {
                        output.AuxiliaryClutch = Discrete::On;
                        SetWaitingForAuxiliaryClutchEngagement();
                    }
                    else
                    {
                        output.AuxiliaryClutch = Discrete::Off;
                        SetWaitingForElectricMachine();
                    }
                }
            }
            else
            {
                const auto emulatedGearboxState = _emulatedGearbox.Step( demand.Quantity,
                                                                         demand.ShaftEngagement,
                                                                         feedback.Quantity,
                                                                         inGearRPMThreshold,
                                                                         forceFeedbackDriveIfDemandingDrive );
                output.RPM = emulatedGearboxState.RPMOutput;
                output.ShaftEngagement = emulatedGearboxState.Feedback;
                output.AuxiliaryClutch = Discrete::Off;
                if ( modeFeedback == ElectricMachineMode::RPM )
                {
                    SetEngaged();
                    Trace::WriteLineIf( _Trace, "%s: Electric Transmission Engaged", __FUNCTION__ );
                }
                else
                {
                    SetWaitingForElectricMachine();
                }
            }
        }
        else
        {
            // As we have an Aux Clutch, we can safely prime the Electric Machine while we wait for the Gearbox to go to Neutral,
            // as long as it is currently disconnected (which it should be, unless the Main Clutch unexpectedly engages mid-transition).
            // If we don't know for sure that it's disengaged, keep the Electric Machine Off.
            output.RPM = ( feedback.AuxiliaryClutch == Discrete::Off ) ? Zero<RPMBipolar> : RPMBipolar::Error;
            output.ShaftEngagement = feedback.PhysicalGearbox;
            output.AuxiliaryClutch = Discrete::Off;
            SetWaitingForGearboxDisengagement();
        }

    }
    return output;
}

AuxiliaryElectricTransmission::Output AuxiliaryElectricTransmission::DisengageWithoutAuxClutch( Feedback feedback, RPM disengagedThreshold,
                                                                                                GearboxState shaftEngagementDemand )
{
    Output output{};

    (void)_emulatedGearbox.Step( Zero<RPM>,
                                 GearboxState::Neutral,
                                 feedback.Quantity,
                                 disengagedThreshold,
                                 false );
    if ( !IsEngaged() )
    {
        // Just wait
        output.RPM = RPMBipolar::Error;
        output.ShaftEngagement = feedback.PhysicalGearbox;

        // We need to call this to ensure _status is set to Ready following a failed engagement
        SetDisengaged();
    }
    else
    {
        // Disengage, fake the Gearbox Demand while we do it.
        output.RPM = Zero<RPMBipolar>;
        output.ShaftEngagement = shaftEngagementDemand;
        // On loss of Feedback assume we have disengaged
        // We can't use _emulatedGearbox.Feedback here because that goes to Neutral straight away
        if ( IsNearZeroOrOutOfRange( Convert::Abs<RPM>( feedback.Quantity ), disengagedThreshold ) )
        {
            SetDisengaged();
            Trace::WriteLineIf( _Trace, "%s: Electric Transmission Disengaged", __FUNCTION__ );
        }
        else
        {
            SetWaitingForElectricMachine();
        }
    }
    return output;
}

AuxiliaryElectricTransmission::Output AuxiliaryElectricTransmission::DisengageWithAuxClutch( Demand demand, Feedback feedback,
                                                                                             RPM disengagedThreshold,
                                                                                             Bounds<RPM> disengageRPMBounds,
                                                                                             bool forceFeedbackDriveIfDemandingDrive )
{
    Output output{};

    if ( !IsEngaged() )
    {
        // Just wait
        output.RPM = RPMBipolar::Error;
        output.ShaftEngagement = feedback.PhysicalGearbox;
        output.AuxiliaryClutch = Discrete::Off;
        (void)_emulatedGearbox.Step( Zero<RPM>,
                                     GearboxState::Neutral,
                                     feedback.Quantity,
                                     disengagedThreshold,
                                     forceFeedbackDriveIfDemandingDrive );

        if ( feedback.AuxiliaryClutch == Discrete::On )
        {
            SetWaitingForAuxiliaryClutchDisengagement();
        }
        else
        {
            // We need to call this to ensure _status is set to Ready following a failed engagement
            SetDisengaged();
        }
    }
    else
    {
        if ( feedback.AuxiliaryClutch == Discrete::Off )
        {
            output.RPM = Zero<RPMBipolar>;
            output.ShaftEngagement = demand.ShaftEngagement;
            output.AuxiliaryClutch = Discrete::Off;
            SetDisengaged();
            Trace::WriteLineIf( _Trace, "%s: Electric Transmission Disengaged", __FUNCTION__ );
        }
        else
        {
            const auto disengageRPM = disengageRPMBounds.Apply( demand.Quantity );
            // Maintain the current Shaft Engagement but spin to the Disengage RPM:
            const auto emulatedGearboxState = _emulatedGearbox.Step( disengageRPM,
                                                                     _emulatedGearbox.Output(),
                                                                     feedback.Quantity,
                                                                     disengagedThreshold,
                                                                     forceFeedbackDriveIfDemandingDrive );
            output.RPM = emulatedGearboxState.RPMOutput;
            output.ShaftEngagement = emulatedGearboxState.Feedback;
            if ( JetMechanics::IsWithinBounds( _emulatedGearbox.Output(), feedback.Quantity, disengageRPMBounds ) )
            {
                output.AuxiliaryClutch = Discrete::Off;
                SetWaitingForAuxiliaryClutchDisengagement();
            }
            else
            {
                output.AuxiliaryClutch = Discrete::On;
                SetWaitingForElectricMachine();
            }
        }
    }
    return output;
}

