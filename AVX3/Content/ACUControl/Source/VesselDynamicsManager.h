/// The Vessel Dynamics Manager
///
/// Provides a number of Advanced Controls Methods to
/// achieve the Advanced Control Modes of the system.
///
/// Produces a Vessel Control Input in the form of a Vessel Thrust
/// Vector using a closed loop Vessel Dynamics Controller
/// on a Vessel Set Point, the Vessel Velocity, and User's Manoeuvring Input.
///

#pragma once

// Includes
#include "HJTypes/Types.h"

#include "HamRTime/Utilities/FirstOrderFilter.h"
#include "HamRTime/Utilities/HysteresisFilter.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Timing/Stopwatch.h"

#include "ISO11783Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"

#include "HJNetworkComms/NetworkPort.h"

#include "AVX3SystemModel/SystemModel.h"
#include "ACUSourceManager.h"

#include "AxisController.h"
#include "VesselSetPoint.h"
#include "VesselVelocity.h"
#include "ManoeuvringInput.h"
#include "VesselDynamicsController.h"
#include "RateLimitedSender.h"

namespace AVX3
{
    class VesselDynamicsManager
    {
    public:
        /// Initialise the controllers and filters contained in this class
        ///
        static void Init();

        /// @attribute Handler(AllInternalNetworksEstablished, Function)
        ///
        static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Elapsed time of continuous Maximum Thrust
        ///
        static bool MaximumThrustTime(HamJet::Types::HJTypes::TimeIntervalUltraHigh& maximumThrustTime);

        /// @attribute Handler(MeasurementsUpdated, Function)
        ///
        static void HandleMeasurementsUpdated();

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// @attribute Handler(ControlModeAndActionUpdated, Function)
        ///
        static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(FeedbackSync, Function)
        ///
        static void HandleFeedbackSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// @attribute Handler(InControlSetUpdated, Function)
        ///
        static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ThrustScalingFactorUpdated, Function)
        ///
        static void HandleThrustScalingFactorUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(VesselKinematicsUpdated, Function)
        ///
        static void HandleVesselKinematicsUpdated();

        /// Monitor the Advanced Control Setup Input expiries every 100ms via the main SystemTick loop so that
        /// command can be clear and stop when timer expires.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void CheckAdvancedControlSetupCommandState();

        /// Manually control the Velocity Input.
        /// Only obeyed by the ACUControl when in 'AdvancedControlExternal' Control Mode.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlSetupVelocityInput)
        ///
        static bool HandleAdvancedControlSetupVelocityInputCommand(
                                                    const HamJet::Protocols::AVX3Protocol::AdvancedControlSetupVelocityInputParameterPairs& fields,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Manually control the Thrust Input.
        /// Only obeyed by the ACUControl when in 'AdvancedControlExternal' Control Mode.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlSetupThrustInput)
        ///
        static bool HandleAdvancedControlSetupThrustInputCommand(
                                                    const HamJet::Protocols::AVX3Protocol::AdvancedControlSetupThrustInputParameterPairs& fields,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Manually control the Thrust Input while maintaining a set Yaw Velocity.
        /// Only obeyed by the ACUControl when in 'AdvancedControlExternal' Control Mode.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlSetupThrustAndYawVelocityInput)
        ///
        static bool HandleAdvancedControlSetupThrustAndYawVelocityInputCommand(
                                        const HamJet::Protocols::AVX3Protocol::AdvancedControlSetupThrustAndYawVelocityInputParameterPairs& fields,
                                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Manually control the vessel position / set point.
        /// Only obeyed by the ACUControl when in 'AdvancedControlExternal' Control Mode.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlSetupPositionInput)
        ///
        static bool HandleAdvancedControlSetupPositionInputCommand(
                                                    const HamJet::Protocols::AVX3Protocol::AdvancedControlSetupPositionInputParameterPairs& fields,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );


        static bool MeasurementsAreOK();

        static HamJet::Types::HJTypes::AngleDegreesBipolar SetPointHeadingDelta();

        static HamJet::Types::HJTypes::AngleDegreesBipolar SetPointHeadingError();

        static HamJet::Types::HJTypes::DistanceSuperHighBipolarLong SetPointSurgeError();

        static HamJet::Types::HJTypes::DistanceSuperHighBipolarLong SetPointSwayError();

        static HamJet::Types::HJTypes::ControlMode AdvancedControlMode() { return _controlMode; }

    private:
        static const bool _Trace = false;

        enum class AdvancedControlSetupCommandType
        {
            None,
            Velocity,
            Thrust,
            ThrustAndYawVelocity,
            Position
        };

        static bool VesselAxisControlGainsOK( const HamJet::Types::HJTypes::VesselAxisControlGains& gains );

        static void UpdateModeBehaviours();
        static void UpdateAllocationMethod( HamJet::Types::HJTypes::ControlMode controlMode,
                                            HamJet::Types::HJTypes::ControlAction controlAction );

        /// Clear the last command value and stop the Advanced Control Setup command timer.
        /// Should be called once a Command expires, Advanced Control External is exited, and before starting
        /// a new command.
        ///
        static void ClearAndStopLastAdvancedControlSetupCommand();

        /// Step the Controller
        ///
        static void StepController();

        /// Get the current Maximum Vessel Velocity, according to Parameters, Measurements and Gain.
        ///
        static MaximumVesselVelocity MaximumVelocity();
        static MaximumVesselVelocity MaximumJETanchorVelocity();

        /// Calculate the Maximum Velocity according to the current Gain
        ///
        static HamJet::Types::HJTypes::Velocity GainAppliedVelocity();

        /// Determines the correct Three-Axis Gain value to use right at this point in time.
        /// This may come from Adjustments, OR it may be overridden by the particular Three-Axis Control-Set In-Control
        static HamJet::Types::HJTypes::PercentageShort DetermineGain();

        static void SendVesselControlInput( bool immediately );

        static void SendAdvancedControlsSetpointStatus( bool useOnChangeRate );

        static void SendVesselControllerDetails();
        static bool SendLinearVesselControllerDetails( const AxisController* pcontroller,
                                                       HamJet::Types::HJTypes::VesselAxis axis,
                                                       float maximumPositiveThrust,
                                                       float maximumNegativeThrust );
        static bool SendAngularVesselControllerDetails( const AxisController* pcontroller,
                                                        HamJet::Types::HJTypes::VesselAxis axis,
                                                        float maximumThrust );

        // Sends the default Vessel Velocity Feedback (referenced to the Controlled Vessel Origin)
        static void SendVesselVelocityFeedback( bool sendFastRate );

        static void SendVesselAccelerationFeedback();

        static void SendRollPitchYawAngles();

        static void SendRollPitchYawVelocities();

        // Sends "GPS Data" Feedback Messages - namely 'Geographic Coordinates' and 'North East Velocity'
        static void SendGPSDataMessages( bool sendFastRate );

        // Don't allow anyone to command the velocity / thrust with an expiry greater than 3 s.
        // As specified in SID ("AVX3_R1_MISC_007_AVX System Implementation Document"): 6.3 - SID-6-1310 (see Table 74)
        static const uint32_t _AdvancedControlSetupInputMaxExpiryTime = 3000;
        // Don't allow anyone to command the position with an expiry greater than 65 s.
        // As specified in SID ("AVX3_R1_MISC_007_AVX System Implementation Document"): 6.3 - SID-6-1310 (see Table 74)
        static constexpr auto _AdvancedControlSetupPositionInputMaxExpiryTime = HamJet::Types::HJTypes::TimeInterval::FromConstant( 65 );

        // How large in metres-squared the total set-point error squared (in Surge-Sway) can
        // get in manoeuvring mode before clearing the set-point. The squared value is stored as
        // it is more efficient to calculate the set-point error squared.
        static constexpr float _ManoeuvringSetPointRelevanceThresholdSquared = HamJet::RTE::Math::Square( 100.0f );

        static HamJet::Models::SystemModels::AVX3::StandardControlSet* _pstandardInControlSet;
        static HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* _pthreeAxisInControlSet;
        static HamJet::Models::SystemModels::AVX3::NavigationControlSet* _pnavigationInControlSet;
        static float _thrustScalingFactor;
        static HamJet::Types::HJTypes::ControlMode _controlMode;
        static HamJet::Types::HJTypes::ControlAction _controlAction;
        static HamJet::Types::HJTypes::ControlAllocationMethod _inUseAllocationMethod;
        static bool _inAdvancedControlMode;
        static HamJet::Comms::Network::NetworkPortReference _networkReference;

        static VesselSetPoint _vesselSetPoint;
        static VesselVelocity _vesselVelocity;
        static ManoeuvringInput _standardInput;
        static ManoeuvringInput _threeAxisInput;
        static ManoeuvringInput _navigationInput;
        static VesselDynamicsController _controller;

        static HamJet::RTE::Utilities::HysteresisFilter<HamJet::Types::HJTypes::Velocity> _inHighSpeedMode;

        static ManoeuvringInput _commandInput;
        static CommandedThrust _commandThrust;
        static CommandedThrustAndYawVelocity _commandThrustAndYawVelocity;

        static HamJet::RTE::Timing::Stopwatch _maximumThrustTimer;

        static HamJet::RTE::Timing::ExpiryTimer _advancedControlSetupInputExpiry;
        static AdvancedControlSetupCommandType _activeCommandType;

    };

}
// namespace AVX3
