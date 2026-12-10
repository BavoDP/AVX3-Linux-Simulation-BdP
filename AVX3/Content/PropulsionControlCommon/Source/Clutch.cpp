/// A Clutch is a (virtual) Transmission that transmits Torque (Boost) or Power (Generation).
/// This is a model of the desired behaviour, the actual Outputs responsible for achieving this
/// behaviour are modelled elsewhere.
///

#include "Clutch.h"

#include "HJDataUtilities/Convert.h"

using namespace AVX3::PropulsionControl;

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

// Output Factory functions:
template<typename QuantityT>
auto Clutch<QuantityT>::Output::RemainEngaged( QuantityT demand, HamJet::Types::HJTypes::GearboxState shaftEngagementDemand, bool withAuxiliaryClutch ) -> Output
{
    return
    {
        demand,
        shaftEngagementDemand,
        withAuxiliaryClutch ? Discrete::On : Discrete::NotFitted
    };
}

template<typename QuantityT>
auto Clutch<QuantityT>::Output::EngageAuxiliaryClutch( HamJet::Types::HJTypes::GearboxState shaftEngagementDemand ) -> Output
{
    return
    {
        OffDemand,
        shaftEngagementDemand,
        ( shaftEngagementDemand == GearboxState::Drive ) ? Discrete::On : Discrete::Off
    };
}

template<typename QuantityT>
auto Clutch<QuantityT>::Output::SpinDownInDrive( QuantityT demand,
                                                 GearboxState shaftEngagementDemand,
                                                 QuantityT feedback,
                                                 QuantityT disengagedThreshold,
                                                 bool withAuxiliaryClutch,
                                                 bool mayDisengageAuxiliaryClutch ) -> Output
{
    // Spin down, holding the physical gearbox in Drive (and the Auxiliary Clutch Engaged) until we have.
    if ( IsNotFitted( demand ) )
    {
        return
        {
            NotFittedDemand,
            shaftEngagementDemand,
            withAuxiliaryClutch ? Discrete::Off : Discrete::NotFitted
        };
    }
    else
    {
        // Assume we have disengaged on loss of feedback
        const bool spunDown = IsNearZeroOrOutOfRange( feedback, disengagedThreshold );
        if ( withAuxiliaryClutch )
        {
            // Note that this will always demand Drive. As soon as the Auxiliary Clutch Feedback is Off, the caller
            // will call Disengaged instead.
            return
            {
                ZeroDemand,
                GearboxState::Drive,
                ( spunDown && mayDisengageAuxiliaryClutch ) ? Discrete::Off : Discrete::On
            };
        }
        else
        {
            return
            {
                ZeroDemand,
                spunDown ? shaftEngagementDemand : GearboxState::Drive,
                Discrete::NotFitted
            };
        }
    }
}

template<typename QuantityT>
auto Clutch<QuantityT>::Output::KeepPrimed( QuantityT demand, GearboxState shaftEngagementDemand, bool withAuxiliaryClutch ) -> Output
{
    return
    {
        ToZeroPreservingSpecialValues( demand ),
        shaftEngagementDemand,
        // We could leave the Auxiliary Clutch connected but we will disconnect it here as this is called when the user demands Neutral.
        // To be consistent with user expectations, Neutral should mean both clutches disconnected.
        withAuxiliaryClutch ? Discrete::Off : Discrete::NotFitted
    };
}

template<typename QuantityT>
auto Clutch<QuantityT>::Output::PrimeButRemainDisengaged( QuantityT demand, GearboxState shaftEngagementDemand ) -> Output
{
    // While we wait for the gear, prime the clutch if the demand is Drive.
    // Otherwise, we're not engaged. Transitions between D/G/H while in Neutral will still succeed as the
    // success criteria is ORed on being in Neutral.
    return
    {
        ( shaftEngagementDemand == GearboxState::Drive ) ? ToZeroPreservingSpecialValues( demand ) : OffDemand,
        shaftEngagementDemand,
        Discrete::NotFitted
    };
}

template<typename QuantityT>
auto Clutch<QuantityT>::Output::RemainDisengaged( GearboxState shaftEngagementDemand, bool withAuxiliaryClutch ) -> Output
{
    return
    {
        OffDemand,
        shaftEngagementDemand,
        withAuxiliaryClutch ? Discrete::Off : Discrete::NotFitted
    };
}

// In C++ anything before the "declarator-id" (eg function name) only has lookup at the defining namespace scope, while anything after
// also includes the class scope. This means a "normal" return type would need to be specified as "typename Clutch<QuantityT>::Output".
// Using trailing return types universally in this implementation ("auto F(...) -> Output") is functionally equivalent with less noise.

template<typename QuantityT>
auto Clutch<QuantityT>::Engage( Demand demand, Feedback feedback, QuantityT disengagedThreshold, ElectricMachineMode modeFeedback, bool mayEngageAuxiliaryClutch, bool mayDisengageAuxiliaryClutch ) -> Output
{
    return IsNotFitted( feedback.AuxiliaryClutch ) ? EngageWithoutAuxiliaryClutch( demand, feedback, disengagedThreshold, modeFeedback )
                                                   : EngageWithAuxiliaryClutch( demand, feedback, disengagedThreshold, modeFeedback, mayEngageAuxiliaryClutch, mayDisengageAuxiliaryClutch );
}

template<typename QuantityT>
auto Clutch<QuantityT>::Disengage( GearboxState shaftEngagementDemand, Feedback feedback, QuantityT disengagedThreshold, bool mayDisengageAuxiliaryClutch ) -> Output
{
    return IsNotFitted( feedback.AuxiliaryClutch ) ? DisengageWithoutAuxiliaryClutch( shaftEngagementDemand, feedback, disengagedThreshold )
                                                   : DisengageWithAuxiliaryClutch( shaftEngagementDemand, feedback, disengagedThreshold, mayDisengageAuxiliaryClutch );
}

template<typename QuantityT>
auto Clutch<QuantityT>::EngageWithoutAuxiliaryClutch( Demand demand, Feedback feedback, QuantityT disengagedThreshold,
                                                      ElectricMachineMode modeFeedback ) -> Output
{
    if ( BaseTransmission::IsEngaged() )
    {
        if ( feedback.PhysicalGearbox == GearboxState::Drive )
        {
            if ( demand.ShaftEngagement == GearboxState::Drive )
            {
                // Want transmission, transmitting, and allowed to transmit
                // Transmit and hold in Drive
                return Output::RemainEngaged( demand.Quantity, demand.ShaftEngagement, false );
            }
            else
            {
                // Want transmission, transmitting and allowed to transmit
                // HOWEVER, the user wants to disengage the physical gearbox (or go to backflush!).
                BaseTransmission::SetWaitingForElectricMachine();
                return Output::SpinDownInDrive( demand.Quantity, demand.ShaftEngagement, feedback.Quantity, disengagedThreshold, false, false );
            }
        }
        else
        {
            // We don't care what the gearbox demand is here, our problem is that the gearbox is no longer in Drive!
            // Hopefully we've spun down already, but in any case, make sure we Disengage NOW
            BaseTransmission::SetDisengaged();
            return Output::RemainDisengaged( demand.ShaftEngagement, false );
        }
    }
    else
    {
        if ( feedback.PhysicalGearbox == GearboxState::Drive )
        {
            if ( demand.ShaftEngagement == GearboxState::Drive )
            {
                // Want to engage, but not engaged, and allowed to engage
                BaseTransmission::SetWaitingForElectricMachine();
                return TryToEngageInDrive( demand.Quantity, feedback.Quantity, disengagedThreshold, modeFeedback, false );
            }
            else
            {
                // HOWEVER, the user wants to disengage the physical gearbox (or go to backflush!).
                // So don't engage, but do spin freely
                return Output::KeepPrimed( demand.Quantity, demand.ShaftEngagement, false );
            }
        }
        else
        {
            // Want to engage, but not engaged, and not allowed to engage
            BaseTransmission::SetWaitingForGearboxEngagement();
            return Output::PrimeButRemainDisengaged( demand.Quantity, demand.ShaftEngagement );
        }
    }
}

template<typename QuantityT>
auto Clutch<QuantityT>::EngageWithAuxiliaryClutch( Demand demand, Feedback feedback, QuantityT disengagedThreshold,
                                                   ElectricMachineMode modeFeedback,
                                                   bool mayEngageAuxiliaryClutch, bool mayDisengageAuxiliaryClutch ) -> Output
{
    if ( BaseTransmission::IsEngaged() )
    {
        if ( feedback.PhysicalGearbox == GearboxState::Drive )
        {
            if ( demand.ShaftEngagement == GearboxState::Drive )
            {
                if ( feedback.AuxiliaryClutch == Discrete::On )
                {
                    // Want transmission, transmitting, and allowed to transmit
                    // Transmit and hold in Drive
                    return Output::RemainEngaged( demand.Quantity, demand.ShaftEngagement, true );
                }
                else
                {
                    // Engaged and in Drive, but the auxiliary clutch is no longer engaged!
                    // In that case, the best thing to do is keep engaging the auxiliary clutch.
                    // If the feedback went to Off because the wire broke, we'll happily stay engaged.
                    // If the auxiliary clutch actually disengaged, safest to remain in the same state and let the user decide what to do
                    return Output::EngageAuxiliaryClutch( demand.ShaftEngagement );
                }
            }
            else
            {
                if ( feedback.AuxiliaryClutch == Discrete::On )
                {
                    // Spin down the Electric Machine, holding the Auxiliary Clutch engaged.
                    // Once it has spun down, disengage the Auxiliary Clutch.
                    // Hold in Drive the entire time until the Auxiliary Clutch has been disengaged
                    const auto output = Output::SpinDownInDrive( demand.Quantity, demand.ShaftEngagement, feedback.Quantity, disengagedThreshold, true, mayDisengageAuxiliaryClutch );
                    if ( output.AuxiliaryClutch == Discrete::On )
                    {
                        BaseTransmission::SetWaitingForElectricMachine();
                    }
                    else
                    {
                        BaseTransmission::SetWaitingForAuxiliaryClutchEngagement();
                    }
                    return output;
                }
                else
                {
                    // Disengaged, turn off the EM and allow the Shaft Engagement Demand to reach the Physical Gearbox.
                    BaseTransmission::SetWaitingForGearboxDisengagement();
                    return Output::RemainDisengaged( demand.ShaftEngagement, true );
                }
            }
        }
        else
        {
            if ( feedback.AuxiliaryClutch == Discrete::On )
            {
                // PENDING: What's the best thing to do here?
                // The Gearbox has gone to Neutral or Backflush while the Auxiliary Clutch is still engaged.
                // Turn off immediately and attempt to disengage
                BaseTransmission::SetWaitingForAuxiliaryClutchDisengagement();
                return Output::RemainDisengaged( demand.ShaftEngagement, true );
            }
            else
            {
                BaseTransmission::SetDisengaged();
                return Output::RemainDisengaged( demand.ShaftEngagement, true );
            }
        }
    }
    else
    {
        if ( feedback.PhysicalGearbox == GearboxState::Drive )
        {
            if ( demand.ShaftEngagement == GearboxState::Drive )
            {
                if ( feedback.AuxiliaryClutch == Discrete::On )
                {
                    // Want to engage, but not engaged, and allowed to engage
                    BaseTransmission::SetWaitingForElectricMachine();
                    return TryToEngageInDrive( demand.Quantity, feedback.Quantity, disengagedThreshold, modeFeedback, true );
                }
                else
                {
                    if ( mayEngageAuxiliaryClutch )
                    {
                        BaseTransmission::SetWaitingForAuxiliaryClutchEngagement();
                        return Output::EngageAuxiliaryClutch( demand.ShaftEngagement );
                    }
                    else
                    {
                        BaseTransmission::SetWaitingForElectricMachine();
                        return Output::RemainDisengaged( demand.ShaftEngagement, true );
                    }
                }
            }
            else
            {
                // HOWEVER, the user wants to disengage the physical gearbox (or go to backflush!).
                // So don't engage, but do spin freely
                return Output::KeepPrimed( demand.Quantity, demand.ShaftEngagement, true );
            }
        }
        else
        {
            BaseTransmission::SetWaitingForGearboxEngagement();
            // PENDING: We could prime here, just like we do with the non-AuxClutch version.
            // We could even engage the Aux Clutch in advance if possible?
            // For the current SEHX projects:
            // 1) All Shaft Engagement Control is disabled when one of these Clutches are Engaged,
            // 2) All Transitions that use these Clutches are disabled when not in Drive,
            // so this is not supported, so do nothing.
            // If we want to remove these constraints in future we'll want to ensure we do something sensible here.
            return Output::RemainDisengaged( demand.ShaftEngagement, true );
        }
    }
}

template<typename QuantityT>
auto Clutch<QuantityT>::DisengageWithoutAuxiliaryClutch( GearboxState shaftEngagementDemand, Feedback feedback, QuantityT disengagedThreshold ) -> Output
{
    if ( !BaseTransmission::IsEngaged() )
    {
        // We're disengaged. Just go with the flow
        // Note that the feedback may NOT be zero here, as another Clutch or Transmission may be controlling the shaft.
        // So don't try to check it here.

        // We need to update the state here as following a failed engagement the Status may
        // not be Ready, and we need to get back to Ready if possible
        BaseTransmission::SetDisengaged();

        return Output::RemainDisengaged( shaftEngagementDemand, false );
    }
    else
    {
        // We need to disengage, hold the Gearbox in Drive while we do
        // On loss of Feedback assume we have disengaged
        if ( IsNearZeroOrOutOfRange( feedback.Quantity, disengagedThreshold ) )
        {
            BaseTransmission::SetDisengaged();
        }
        else
        {
            BaseTransmission::SetWaitingForElectricMachine();
        }
        return Output::SpinDownInDrive( Output::ZeroDemand, shaftEngagementDemand, feedback.Quantity, disengagedThreshold, false, false );
    }
}

template<typename QuantityT>
auto Clutch<QuantityT>::DisengageWithAuxiliaryClutch( GearboxState shaftEngagementDemand, Feedback feedback, QuantityT disengagedThreshold, bool mayDisengageAuxiliaryClutch ) -> Output
{
    if ( !BaseTransmission::IsEngaged() )
    {
        // We're disengaged. Just go with the flow

        // We need to update the state here as following a failed engagement the Status may
        // not be Ready, and we need to get back to Ready if possible
        if ( feedback.AuxiliaryClutch == Discrete::Off )
        {
            BaseTransmission::SetDisengaged();
        }
        else
        {
            BaseTransmission::SetWaitingForAuxiliaryClutchDisengagement();
        }

        // Note that the feedback may NOT be zero here, as another Clutch or Transmission may be controlling the shaft.
        // So don't try to check it here.
        return Output::RemainDisengaged( shaftEngagementDemand, true );
    }
    else
    {
        // We need to disengage, hold the Gearbox in Drive and the Auxiliary Clutch Engaged while we do
        if ( feedback.AuxiliaryClutch == Discrete::Off )
        {
            BaseTransmission::SetDisengaged();
        }
        else
        {
            BaseTransmission::SetWaitingForAuxiliaryClutchDisengagement();
        }
        return Output::SpinDownInDrive( Output::ZeroDemand, shaftEngagementDemand, feedback.Quantity, disengagedThreshold, true, mayDisengageAuxiliaryClutch );
    }
}

template<typename QuantityT>
auto Clutch<QuantityT>::TryToEngageInDrive( QuantityT demand, QuantityT feedback, QuantityT disengagedThreshold, ElectricMachineMode modeFeedback, bool withAuxiliaryClutch ) -> Output
{
    QuantityT output;
    if ( ( modeFeedback == CorrespondingMode<QuantityT> ) &&
         ( IsNearZero( feedback, disengagedThreshold ) || IsNotFitted( demand ) ) )
    {
        // Ready to engage; either the Quantity is at zero as intended, or the demand is NotFitted (i.e. we don't control the Quantity directly).
        // No need to delay, we can start transmitting now!
        BaseTransmission::SetEngaged();
        output = demand;
    }
    else
    {
        // Transition to Engaged at Zero and hold in Drive for the duration,
        // unless the demand Quantity is NotFitted (i.e. we don't control the Quantity directly)
        output = ToZeroPreservingSpecialValues( demand );
    }

    return
    {
        output,
        GearboxState::Drive,
        withAuxiliaryClutch ? Discrete::On : Discrete::NotFitted
    };
}

namespace AVX3::PropulsionControl
{
    // Template instantiations of the supported types aliased in the header:
    // BoostClutch:
    template struct Clutch<HamJet::Types::HJTypes::TorqueBipolar>;
    // GenerationClutch:
    template struct Clutch<HamJet::Types::HJTypes::PowerUltraHighBipolar>;
}