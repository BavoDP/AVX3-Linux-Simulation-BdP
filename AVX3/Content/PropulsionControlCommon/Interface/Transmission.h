/// Transmissions are effectively transfer functions that take:
///   * Demand { Quantity (RPM/Power/Torque) and Shaft Engagement }
///   * Feedback { Quantity (RPM/Power/Torque) and Physical Gearbox/Auxiliary Clutch }
/// and output some set out Outputs (defined by the derived classes) that can be passed to an Update function.
/// They contain a very small amount of state to track whether they're engaged or not.
///

#pragma once

#include "PowertrainStatus.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"

namespace AVX3::PropulsionControl
{
    // Transmission related Propulsion Control free variables/functions:
    template<typename DemandT>
    constexpr HamJet::Types::HJTypes::ElectricMachineMode CorrespondingMode;

    template<>
    constexpr auto CorrespondingMode<HamJet::Types::HJTypes::RPMBipolar> =
        HamJet::Types::HJTypes::ElectricMachineMode::RPM;

    template<>
    constexpr auto CorrespondingMode<HamJet::Types::HJTypes::TorqueBipolar> =
        HamJet::Types::HJTypes::ElectricMachineMode::Torque;

    template<>
    constexpr auto CorrespondingMode<HamJet::Types::HJTypes::PowerUltraHighBipolar> =
        HamJet::Types::HJTypes::ElectricMachineMode::Power;

    template<typename T>
    bool IsNearZero( T value, T tolerance )
    {
        constexpr auto zero = HamJet::Data::Utilities::template Zero<T>;
        return HamJet::Data::Utilities::IsWithinTolerance( value, zero, tolerance );
    }

    template<typename T>
    bool IsNearZeroOrOutOfRange( T value, T tolerance )
    {
        constexpr auto zero = HamJet::Data::Utilities::template Zero<T>;
        return HamJet::Data::Utilities::IsWithinToleranceOrOutOfRange( value, zero, tolerance );
    }

    // The base Transmission class, in retrospect more for exposition and conceptual alignment than anything else.
    // Not a polymorphic base, and serves very little in the way of code re-use, could very well be re-factored to just a namespace...
    template<typename DemandT, typename FeedbackT = DemandT>
    struct Transmission
    {

        struct Feedback
        {
            Feedback() = default;

            Feedback( FeedbackT quantity, HamJet::Types::HJTypes::GearboxState physicalGearbox,
                      HamJet::Types::HJTypes::Discrete auxiliaryClutch ) :
                Quantity( quantity ),
                PhysicalGearbox( physicalGearbox ),
                AuxiliaryClutch( auxiliaryClutch )
            {}

            FeedbackT Quantity = FeedbackT::Error;
            HamJet::Types::HJTypes::GearboxState PhysicalGearbox = HamJet::Types::HJTypes::GearboxState::Unknown;
            HamJet::Types::HJTypes::Discrete AuxiliaryClutch = HamJet::Types::HJTypes::Discrete::NotFitted;

            bool operator==( const Feedback& other ) const
            {
                return ( ( Quantity == other.Quantity ) &&
                         ( PhysicalGearbox == other.PhysicalGearbox ) &&
                         ( AuxiliaryClutch == other.AuxiliaryClutch ) );
            }
        };

        struct Demand
        {
            Demand() = default;

            Demand( DemandT quantity, HamJet::Types::HJTypes::GearboxState shaftEngagement ) :
                Quantity( quantity ),
                ShaftEngagement( shaftEngagement )
            {}

            DemandT Quantity = DemandT::Error;
            HamJet::Types::HJTypes::GearboxState ShaftEngagement = HamJet::Types::HJTypes::GearboxState::Unknown;

            bool operator==( const Demand& other ) const
            {
                return ( ( Quantity == other.Quantity ) &&
                         ( ShaftEngagement == other.ShaftEngagement ) );
            }
        };

        Transmission() :
            _status( PowertrainStatus::Ready ),
            _isEngaged( false )
        {}

        bool IsEngaged() const { return _isEngaged; }

        PowertrainStatus Status() const { return _status; }

        void DisengageImmediately() { SetDisengaged(); }

        void EngageImmediately() { SetEngaged(); }

    protected:

        void SetDisengaged()
        {
            _isEngaged = false;
            _status = PowertrainStatus::Ready;
        }

        void SetEngaged()
        {
            _isEngaged = true;
            _status = PowertrainStatus::Ready;
        }

        void SetWaitingForElectricMachine() { _status = PowertrainStatus::WaitingForElectricMachine; }
        void SetWaitingForGearboxEngagement() { _status = PowertrainStatus::WaitingForGearboxEngagement; }
        void SetWaitingForGearboxDisengagement() { _status = PowertrainStatus::WaitingForGearboxDisengagement; }
        void SetWaitingForAuxiliaryClutchEngagement() { _status = PowertrainStatus::WaitingForAuxiliaryClutchEngagement; }
        void SetWaitingForAuxiliaryClutchDisengagement() { _status = PowertrainStatus::WaitingForAuxiliaryClutchDisengagement; }

    private:

        // These are private to force derived classes to use the SetEngaged(), SetDisengaged() etc. methods which makes it easier
        // to audit where status changes happen
        PowertrainStatus _status;
        bool _isEngaged;
    };
}