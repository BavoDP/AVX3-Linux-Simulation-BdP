#pragma once

#include "HJTypes/Types.h"

#include "OutputController.h"


namespace MockHybridOutputController
{
    extern bool AllowGearShiftAtSpeed;
    extern bool ThrottleIsUnderElectricControl;
    enum class ExpectedRotation
    {
        None,
        Forward,
        Reverse
    };

    extern ExpectedRotation ExpectedJetShaftRotation;
    extern HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback;

    extern bool DieselIsAvailable;
    extern bool ElectricIsAvailable;
    extern bool GenerationIsAvailable;
    extern bool BoostIsAvailable;


    class MockOutputController : public AVX3::OutputController
    {
    public:

        bool GearboxShiftInhibit( HamJet::Types::HJTypes::GearboxState toState ) const override
        {
            return false;
        }

        HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback() const override
        {
            return MockHybridOutputController::ShaftEngagementFeedback;
        }

        bool AllowGearShiftAtSpeed() const override
        {
            return MockHybridOutputController::AllowGearShiftAtSpeed;
        }

        bool ThrottleIsUnderElectricControl() const override
        {
            return MockHybridOutputController::ThrottleIsUnderElectricControl;
        }

        bool ExpectJetShaftRotation() const override
        {
            return ( ( MockHybridOutputController::ExpectedJetShaftRotation == ExpectedRotation::Forward ) ||
                     ( MockHybridOutputController::ExpectedJetShaftRotation == ExpectedRotation::Reverse ) );
        }

        bool ExpectForwardJetShaftRotation() const override
        {
            return MockHybridOutputController::ExpectedJetShaftRotation == ExpectedRotation::Forward;
        }

        bool DieselIsAvailable() const override { return MockHybridOutputController::DieselIsAvailable; }
        bool ElectricIsAvailable() const override { return MockHybridOutputController::ElectricIsAvailable; }
        bool GenerationIsAvailable() const override { return MockHybridOutputController::GenerationIsAvailable; }
        bool BoostIsAvailable() const override { return MockHybridOutputController::BoostIsAvailable; }
        bool ShiftWouldBeInhibited() const override {return false; }

    };

}
