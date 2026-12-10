/// An Electric Transmission is a (virtual) Transmission that transmits (Bipolar) RPM.
/// This is a model of the desired behaviour, the actual Outputs responsible for achieving this
/// behaviour are modelled elsewhere.
/// The demand type is RPM as the Output Controller always works in terms of positive RPMs, even in backflush.
/// The output type is an RPM Bipolar, where the sign indicates the direction of electric machine rotation
/// needed to achieve the demanded (unipolar) RPM and shaft engagement state.
///

#pragma once

#include "Transmission.h"

#include "Bounds.h"
#include "EmulatedGearbox.h"
#include "GearboxMechanics.h"

namespace AVX3::PropulsionControl
{
    struct AuxiliaryElectricTransmission : public Transmission<HamJet::Types::HJTypes::RPM, HamJet::Types::HJTypes::RPMBipolar>
    {
    public:
        // These aren't necessary in the Visual Studio build but Rowley GCC insists:
        using BaseTransmission = Transmission<HamJet::Types::HJTypes::RPM, HamJet::Types::HJTypes::RPMBipolar>;
        using Feedback = BaseTransmission::Feedback;
        using Demand = BaseTransmission::Demand;

        struct Output
        {
            Output() = default;

            Output( HamJet::Types::HJTypes::RPMBipolar rpm, HamJet::Types::HJTypes::GearboxState shaftEngagement, HamJet::Types::HJTypes::Discrete auxiliaryClutch ) :
                RPM( rpm ),
                ShaftEngagement( shaftEngagement ),
                AuxiliaryClutch( auxiliaryClutch )
            {}

            HamJet::Types::HJTypes::RPMBipolar RPM = HamJet::Types::HJTypes::RPMBipolar::Error;
            // This may be a Reported Shaft Engagement when in Electric-only, or a Physical Gearbox state otherwise
            HamJet::Types::HJTypes::GearboxState ShaftEngagement = HamJet::Types::HJTypes::GearboxState::Unknown;
            HamJet::Types::HJTypes::Discrete AuxiliaryClutch = HamJet::Types::HJTypes::Discrete::NotFitted;

            bool operator==( const Output& other ) const
            {
                return ( ( RPM == other.RPM ) &&
                         ( ShaftEngagement == other.ShaftEngagement ) &&
                         ( AuxiliaryClutch == other.AuxiliaryClutch ) );
            }
        };

        // Note that the Output Shaft Engagement is the Emulated Gearbox Feedback, rather than the Physical Gearbox Output.
        // It is also expected that the Demanded RPM and the inGearRPMThreshold will always be positive.
        AuxiliaryElectricTransmission();

        // Note that the auxiliaryClutchEngage/DisengageRPMs are expected in terms of Jet Shaft RPM.
        // This means that the actual Electric Machine RPM at the Auxiliary Clutch will differ by the
        // Auxiliary Gear Ratio.
        // Also note that the RPM Demand is expected to always be positive,
        // but the Feedback RPM should be bipolar (i.e. negative in backflush)
        [[nodiscard]]
        Output Engage( Demand demand, Feedback feedback,
                       HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                       HamJet::Types::HJTypes::RPM inGearRPMThreshold,
                       Bounds<HamJet::Types::HJTypes::RPM> engageRPMBounds,
                       Bounds<HamJet::Types::HJTypes::RPM> disengageRPMBounds,
                       bool forceFeedbackDriveIfDemandingDrive );

        // Note that the RPM Demand is expected to always be positive,
        // but the Feedback RPM should be bipolar (i.e. negative in backflush)
        [[nodiscard]]
        Output Disengage( Demand demand, Feedback feedback,
                          HamJet::Types::HJTypes::RPM disengagedThreshold,
                          Bounds<HamJet::Types::HJTypes::RPM> disengageRPMBounds,
                          bool forceFeedbackDriveIfDemandingDrive );

    private:
        static constexpr bool _Trace = false;

        [[nodiscard]]
        Output EngageWithoutAuxClutch( Demand demand, Feedback feedback,
                                       HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                                       HamJet::Types::HJTypes::RPM inGearRPMThreshold,
                                       bool forceFeedbackDriveIfDemandingDrive );

        [[nodiscard]]
        Output EngageWithAuxClutch( Demand demand, Feedback feedback,
                                    HamJet::Types::HJTypes::ElectricMachineMode modeFeedback,
                                    HamJet::Types::HJTypes::RPM inGearRPMThreshold,
                                    Bounds<HamJet::Types::HJTypes::RPM> engageRPMBounds,
                                    Bounds<HamJet::Types::HJTypes::RPM> disengageRPMBounds,
                                    bool forceFeedbackDriveIfDemandingDrive );

        [[nodiscard]]
        Output DisengageWithoutAuxClutch( Feedback feedback, HamJet::Types::HJTypes::RPM disengagedThreshold,
                                          HamJet::Types::HJTypes::GearboxState shaftEngagementDemand );

        [[nodiscard]]
        Output DisengageWithAuxClutch( Demand demand, Feedback feedback, HamJet::Types::HJTypes::RPM disengagedThreshold,
                                       Bounds<HamJet::Types::HJTypes::RPM> disengageRPMBounds,
                                       bool forceFeedbackDriveIfDemandingDrive );

        EmulatedGearbox _emulatedGearbox;
    };

}