/// Class that helps the GUI to model steering, dual/triple reverse and
/// dual/triple throttle feedback from the PropulsionLine
/// Gets the data we want for the ViewModel out of the System Model
/// PropulsionLine Layout element.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "GUI/MainArea/HomeScreens/PropulsionLineViewModel.h"
#include "HJTypes/Types.h"
// Defines

// Types

namespace AVX3
{
    // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay\Source\GUI\Types.h
    // Duplicated in SDUQTGUI/Types.h
    enum class RPMContext : int32_t
    {
        EngineStopped = 0,
        Engine = 1,
        EngineEquivalent = 2,
        JetShaft = 3,
        ZeroThrustElectricStop = 4,
    };


    struct RPMFeedback
    {
        HamJet::Types::HJTypes::RPMBipolar RPM;
        RPMContext Context;
    };

    class PropulsionLineModel
    {
    public:
        /// Get the Mode of the Propulsion-Line.
        /// Returns Unknown for Non-Functional Sources.
        ///
        static PropulsionLineViewModel::PropulsionLineMode GetMode( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

        /// Get the next expected Mode of the Propulsion-Line.
        /// Returns Unknown for Non-Functional Sources.
        ///
        static PropulsionLineViewModel::PropulsionLineMode GetNextMode( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

        /// Get the Reverse Feedback from a Propulsion-Line.
        /// If the Source is Non-Functional, this will return 'Error'.
        ///
        static HamJet::Types::HJTypes::PercentageBipolar GetReverseFeedback( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

        /// Get the Throttle Feedback from a Propulsion-Line.
        /// If the Source is Non-Functional, this will return SignalBipolar::Error.
        ///
        static HamJet::Types::HJTypes::Signal GetThrottleFeedback( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

        /// Return true if FiFi is Activated on this propulsion line
        ///
        static bool FiFiIsActivated( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

        /// Get the Electric Throttle Contribution Feedback from a Propulsion-Line.
        /// If the Source is Non-Functional, this will return SignalBipolar::Error,
        /// unless defaultToZero is true, in which case it will return 0 for Non-Functional and Out of Range values,
        /// therefore guaranteeing In Range values suitable for averaging.
        ///
        static HamJet::Types::HJTypes::PercentageShort GetElectricThrottleContributionFeedback( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                   bool defaultToZero );

        /// Get the Steering Feedback from a Propulsion-Line.
        /// If the Source is Non-Functional, this will return  'Error'.
        ///
        static HamJet::Types::HJTypes::PercentageBipolar GetSteeringFeedback( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

        /// Get the RPM Feedback from a Propulsion-Line.
        /// This will generally be the engine RPM or engine-equivalent RPM, unless the gearbox
        /// ratios are not set (e.g. on an all-electric boat or series hybrid) - callers should check the Context field.
        ///
        /// If the Source is Non-Functional, the RPM value of the returned stuctu will be RPMBipolar::Error.
        ///
        static RPMFeedback GetRPMFeedback( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

        /// Find the Electrical System Power Mode of the Propulsion-Line's associated electrical system.
        /// If the Source is Non-Functional, or the associated electrical system cannot be found, this will return ElectricalSystemPowerMode::Invalid.
        ///
        static HamJet::Types::AVX3Types::ElectricalSystemPowerMode GetElectricalSystemPowerMode( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );
    };
}
