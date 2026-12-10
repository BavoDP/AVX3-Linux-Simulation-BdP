/// Manages the Jet Setup process
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "NMEA2000Comms/Commander.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Utilities/ChangeDetection.h"

#include "OperatingConditionSTM.h"

#include "MeasureEndStopsSTM.h"
#include "MeasureIDeadbandSTM.h"


namespace AVX3
{
    class JetSetupMaster
    {
    public:
        /// Initialise the Jet Setup Master
        /// MUST be provided with a System Model
        ///
        static void Init( HamJet::Models::SystemModels::AVX3::SystemModel& systemModel );

        /// Handle when new Parameters are loaded
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Handler for changes to the operating condition
        ///
        /// @param psignallingSTM  Pointer to the STM calling the trigger
        /// @param previous        The Previous state of the STM
        /// @param current         The Current state of the STM
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

        /// Handler for Jet Setup Command
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetup)
        ///
        static bool HandleJetSetupCommand( const HamJet::Protocols::AVX3Protocol::JetSetupParameterPairs& fields,
                                           HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle Jet Setup parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetup)
        ///
        static void HandleJetSetup( const HamJet::Protocols::AVX3Protocol::JetSetup& message,
                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(GroupFunctionSuccess, Function)
        ///
        static void HandleGroupFunctionSuccess( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

        /// @attribute Handler(GroupFunctionError, Function)
        ///
        static void HandleGroupFunctionError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

        /// Return true if any jet setup procedure state machines is in the running state.
        ///
        static bool JetSetupInProgress();


        /// Send a JetSetup step command to the correct Slave Nodes (which may include THIS Node).
        ///
        static bool CommandJetSetup( HamJet::Types::AVX3Types::JetSetupStep step,
                                     HamJet::Types::HJTypes::CurrentBipolar startingCurrent = HamJet::Types::HJTypes::CurrentBipolar::NotFitted,
                                     HamJet::Types::HJTypes::CurrentBipolar stepSize = HamJet::Types::HJTypes::CurrentBipolar::NotFitted );

        /// Send a JetSetup position command to the correct Slave Nodes (which may include THIS Node)
        ///
        static bool CommandJetSetup( HamJet::Types::HJTypes::Ratio position );

        /// Send a JetAxisMeasurements command to the correct Slave Nodes (which may include THIS Node).
        ///
        static bool CommandJetAxisMeasurements( HamJet::Types::HJTypes::Current deadbandMinus, HamJet::Types::HJTypes::Current deadbandPlus );

    private:
        /// Private constructor as this is a static class
        JetSetupMaster() = delete;
        ~JetSetupMaster() = default;

        /// @attribute Trigger(JetSetupStarted, Function)
        ///
        static void JetSetupStarted();

        /// This is called when 'CommandSlave()' has determined that the Node to be commanded is THIS Node.
        /// The actual action must be handled by Application code.
        /// The PGN is passed as uint32_t so it can be ANY protocol.
        /// The 'ack' is already set-up with the PGN being commanded, and is expected to be filled with an appropriate PGNErrorCode.
        /// The 'parameterPairs' may be interpreted based on the PGN being commanded.
        ///
        /// @attribute Trigger(JetSetupCommandThyself, Function)
        ///
        static void JetSetupCommandThyself( uint32_t pgn, const HamJet::Protocols::BaseProtocol::BaseParameterPairs& parameterPairs,
                                            HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Procedure Result Callbacks
        ///
        static void MeasureIDeadbandResultCallback( HamJet::Types::AVX3Types::JetSetupResult result );
        static void MeasureEndStopsResultCallback( HamJet::Types::AVX3Types::JetSetupResult result );

        /// Send a complex command to both Slave Nodes (which may include THIS Node).
        ///
        static bool CommandSlave( HamJet::Protocols::BaseProtocol::BaseParameterPairs& parameterPairs,
                                  HamJet::Protocols::AVX3Protocol::PGNumber pgNumber );

        static void HandleCommandResult( uint32_t pgNumber, bool success, bool isSlaveA );

        static void ReloadStartingCurrents();

        static const bool _Trace = false;

        // Default base current 0.2A
        static constexpr auto _DefaultStartingCurrent = HamJet::Types::HJTypes::Current::FromConstant( 0.2 );

        static HamJet::Models::SystemModels::AVX3::SystemModel* _psystemModel;

        static HamJet::Types::HJTypes::JetAxis _measuringAxis;
        static HamJet::Types::HJTypes::CurrentBipolar _steeringEndStopsStartingCurrentMinus;
        static HamJet::Types::HJTypes::CurrentBipolar _steeringEndStopsStartingCurrentPlus;
        static HamJet::Types::HJTypes::CurrentBipolar _steeringIDeadbandStartingCurrentMinus;
        static HamJet::Types::HJTypes::CurrentBipolar _steeringIDeadbandStartingCurrentPlus;
        static HamJet::Types::HJTypes::CurrentBipolar _reverseEndStopsStartingCurrentMinus;
        static HamJet::Types::HJTypes::CurrentBipolar _reverseEndStopsStartingCurrentPlus;
        static HamJet::Types::HJTypes::CurrentBipolar _reverseIDeadbandStartingCurrentMinus;
        static HamJet::Types::HJTypes::CurrentBipolar _reverseIDeadbandStartingCurrentPlus;

        using ProcedureResultCallback = HamJet::RTE::Patterns::Function<void, HamJet::Types::AVX3Types::JetSetupResult>;
        // Procedure Result Callbacks
        static ProcedureResultCallback _measureIDeadbandResultCallback;
        static ProcedureResultCallback _measureEndStopsResultCallback;

        // Commands & Commanders for the Slave Nodes
        static HamJet::Protocols::AVX3Protocol::JetSetupParameterPairs _jetSetupCommand;
        static HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurementsParameterPairs _jetAxisMeasurementCommand;
        static HamJet::Comms::NMEA2000::Commander _slaveACommander;
        static HamJet::Comms::NMEA2000::Commander _slaveBCommander;

        // Tracking the step status from the Slave (JCU or CCU)
        static HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::AVX3Types::JetSetupResult> _stepResult;

        // Jet Setup STMs
        static MeasureEndStopsSTM _measureEndStopsSTM;
        static MeasureIDeadbandSTM _measureIDeadbandSTM;
        static HamJet::Types::AVX3Types::JetSetupResult _procedureResult;
    };

}
