/// Controls the operator jet setup measurement process
///

#pragma once

#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "NMEA2000Comms/Commander.h"
#include "NMEA2000Comms/Requestor.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HJNetworkComms/NetworkPort.h"

namespace AVX3
{

    class JetSetupController
    {
    public:

        enum class JetSetupStageState
        {
            // The EnteringSetup state refers to the entire system (vessel) when performing SDU JetSetup,
            // but just a single propulsion line when performing an LCU JetSetup
            EnteringSetup = 0,
            Ready = 1,
            RequestDrive = 2,
            MeasuringIDeadband = 3,
            MeasuringEndStops = 4,
            Finish = 5
        };

        // Struct for grouping position measurements
        struct PositionMeasurement
        {
            float High = NAN;
            float Mid = NAN;
            float Low = NAN;

            void AssignFrom( const HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements& message );
        };

        // Struct for grouping deadband measurements
        struct DeadbandMeasurement
        {
            float Plus = NAN;
            float Minus = NAN;

            void AssignFrom( const HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements& message );
        };

        // Steering & Reverse
        static constexpr uint32_t AxisCount = 2;

        /// Tick the JetSetupController
        ///
        static void Tick();

        /// Set the current measurement stage ( location + axis)
        ///
        static void SetStage( HamJet::Types::HJTypes::PropulsionLineLocation location,
                              HamJet::Types::HJTypes::JetAxis axis );

        static void SetStateReady();
        static void SetStateEnteringSetup();


        /// Start the Jet Setup process
        ///
        static void StartJetSetup();

        /// Cancel the Jet Setup process
        ///
        static void CancelJetSetup();

        static void Abort();

        /// Handle Jet Setup parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetup)
        ///
        static void HandleJetSetupMessage( const HamJet::Protocols::AVX3Protocol::JetSetup& message,
                                           HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(GroupFunctionSuccess, Function)
        ///
        static void HandleGroupFunctionSuccess( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

        /// @attribute Handler(GroupFunctionError, Function)
        ///
        static void HandleGroupFunctionError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetupAxisMeasurements)
        ///
        static void HandleJetSetupAxisMeasurements( const HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements& message,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// The last received position feedbacks.
        ///
        static float PositionFeedback0() { return _positionFeedback0; };
        static float PositionFeedback1() { return _positionFeedback1; };

        /// Request jet axis measurements on the given axis on both networks.
        ///
        /// Returns false if it is unable to kick-off the request
        ///
        static bool RequestJetAxisMeasurements( HamJet::Types::HJTypes::JetAxis axis );

        /// Measurements
        ///
        static PositionMeasurement Node0Position( HamJet::Types::HJTypes::JetAxis axis );
        static PositionMeasurement Node1Position( HamJet::Types::HJTypes::JetAxis axis );
        static DeadbandMeasurement Node0Deadband( HamJet::Types::HJTypes::JetAxis axis );

        /// State of the selected jet setup stage
        ///
        static JetSetupStageState State() { return _state; }

        /// Result of the last commanded Jet Setup procedure
        /// Note that AVX3Types::JetSetupResult has an aligned SDUGUIType, which is used to Display text on the SDU
        /// These must remain aligned
        ///
        static HamJet::Types::AVX3Types::JetSetupResult Result() { return _result; }

        /// This is not implemented in the .cpp, as this is the common implementation class.
        /// You will find implementations in LCUJetSetupController and SDUJetSetupController
        ///
        static HamJet::Models::SystemModels::AVX3::PropulsionLine* GetPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location );

    private:
        static constexpr bool _Trace = false;

        /// Private deleted constructor and destructor as static class
        JetSetupController() = delete;
        ~JetSetupController() = delete;

        /// Command the PCU to change gear into drive
        ///
        static void CommandToDrive();

        /// Command a JetSetup measurement
        ///
        static void CommandJetSetup( HamJet::Types::AVX3Types::JetSetupMeasurement measurement );

        /// Send a command to the Mux owning Propulsion Controller node
        ///
        static void CommandMuxOwningPropulsionControllerNode ( HamJet::Protocols::BaseProtocol::BaseParameterPairs* pparameterPairs,
                                                               HamJet::Protocols::AVX3Protocol::PGNumber pgNumber );

        static void HandleJetShaftEngaged();

        // Jet position sensor feedback
        static float _positionFeedback0;
        static float _positionFeedback1;

        // Commands
        static HamJet::Comms::NMEA2000::Commander _commander;
        static HamJet::Protocols::AVX3Protocol::JetSetupParameterPairs _jetSetupFields;
        static HamJet::Protocols::AVX3Protocol::JetSetupShaftEngagementOutputParameterPairs _jetSetupShaftEngagementFields;

        // Jet Setup Axis Measurements requestors
        static HamJet::Comms::NMEA2000::Requestor _requestorA;
        static HamJet::Comms::NMEA2000::Requestor _requestorB;
        static HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurementsParameterPairs _jetSetupAxisMeasurementsFields;

        // Measurements
        static PositionMeasurement _node0Position[AxisCount];
        static PositionMeasurement _node1Position[AxisCount];
        static DeadbandMeasurement _node0Deadband[AxisCount];

        // Stage info
        static HamJet::Types::HJTypes::PropulsionLineLocation _stageLocation;
        static HamJet::Types::HJTypes::JetAxis _stageAxis;
        static JetSetupStageState _state;
        static HamJet::Types::AVX3Types::JetSetupResult _result;
    };
}
