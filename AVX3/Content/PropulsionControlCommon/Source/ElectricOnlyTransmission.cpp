/// An Electric Transmission is a (virtual) Transmission that transmits (Bipolar) RPM.
/// This is a model of the desired behaviour, the actual Outputs responsible for achieving this
/// behaviour are modelled elsewhere.
///

#include "ElectricOnlyTransmission.h"
#include "PropulsionControlParameters.h"
#include "JetMechanics.h"
#include "InterlockOverrideMonitor.h"
#include "ShaftBrakeManager.h"

using AVX3::PropulsionControl::ElectricOnlyTransmission;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


ElectricOnlyTransmission::ElectricOnlyTransmission( bool gearboxIsFitted ) :
    _emulatedGearbox{},
    _gearboxIsFitted{ gearboxIsFitted },
    _currentShaftEngagementOutput{ HamJet::Types::HJTypes::GearboxState::NotFitted }
{
    // Electric Only transmission is ALWAYS engaged!
    SetEngaged();
}

ElectricOnlyTransmission::Output ElectricOnlyTransmission::Update( Demand demand, Feedback feedback,
                                                                   ElectricMachineMode modeFeedback,
                                                                   RPM inGearRPMThreshold,
                                                                   Bounds<RPM> gearboxEngageRPMBounds,
                                                                   Bounds<RPM> gearboxDisengageRPMBounds,
                                                                   bool useGearboxBackflush,
                                                                   bool forceFeedbackDriveIfDemandingDrive )
{
    _currentRPMDemand = JetShaftRPM{ demand.Quantity };
    const Output output = ( _gearboxIsFitted ) ?
        UpdateWithPhysicalGearbox( demand, feedback, modeFeedback, inGearRPMThreshold,
                                   gearboxEngageRPMBounds, gearboxDisengageRPMBounds,
                                   useGearboxBackflush, forceFeedbackDriveIfDemandingDrive ) :
        UpdateWithoutPhysicalGearbox( demand, feedback, modeFeedback, inGearRPMThreshold, forceFeedbackDriveIfDemandingDrive );
    _currentShaftEngagementOutput = output.ShaftEngagement;
    return output;
}

ElectricOnlyTransmission::Output ElectricOnlyTransmission::UpdateWithoutPhysicalGearbox( Demand demand, Feedback feedback,
                                                                                         ElectricMachineMode modeFeedback,
                                                                                         RPM inGearRPMThreshold,
                                                                                         bool forceFeedbackDriveIfDemandingDrive )
{
    Output output{};

    const bool shiftInhibited = ShiftWouldBeInhibited();
    const auto emulatedGearboxState = _emulatedGearbox.Step( demand.Quantity,
                                                             demand.ShaftEngagement,
                                                             feedback.Quantity,
                                                             inGearRPMThreshold,
                                                             forceFeedbackDriveIfDemandingDrive,
                                                             shiftInhibited );
    output.RPM = emulatedGearboxState.RPMOutput;
    output.ShaftEngagement = emulatedGearboxState.Feedback;
    return output;
}
ElectricOnlyTransmission::Output ElectricOnlyTransmission::UpdateWithPhysicalGearbox( Demand demand, Feedback feedback,
                                                                                      ElectricMachineMode modeFeedback,
                                                                                      RPM inGearRPMThreshold,
                                                                                      Bounds<RPM> engageRPMBounds,
                                                                                      Bounds<RPM> disengageRPMBounds,
                                                                                      bool useGearboxBackflush,
                                                                                      bool forceFeedbackDriveIfDemandingDrive )
{
    Output output{};

    // If we have a Gearbox, we don't implement any Shift Inhibit here like we do when there's only an Electric Machine.
    // Instead, we depend on the GearboxManager's implementation.
    if ( ( demand.ShaftEngagement == GearboxState::Drive ) ||
         ( demand.ShaftEngagement == GearboxState::Backflush ) )
    {
        // These represent what we need to demand from the emulated and physical gearboxes,
        // assuming we're in a state where we can do so.
        const auto emulatedGearboxDemand = ( ( demand.ShaftEngagement == GearboxState::Backflush ) && !useGearboxBackflush ) ?
                                           GearboxState::Backflush : GearboxState::Drive;
        const auto physicalGearboxDemand = ( ( demand.ShaftEngagement == GearboxState::Backflush ) && useGearboxBackflush ) ?
                                           GearboxState::Backflush : GearboxState::Drive;

        if ( feedback.PhysicalGearbox == physicalGearboxDemand )
        {
            // Physical Gearbox is in the state we want (Drive or Backflush). Set the output Shaft Engagement (which is used as Feedback)
            // to whatever the Emulated Gearbox says, which will depend on the EM RPM and the inGearThreshold
            // PENDING: Alternative option: On vessels with an Electric Machine behind a Gearbox, the reported shaft engagement in Electric should
            // just follow the Gearbox state. It aligns better with what we do in Diesel. One difference with Diesel though
            // is that if it's not spinning, there's something the user can do
            // (start the engine), and if the engine isn't spinning then the gearbox (usually) won't engage. So it depends what we
            // want to show if the Electric Machine doesn't make speed.

            const auto emulatedGearboxState = _emulatedGearbox.Step( demand.Quantity,
                                                                     emulatedGearboxDemand,
                                                                     feedback.Quantity,
                                                                     inGearRPMThreshold,
                                                                     forceFeedbackDriveIfDemandingDrive );

            output.RPM = emulatedGearboxState.RPMOutput;
            // Once the emulated Gearbox has engaged, we're OK to report the demanded Shaft Engagement as the Output (i.e. feedback)
            // If we're using Gearbox backflush, the emulated Gearbox state will be Drive, but we want to report Backflush
            const auto emulatedFeedback = emulatedGearboxState.Feedback;
            output.ShaftEngagement = ( emulatedFeedback == emulatedGearboxDemand ) ? demand.ShaftEngagement : emulatedFeedback;
            output.PhysicalGearbox = physicalGearboxDemand;
        }
        else if ( ( feedback.PhysicalGearbox == GearboxState::Drive ) ||
                  ( feedback.PhysicalGearbox == GearboxState::Backflush ) )
        {
            // Physical Gearbox is engaged, but not in the state we want!
            // This should never happen in operation, but better to handle it correctly
            // Try and disengage
            const auto disengageRPM = disengageRPMBounds.Apply( demand.Quantity );
            // Maintain the current Shaft Engagement but spin to the Disengage RPM:
            output.RPM = _emulatedGearbox.Step( disengageRPM,
                                                _emulatedGearbox.Output(),
                                                feedback.Quantity,
                                                inGearRPMThreshold,
                                                forceFeedbackDriveIfDemandingDrive ).RPMOutput;

            // And keep the Feedback at the current Shaft Engagement - but mapping back to Backflush if we're using Gearbox Backflush
            output.ShaftEngagement = ( _emulatedGearbox.Output() == emulatedGearboxDemand ) ? feedback.PhysicalGearbox : GearboxState::Neutral;
            if ( ( modeFeedback == ElectricMachineMode::RPM ) &&
                 JetMechanics::IsWithinBounds( _emulatedGearbox.Output(), feedback.Quantity, disengageRPMBounds ) )
            {
                output.PhysicalGearbox = GearboxState::Neutral;
            }
            else
            {
                output.PhysicalGearbox = feedback.PhysicalGearbox;
            }
        }
        else
        {
            // Physical gearbox is in Neutral (or Unknown, or NotFitted)
            // Try to engage
            const auto engageRPM = engageRPMBounds.Apply( demand.Quantity );
            output.RPM = _emulatedGearbox.Step( engageRPM, 
                                                emulatedGearboxDemand,
                                                feedback.Quantity,
                                                inGearRPMThreshold,
                                                forceFeedbackDriveIfDemandingDrive ).RPMOutput;
            output.ShaftEngagement = GearboxState::Neutral;
            if ( ( modeFeedback == ElectricMachineMode::RPM ) &&
                 JetMechanics::IsWithinBounds( demand.ShaftEngagement, feedback.Quantity, engageRPMBounds ) )
            {
                output.PhysicalGearbox = physicalGearboxDemand;
            }
            else
            {
                output.PhysicalGearbox = GearboxState::Neutral;
            }
        }
    }
    else
    {
        if ( feedback.PhysicalGearbox == GearboxState::Neutral )
        {
            output.RPM = _emulatedGearbox.Step( demand.Quantity, 
                                                GearboxState::Neutral,
                                                feedback.Quantity,
                                                inGearRPMThreshold,
                                                forceFeedbackDriveIfDemandingDrive ).RPMOutput;
            output.ShaftEngagement = demand.ShaftEngagement;
            output.PhysicalGearbox = demand.ShaftEngagement;
        }
        else
        {
            const auto disengageRPM = disengageRPMBounds.Apply( demand.Quantity );
            // Maintain the current Shaft Engagement but spin to the Disengage RPM:
            output.RPM = _emulatedGearbox.Step( disengageRPM,
                                                _emulatedGearbox.Output(),
                                                feedback.Quantity,
                                                inGearRPMThreshold,
                                                forceFeedbackDriveIfDemandingDrive ).RPMOutput;
            // And keep the Feedback at the current Shaft Engagement
            // PENDING - Is this what we want? This is the same as the Wainakarua behaviour for hybrid, but when engaging we feedback Neutral
            // until the aux clutch is engaged AND the EM is spinning above threshold. If the disengage RPM is below threshold,
            // should we feedback Neutral as soon as the RPM drops below that?
            output.ShaftEngagement = ( useGearboxBackflush ) ? feedback.PhysicalGearbox : _emulatedGearbox.Output();
            if ( ( modeFeedback == ElectricMachineMode::RPM ) &&
                 JetMechanics::IsWithinBounds( _emulatedGearbox.Output(), feedback.Quantity, disengageRPMBounds ) )
            {
                output.PhysicalGearbox = GearboxState::Neutral;
            }
            else
            {
                output.PhysicalGearbox = feedback.PhysicalGearbox;
            }
        }
    }

    return output;
}

bool ElectricOnlyTransmission::ShiftWouldBeInhibited() const
{
    if ( PhysicalGearboxIsFitted() )
    {
        // The caller needs to depend on the Gearbox Manager's implementation.
        return false;
    }

    // Determine if a shift would be inhibited - the emulated gearbox will only apply this if we are actually trying to change shaft engagement
    if ( InterlockOverrideMonitor::IsInterlockOverrideActive() )
    {
        // Overridden means shift is uninhibited
        return false;
    }

    // We need to convert our RPM demand to the %-based range, to match the type of the Parameters:
    const auto demand = JetMechanics::ShaftRPMToLinearThrottle( _currentRPMDemand );
    if ( !IsInRange( demand ) )
    {
        // Invalid RPM demand
        return true;
    }

    // Identical logic to GearboxManager::CheckThrottleShiftInhibitOk:
    const LinearThrottle throttleLimit = ( _currentShaftEngagementOutput == GearboxState::Neutral ) ?
        PropulsionControlParameters::ThrottleOutputEngageLimit() :
        PropulsionControlParameters::ThrottleOutputDisengageLimit();

    if ( IsInRange( throttleLimit ) && ( demand >= throttleLimit ) )
    {
        return true;
    }

    // Honour Shaft Brake Gear Shift Inhibits:
    if ( ShaftBrakeManager::GearShiftInhibit() )
    {
        return true;
    }

    // If we got here, all checks pass - shift not inhibited
    return false;
}

