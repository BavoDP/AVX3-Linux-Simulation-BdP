/// An emulated gearbox that models shaft engagement state based on demand and RPM feedback
/// When the demand changes from Neutral to Drive or Backflush, it will only be considered to be engaged
/// once the RPM feedback is past the threshold. However if the demand is Neutral,
/// the feedback goes to Neutral straight away.
///
#pragma once
#include "HJTypes/Types.h"
#include "HJDataUtilities/Utilities.h"
#include "HJDataUtilities/Convert.h"

namespace AVX3::PropulsionControl
{
    class EmulatedGearbox
    {
    public:
        struct State
        {
            HamJet::Types::HJTypes::RPMBipolar RPMOutput;
            HamJet::Types::HJTypes::GearboxState Feedback;
        };

        EmulatedGearbox();

        State Step( HamJet::Types::HJTypes::RPM rpmDemand,
                    HamJet::Types::HJTypes::GearboxState shaftEngagementDemand,
                    HamJet::Types::HJTypes::RPMBipolar feedback,
                    HamJet::Types::HJTypes::RPM inGearThreshold,
                    bool forceFeedbackDriveIfDemandingDrive,
                    bool shiftInhibited = false );

        HamJet::Types::HJTypes::GearboxState Output() const { return _demand; }

        /// How many times have we been shift inhibited?
       uint32_t ShiftInhibitCount() const { return _shiftInhibitCount; };

    private:
        /// The relationship of the Emulated Gearbox Feedback to the Shaft Engagement Feedback is
        /// analogous to the Physical Gearbox Feedback, that is: Shaft Engagement Feedback is either a
        /// Physical Gearbox Feedback or the Emulated Gearbox Feedback (or some combination of the two
        /// if the propulsion device is connected via a gearbox) or sometimes a fudge where it improves the
        /// user experience.
        ///
        HamJet::Types::HJTypes::GearboxState Feedback( HamJet::Types::HJTypes::RPMBipolar feedback,
                                                       HamJet::Types::HJTypes::RPM threshold,
                                                       bool forceFeedbackDriveIfDemandingDrive ) const;
        uint32_t _shiftInhibitCount;

        HamJet::Types::HJTypes::GearboxState _demand;
    };
}
