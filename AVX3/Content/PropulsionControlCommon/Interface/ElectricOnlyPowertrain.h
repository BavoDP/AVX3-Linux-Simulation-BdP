/// A model of an electric-only powertrain.
/// An electric-only powertrain consists of an electric machine which is either directly coupled to
/// the jet, or coupled via a gearbox. If coupled via a gearbox, the electric machine is considered
/// to be the "prime mover", coupled to the main clutch, unlike for a parallel hybrid where if a
/// gearbox is involved the electric machine is coupled to an auxiliary clutch.
/// If gearbox backflush is fitted, we ONLY allow ever spin the electric machine forwards. If the
/// electric machine is directly coupled,
/// Maps Jet Shaft RPM and Gear to the actual Outputs.
///

#pragma once

#include <optional>

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"

#include "AuxiliaryClutch.h"
#include "Bounds.h"
#include "Clutch.h"
#include "ElectricMachine.h"
#include "ElectricOnlyTransmission.h"
#include "PowertrainStatus.h"
#include "PropulsionControlParameters.h"
#include "RampedOutput.h"
#include "Transmission.h"

namespace AVX3::PropulsionControl
{
    struct ElectricOnlyPowertrain
    {
        ElectricOnlyPowertrain();

        /// Feedback Update functions
        void UpdateElectricMachineFeedback( HamJet::Types::HJTypes::ElectricMachineMode mode,
                                            HamJet::Types::HJTypes::RPMBipolar rpm,
                                            HamJet::Types::HJTypes::PowerUltraHighBipolar power );

        void UpdateJetShaftFeedback( JetShaftRPM rpm );

        /// Output Update functions.
        /// All of these functions set ALL of the state of the Powertrain to the correct state for the Power Mode and Gearbox State
        /// including managing transitions between states.
        ///
        void Update( JetShaftRPM rpmOutput,
                     HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                     JetShaftRPM inGearRPMThreshold,
                     bool ztesHasBeenActiveRecently );

        void Disengage();

        // Outputs:
        const struct ElectricMachine& ElectricMachine() const { return _electricMachine; }
        /// The current linear throttle output, expressed as a percentage from Idle to Maximum.
        LinearThrottle ThrottleOutput() const { return _throttleOutput; }
        JetShaftRPM JetShaftSpeedOutput() const { return _jetShaftOutput; }
        HamJet::Types::HJTypes::GearboxState PhysicalGearboxOutput() const { return _physicalGearboxOutput; }

        // Feedbacks:
        HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback() const { return _feedback.ShaftEngagement; }
        HamJet::Types::HJTypes::ElectricMachineMode ElectricMachineModeFeedback() const { return _feedback.ElectricMachineMode; }
        struct JetShaftRPM JetShaftRPMFeedback() const { return _feedback.JetShaftRPM; }

        bool ShiftWouldBeInhibited() const;

        // Will always be 0 if the ElectricMachineCoupling is via a Gearbox: in this case, the GearboxManager takes care of tracking inhibited shift attempts.
        uint32_t ElectricOnlyGearboxShiftInhibitCount() { return _electricTransmission.ElectricEmulatedGearboxShiftInhibitCount(); }

        /// The Feedback of the Electric Machine, converted to the Jet Shaft Equivalents.
        /// This sign indicates the actual direction of the Electric Machine rotation.
        ///
        /// This is NOT NECESSARILY the Jet Shaft RPM, for example:
        ///    - when there is a disengaged Clutch the Electric Machine may be freely spinning
        ///      (or not) independently to the actual Jet Shaft
        ///    - in Backflush with coupling via a Gearbox with a reverse gear, the direction of rotation
        ///      of the EM will be forwards (+ve) but the Jet Shaft will be backwards (-ve)
        ///
        JetShaftRPMBipolar JetShaftEquivalentElectricMachineRPMFeedback() const;

    private:
        static constexpr bool _Trace = false;

        struct Feedback
        {
            // Feedback from the Electric Machine
            HamJet::Types::HJTypes::ElectricMachineMode ElectricMachineMode = HamJet::Types::HJTypes::ElectricMachineMode::Unknown;
            HamJet::Types::HJTypes::RPMBipolar ElectricMachineRPM = HamJet::Types::HJTypes::RPMBipolar::Error;
            HamJet::Types::HJTypes::PowerUltraHighBipolar ElectricMachinePower = HamJet::Types::HJTypes::PowerUltraHighBipolar::Error;

            // Jet-shaft speed from the JCU
            AVX3::JetShaftRPM JetShaftRPM{ HamJet::Types::HJTypes::RPM::Error };

            /// Note that we set this internally, so it's the reported Shaft Engagement Feedback, NOT the real physical Gearbox Feedback.
            HamJet::Types::HJTypes::GearboxState ShaftEngagement = HamJet::Types::HJTypes::GearboxState::Unknown;
        };

        void Update( ElectricOnlyTransmission::Output output );


        [[nodiscard]]
        HamJet::Types::HJTypes::RPMBipolar JetShaftRPMToElectricMachine( JetShaftRPMBipolar rpm, HamJet::Types::HJTypes::GearboxState gear ) const;

        [[nodiscard]]
        Bounds<HamJet::Types::HJTypes::RPM> JetShaftEquivalentGearboxEngageRPMBounds() const;

        [[nodiscard]]
        Bounds<HamJet::Types::HJTypes::RPM> JetShaftEquivalentGearboxDisengageRPMBounds() const;

        struct ElectricMachine _electricMachine;

        ElectricOnlyTransmission _electricTransmission;

        struct Feedback _feedback;
        LinearThrottle _throttleOutput;
        JetShaftRPM _jetShaftOutput;
        HamJet::Types::HJTypes::GearboxState _physicalGearboxOutput;
        HamJet::Types::HJTypes::GearboxState _gearForRatio;
    };
}
