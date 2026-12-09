#include "MockHybridOutputController.h"


bool MockHybridOutputController::AllowGearShiftAtSpeed = false;
bool MockHybridOutputController::ThrottleIsUnderElectricControl = false;
MockHybridOutputController::ExpectedRotation MockHybridOutputController::ExpectedJetShaftRotation =
    MockHybridOutputController::ExpectedRotation::None;
HamJet::Types::HJTypes::GearboxState MockHybridOutputController::ShaftEngagementFeedback = HamJet::Types::HJTypes::GearboxState::NotFitted;

bool MockHybridOutputController::DieselIsAvailable = true;
bool MockHybridOutputController::ElectricIsAvailable = true;
bool MockHybridOutputController::GenerationIsAvailable = true;
bool MockHybridOutputController::BoostIsAvailable = true;
