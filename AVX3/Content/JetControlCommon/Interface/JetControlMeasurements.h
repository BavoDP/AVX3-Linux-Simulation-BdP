/// Defines the Measurements Interface required by the Jet Control Common library.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace AVX3
{

class JetControlMeasurements
{
public:
    // Steering Axis Measurements
    static HamJet::Types::HJTypes::Current SteeringPlusIdeadband();
    static HamJet::Types::HJTypes::Current SteeringMinusIdeadband();
    static HamJet::Types::HJTypes::Ratio SteeringLowPoint();
    // PENDING:(WLF:):-Thunky-Jet-: Not used anymore! Remove altogether??? Or keep purely for User familiarity in Jet-Setup Screens???
    static HamJet::Types::HJTypes::Ratio SteeringCentre();
    static HamJet::Types::HJTypes::Ratio SteeringHighPoint();
    // Reverse Axis Measurements
    static HamJet::Types::HJTypes::Current ReversePlusIdeadband();
    static HamJet::Types::HJTypes::Current ReverseMinusIdeadband();
    static HamJet::Types::HJTypes::Ratio ReverseLowPoint();
    // PENDING:(WLF:):-Thunky-Jet-: Not used anymore! Remove altogether??? Or keep purely for User familiarity in Jet-Setup Screens???
    static HamJet::Types::HJTypes::Ratio ReverseCentre();
    static HamJet::Types::HJTypes::Ratio ReverseHighPoint();

    static bool SaveJetSetupAxisMeasurements( HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements& values );

private:
    JetControlMeasurements() = delete;
};

}
// namespace AVX3
