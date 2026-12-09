/// The Data that is used by ControlSetProcessors to allocate Demands.
/// Performs pre-processing of inputs and Propulsion-Line Output/Feedbacks.
/// Made common rather than as members of the ControlSetProcessors themselves as some of this data is shared.
///

#pragma once

// Includes
#include "AVX3SystemModel/SystemModel.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"

// Defines

// Types

namespace AVX3::ControlSetProcessorData
{
    struct StandardControlSet
    {
    public:
        /// Construct a set of Inputs from the In-Control Standard Control Set.
        /// Applies Dead-bands and Curves as required.
        /// Will set IsInControl to false if given nullptr or when the In-Control RemoteControlSet given is not a Standard Control Set.
        /// NOTE therefore that this constructor MUST be able to deal with `nullptr` for the argument.
        ///
        explicit StandardControlSet( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pinControlSet );

        bool IsInControl;

        HamJet::Types::HJTypes::SignalBipolar SteeringInput;
        HamJet::Types::HJTypes::PercentageBipolar SteeringDemand;
        HamJet::Types::HJTypes::PercentageBipolar PortReverse;
        HamJet::Types::HJTypes::PercentageUnipolar PortThrottle;
        HamJet::Types::HJTypes::PercentageBipolar CentreReverse;
        HamJet::Types::HJTypes::PercentageUnipolar CentreThrottle;
        HamJet::Types::HJTypes::PercentageBipolar StbdReverse;
        HamJet::Types::HJTypes::PercentageUnipolar StbdThrottle;

        bool CentreIsTargeted() const { return HamJet::Types::IsInRange( CentreReverse ) || HamJet::Types::IsInRange( CentreThrottle ); }

        // Override the Input from the Control Set with another (like, from the Autopilot)
        void OverrideSteeringInput( HamJet::Types::HJTypes::SignalBipolar steeringInput );

    private:

       /// Get the Latched Value from a TargetedSignalBipolar Source.
       /// Returns SignalBipolar::Error if the Source is not Functional.
       ///
       static HamJet::Types::HJTypes::SignalBipolar LatchedValueFromSource(
            HamJet::Models::SystemModels::AVX3::InputTargetedSignalBipolarSource* psource );

    };


    struct ThreeAxisControlSet
    {
    public:
        /// Construct a set of ThreeAxisControlSet Inputs with default values.
        explicit ThreeAxisControlSet( bool isExternal = false );

        /// Construct a set of Inputs from the In-Control Three Axis Control Set.
        /// Applies Dead-bands and Curves as required.
        /// Will set IsInControl to false if given nullptr or when the In-Control RemoteControlSet given is not a Three Axis Control Set.
        /// NOTE therefore that this constructor MUST be able to deal with `nullptr` for the argument.
        ///
        explicit ThreeAxisControlSet( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pinControlSet );

        bool IsInControl;
        HamJet::Types::HJTypes::PercentageBipolar Surge;
        HamJet::Types::HJTypes::PercentageBipolar Sway;
        HamJet::Types::HJTypes::PercentageBipolar Yaw;

        const bool IsExternal;

    private:
        /// Process the given Three Axis Control Set Input Source
        ///
        HamJet::Types::HJTypes::PercentageBipolar ProcessInput( HamJet::Models::SystemModels::AVX3::Source
                                                                <HamJet::Types::HJTypes::SignalBipolar>& source,
                                                                HamJet::Types::HJTypes::SignalBipolar deadband );
    };


    struct TargetedControlSet
    {
    public:
        /// Construct a set of Inputs from the In-Control Targeted Control Set.
        /// Will set IsInControl to false if given nullptr or when the In-Control RemoteControlSet given is not a Targeted Control Set.
        /// NOTE therefore that this constructor MUST be able to deal with `nullptr` for the argument.
        ///
        explicit TargetedControlSet( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pinControlSet );

        bool IsInControl;
        // EITHER the Steering Input averaged over ALL Jets, OR the override value from OverrideSteeringInput()
        HamJet::Types::HJTypes::SignalBipolar SteeringInput;
        // Demands per Location
        HamJet::Types::HJTypes::PercentageBipolar SteeringDemand( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;
        HamJet::Types::HJTypes::PercentageBipolar ReverseDemand( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;
        HamJet::Types::HJTypes::PercentageUnipolar ThrottleDemand( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;

        // Override the Input from the Control Set with another (like, from the Autopilot)
        void OverrideSteeringInput( HamJet::Types::HJTypes::SignalBipolar steeringInput );

    private:
        bool _steeringIsOverridden;
        HamJet::Models::SystemModels::AVX3::TargetedControlSet* _pactualControlSet;
    };


    /// A set of common information about the full set of PropulsionLines in the vessel.
    /// Used so it can be constructed ONCE instead of repeating the process for each Propulsion-Line in turn.
    ///
    struct PropulsionLineSummary
    {
        /// Default constructor.
        /// Exists only for Unit Testing.
        ///
        PropulsionLineSummary() :
            PortGearboxOutput( HamJet::Types::HJTypes::GearboxState::Unknown ),
            StbdGearboxOutput( HamJet::Types::HJTypes::GearboxState::Unknown ),
            NetReverseMoment( HamJet::Types::HJTypes::SignalBipolar::Error )
        { }

        /// Construct the set of Gearbox Outputs and the Net Reverse Moment from the full set of Propulsion-Lines for the vessel.
        ///
        explicit PropulsionLineSummary( HamJet::Models::SystemModels::AVX3::SystemModel::PropulsionLineVector& propulsionLines );

        HamJet::Types::HJTypes::GearboxState PortGearboxOutput;
        HamJet::Types::HJTypes::GearboxState StbdGearboxOutput;
        HamJet::Types::HJTypes::SignalBipolar NetReverseMoment;
    };

    /// Determines the correct Three-Axis Gain value to use right at this point in time.
    /// This may come from Adjustments, OR it may be overridden by the particular Three-Axis Control-Set In-Control
    HamJet::Types::HJTypes::PercentageShort DetermineGain();

    /// Determines the correct Idle Throttle value to use right at this point in time.
    /// This may come from Adjustments, OR it may be overridden by the particular Station In-Control
    HamJet::Types::HJTypes::PercentageShort DetermineIdleThrottle();

}
// namespace AVX3::ControlSetProcessorData
