/// A Clutch is a (virtual) Transmission that transmits Torque (Boost) or Power (Generation).
/// This is a model of the desired behaviour, the actual Outputs responsible for achieving this
/// behaviour are modelled elsewhere.
///

#pragma once

#include "Transmission.h"
#include "HJDataUtilities/Utilities.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"


namespace AVX3::PropulsionControl
{
    template<typename QuantityT>
    struct Clutch : public Transmission<QuantityT>
    {
    public:
        // These aren't necessary in the Visual Studio build but Rowley GCC insists:
        using BaseTransmission = Transmission<QuantityT>;
        using Feedback = typename BaseTransmission::Feedback;
        using Demand = typename BaseTransmission::Demand;

        struct Output
        {
            // Factory functions: Short-hand for creating named Output scenarios:
            static Output RemainEngaged( QuantityT demand, HamJet::Types::HJTypes::GearboxState shaftEngagementDemand, bool withAuxiliaryClutch );

            static Output EngageAuxiliaryClutch( HamJet::Types::HJTypes::GearboxState shaftEngagementDemand );

            static Output SpinDownInDrive( QuantityT demand,
                                           HamJet::Types::HJTypes::GearboxState shaftEngagementDemand,
                                           QuantityT feedback,
                                           QuantityT disengagedThreshold,
                                           bool withAuxiliaryClutch,
                                           bool mayDisengageAuxiliaryClutch );

            static Output KeepPrimed( QuantityT demand, HamJet::Types::HJTypes::GearboxState shaftEngagementDemand, bool withAuxiliaryClutch );

            static Output PrimeButRemainDisengaged( QuantityT demand, HamJet::Types::HJTypes::GearboxState shaftEngagementDemand );

            static Output RemainDisengaged( HamJet::Types::HJTypes::GearboxState shaftEngagementDemand, bool withAuxiliaryClutch );

            // Some values of Quantity have special meanings:
            static constexpr auto ZeroDemand = HamJet::Data::Utilities::Zero<QuantityT>;
            static constexpr auto NotFittedDemand = QuantityT::NotFitted;
            static constexpr auto OffDemand = QuantityT::Error;

            Output() = default;

            Output( QuantityT quantity, HamJet::Types::HJTypes::GearboxState physicalGearbox, HamJet::Types::HJTypes::Discrete auxiliaryClutch ) :
                Quantity( quantity ),
                PhysicalGearbox( physicalGearbox ),
                AuxiliaryClutch( auxiliaryClutch )
            {}

            QuantityT Quantity = QuantityT::Error;
            HamJet::Types::HJTypes::GearboxState PhysicalGearbox = HamJet::Types::HJTypes::GearboxState::Unknown;
            HamJet::Types::HJTypes::Discrete AuxiliaryClutch = HamJet::Types::HJTypes::Discrete::NotFitted;

            bool operator==( const Output& other ) const
            {
                return ( ( Quantity == other.Quantity ) &&
                         ( PhysicalGearbox == other.PhysicalGearbox ) &&
                         ( AuxiliaryClutch == other.AuxiliaryClutch ) );
            }
        };

        Clutch() = default;

        [[nodiscard]]
        Output Engage( Demand demand, Feedback feedback, QuantityT disengagedThreshold,
                       HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                       bool mayEngageAuxiliaryClutch, bool mayDisengageAuxiliaryClutch );

        [[nodiscard]]
        Output Disengage( HamJet::Types::HJTypes::GearboxState shaftEngagementDemand, Feedback feedback, QuantityT disengagedThreshold, bool mayDisengageAuxiliaryClutch );

    private:
        Output EngageWithoutAuxiliaryClutch( Demand demand, Feedback feedback, QuantityT disengagedThreshold,
                                             HamJet::Types::HJTypes::ElectricMachineMode modeFeedback );

        Output EngageWithAuxiliaryClutch( Demand demand, Feedback feedback, QuantityT disengagedThreshold,
                                          HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                                          bool mayEngageAuxiliaryClutch, bool mayDisengageAuxiliaryClutch );

        Output DisengageWithoutAuxiliaryClutch( HamJet::Types::HJTypes::GearboxState shaftEngagementDemand, Feedback feedback,
                                                QuantityT disengagedThreshold );

        Output DisengageWithAuxiliaryClutch( HamJet::Types::HJTypes::GearboxState shaftEngagementDemand, Feedback feedback,
                                             QuantityT disengagedThreshold, bool mayDisengageAuxiliaryClutch );

        Output TryToEngageInDrive( QuantityT demand, QuantityT feedback, QuantityT disengagedThreshold,
                                   HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                                   bool withAuxiliaryClutch );
    };

    // There are only 2 implementations of Clutch (at present). These are defined in the .cpp to force instantiation while
    // allowing the usual split of interface and implementation.
    using BoostClutch = Clutch<HamJet::Types::HJTypes::TorqueBipolar>;
    using GenerationClutch = Clutch<HamJet::Types::HJTypes::PowerUltraHighBipolar>;
}