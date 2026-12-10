/// An Electric Transmission is a (virtual) Transmission that transmits (Bipolar) RPM.
/// This is a model of the desired behaviour, the actual Outputs responsible for achieving this
/// behaviour are modelled elsewhere.
///

#pragma once

#include "Transmission.h"

#include "Bounds.h"
#include "EmulatedGearbox.h"
#include "PropulsionControlTypes.h"

namespace AVX3::PropulsionControl
{
    struct ElectricOnlyTransmission : public Transmission<HamJet::Types::HJTypes::RPM, HamJet::Types::HJTypes::RPMBipolar>
    {
    public:
        // These aren't necessary in the Visual Studio build but Rowley GCC insists:
        using BaseTransmission = Transmission<HamJet::Types::HJTypes::RPM, HamJet::Types::HJTypes::RPMBipolar>;
        using Feedback = BaseTransmission::Feedback;
        using Demand = BaseTransmission::Demand;

        struct Output
        {
            Output() = default;

            Output( HamJet::Types::HJTypes::RPMBipolar rpm,
                    HamJet::Types::HJTypes::GearboxState shaftEngagement,
                    HamJet::Types::HJTypes::GearboxState physicalGearbox ) :
                RPM( rpm ),
                ShaftEngagement( shaftEngagement ),
                PhysicalGearbox( physicalGearbox )
            {}

            HamJet::Types::HJTypes::RPMBipolar RPM = HamJet::Types::HJTypes::RPMBipolar::Error;
            // This may be a Reported Shaft Engagement when in Electric-only, or a Physical Gearbox state otherwise
            HamJet::Types::HJTypes::GearboxState ShaftEngagement = HamJet::Types::HJTypes::GearboxState::Unknown;
            HamJet::Types::HJTypes::GearboxState PhysicalGearbox = HamJet::Types::HJTypes::GearboxState::NotFitted;

            bool operator==( const Output& other ) const
            {
                return ( ( RPM == other.RPM ) &&
                         ( ShaftEngagement == other.ShaftEngagement ) &&
                         ( PhysicalGearbox == other.PhysicalGearbox ) );
            }
        };

        // Note that the Output Shaft Engagement is to be interpreted as Shaft Engagement Feedback, and is
        // related to the electric machine RPM and the physical gearbox feedback (if fitted).
        // It is also expected that the Demanded RPM and the inGearRPMThreshold will always be positive.
        explicit ElectricOnlyTransmission( bool gearboxIsFitted );

        // This transmission is *always* engaged!
        // Note that the auxiliaryClutchEngage/DisengageRPMs are expected in terms of Jet Shaft RPM.
        // This means that the actual Electric Machine RPM at the Auxiliary Clutch will differ by the
        // Auxiliary Gear Ratio.
        // Also note that the RPM Demand is expected to always be positive,
        // but the Feedback RPM should be bipolar (i.e. negative in backflush)
        [[nodiscard]]
        Output Update( Demand demand, Feedback feedback,
                       HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                       HamJet::Types::HJTypes::RPM inGearRPMThreshold,
                       Bounds<HamJet::Types::HJTypes::RPM> engageRPMBounds,
                       Bounds<HamJet::Types::HJTypes::RPM> disengageRPMBounds,
                       bool useGearboxBackflush,
                       bool forceFeedbackDriveIfDemandingDrive );

        // Will always be 0 if PhysicalGearboxIsFitted
        uint32_t ElectricEmulatedGearboxShiftInhibitCount(){ return  _emulatedGearbox.ShiftInhibitCount(); }

        // Will always be false if PhysicalGearboxIsFitted
        bool ShiftWouldBeInhibited() const;

        bool PhysicalGearboxIsFitted() const { return _gearboxIsFitted; }

    private:
        static constexpr bool _Trace = false;

        [[nodiscard]]
        Output UpdateWithoutPhysicalGearbox( Demand demand, Feedback feedback,
                                       HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                                       HamJet::Types::HJTypes::RPM inGearRPMThreshold,
                                       bool forceFeedbackDriveIfDemandingDrive );

        [[nodiscard]]
        Output UpdateWithPhysicalGearbox( Demand demand, Feedback feedback,
                                    HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                                    HamJet::Types::HJTypes::RPM inGearRPMThreshold,
                                    Bounds<HamJet::Types::HJTypes::RPM> engageRPMBounds,
                                    Bounds<HamJet::Types::HJTypes::RPM> disengageRPMBounds,
                                    bool useGearboxBackflush,
                                    bool forceFeedbackDriveIfDemandingDrive );


        EmulatedGearbox _emulatedGearbox;
        bool _gearboxIsFitted;
        HamJet::Types::HJTypes::GearboxState _currentShaftEngagementOutput;
        JetShaftRPM _currentRPMDemand;
    };

}
