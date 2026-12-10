/// Filtered user input for Manoeuvring a Vessel that can be updated from a:
/// StandardControlSet; ThreeAxisControlSet; NavigationControlSet; OR an AdvancedControlSetupVelocityInput message.
///

#pragma once

// Includes
#include "HamRTime/Utilities/FirstOrderFilter.h"
#include "HamRTime/Math/Math.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Layout/Area/NavigationControlSet.h"
#include "Utilities.h"
#include "AVX3Protocol/Protocol.h"


namespace AVX3
{
    class ManoeuvringInput
    {
    public:
        /// Create a Filtered Input that can be updated from a variety of means (Remote Control Sets and Command Inputs).
        ///
        ManoeuvringInput();

        /// Initialise the velocity filters with the given time constants and time step.
        /// Before this is called the class will work without any filtering.
        ///
        void InitialiseFilters( HamJet::Types::HJTypes::VesselAxisTimeIntervals timeConstants, float timeStep );
        
        /// Update the stored values from the current position of a StandardControlSet,
        /// and step the filters.
        /// Hold is ignored and has no effect on Standard Control Modes (Stabilised Helm).
        ///
        void Update( HamJet::Models::SystemModels::AVX3::StandardControlSet* pcontrolSet );

        /// Update the stored values from the current position of a ThreeAxisControlSet,
        /// and step the filters.
        /// If Hold is set to true, this will ignore new positions from the ThreeAxisControlSet,
        /// and will continue to step the filters with the old values.
        /// If the old stored values are Invalid however, it will wait for the first valid values, and then use those.
        ///
        void Update( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* pcontrolSet );

        /// Update the stored values from the current position of a NavigationControlSet that matches the current Mode,
        /// and step the filters.
        /// Hold is ignored and has no effect on Navigation Control Modes (Heading And Velocity).
        ///
        void Update( HamJet::Models::SystemModels::AVX3::NavigationControlSet* pcontrolSet,
                     HamJet::Types::HJTypes::ControlMode currentMode );

        /// Update the stored values from the given AdvancedControlSetupVelocityInput Parameter Pairs,
        /// No filter is applied.
        /// No hold is available.
        ///
        void Update( const HamJet::Protocols::AVX3Protocol::AdvancedControlSetupVelocityInputParameterPairs& input );

        /// Check whether the stored values are valid.
        ///
        bool IsValid() const;

        /// Set whether this Input is held at the current position or not.
        ///
        void SetHold( bool hold ) { _hold = hold; }

        /// Get the current Surge Input position.
        /// Scale is from -1.0 to +1.0
        ///
        float Surge() const { return _surge; }

        /// Get the current Sway Input position.
        /// Scale is from -1.0 to +1.0
        ///
        float Sway() const { return _sway; }

        /// Get the current Yaw Input position.
        /// Scale is from -1.0 to +1.0
        ///
        float Yaw() const { return _yaw; }

        /// Get the current Heading Input position.
        /// May be 'Not Fitted' if not applicable
        /// 
        HamJet::Types::HJTypes::AngleDegrees Heading() const { return _heading; }

        /// Get the current 'Maximum Rate Of Turn' Input position.
        /// May be 'Not Fitted' if not applicable
        /// 
        HamJet::Types::HJTypes::AngularVelocity MaximumRateOfTurn() const { return _maxRateOfTurn; }

        /// Set the surge, sway and yaw to zero, and the heading to 'Not Fitted'.
        ///
        void Clear();

    private:
        
        /// Extract the inputs out of the given StandardControlSet.
        /// If given nullptr, it will set the Inputs to Invalid values.
        /// Scale for setting the float references is from -1.0 to + 1.0
        ///
        bool GetControlSetInput( HamJet::Models::SystemModels::AVX3::StandardControlSet* pcontrolSet,
                                 float& surge, float& sway, float& yaw );

        /// Extract the inputs out of the given ThreeAxisControlSet.
        /// If given nullptr, it will set the Inputs to Invalid values.
        /// Scale for setting the float references is from -1.0 to + 1.0
        ///
        bool GetControlSetInput( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* pcontrolSet,
                                 float& surge, float& sway, float& yaw );

        /// Extract the inputs out of the given NavigationControlSet that match the current Mode.
        /// If given nullptr, it will set the Inputs to Invalid values.
        /// Scale for setting the float references is from -1.0 to + 1.0
        ///
        bool GetControlSetInput( HamJet::Models::SystemModels::AVX3::NavigationControlSet* pcontrolSet,
                                 HamJet::Types::HJTypes::ControlMode currentMode,
                                 float& surge,
                                 HamJet::Types::HJTypes::AngleDegrees& heading,
                                 HamJet::Types::HJTypes::AngularVelocity& maxRateOfTurn );

        /// Extract a float from -1.0 to +1.0 from a PercentageBipolar input.
        /// Sets to 0.0f when the input is out of range or invalid.
        ///
        float ExtractInput( HamJet::Types::HJTypes::PercentageBipolar input );
        
        HamJet::Types::HJTypes::SignalBipolar LatchedValueFromSource( HamJet::Models::SystemModels::AVX3::InputTargetedSignalBipolarSource* psource );

        /// Extract a float from -1.0 to +1.0 from a SignalBipolar input, applying a Deadband.
        /// Sets to 0.0f when the input is out of range or invalid.
        ///
        float ExtractInputAndApplyDeadband( HamJet::Types::HJTypes::SignalBipolar input, HamJet::Types::HJTypes::SignalBipolar deadband );

        /// Step the filters on the stored values, in place.
        /// Will have no effect if the stored values are Invalid.
        ///
        void Step();

        float _surge;
        float _sway;
        float _yaw;
        HamJet::Types::HJTypes::AngleDegrees _heading;
        HamJet::Types::HJTypes::AngularVelocity _maxRateOfTurn;
        bool _hold;

        // Input Filters
        HamJet::RTE::Utilities::FirstOrderFilter _surgeFilter;
        HamJet::RTE::Utilities::FirstOrderFilter _swayFilter;
        HamJet::RTE::Utilities::FirstOrderFilter _yawFilter;
    };

}
// namespace AVX3
