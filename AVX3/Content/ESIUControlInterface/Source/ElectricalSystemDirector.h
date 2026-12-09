#pragma once
#include "HJDataUtilities/Polyglot.h"

#include "ElectricalSystemManager.h"
#include "ElectricalSystemModelDirector.h"
#include "DanfossParallelElectricalSystemManager.h"
#include "DanfossSeriesElectricalSystemManager.h"
#include "DanfossElectricMachineOnlyElectricalSystemManager.h"
#include "HJECSElectricalSystemManager.h"
#include "XCPElectricalSystemManager.h"

namespace AVX3
{
    class BatteryStringCycler;

    // A class that doesn't do anything apart from defining a strategy and delegating work to a manager
    class ElectricalSystemDirector : public HamJet::Data::Utilities::Polyglot<ElectricalSystemDirector, ElectricalSystemManager,
                                                                              DanfossSeriesElectricalSystemManager,
                                                                              DanfossParallelElectricalSystemManager,
                                                                              DanfossElectricMachineOnlyElectricalSystemManager,
                                                                              HJECSElectricalSystemManager,
                                                                              XCPElectricalSystemManager>
    {
    public:

        /// Handle new parameters are loaded
        ///
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        static const ElectricalSystemManagerDiagnostics& Diagnostics()
        {
            if ( Exists() )
            {
                return Instance();
            }
            return DefaultElectricalSystemManagerDiagnostics;
        }

        static ExternalSystemInterface ExternalCommunicationInterface()
        {
            if ( Exists() )
            {
                return Instance().ExternalCommunicationInterface();
            }
            return ExternalSystemInterface::None;
        }

        static HamJet::Types::HJTypes::ElectricalSystemScope Scope()
        {
            if ( !Exists() )
            {
                return HamJet::Types::HJTypes::ElectricalSystemScope::Unknown;
            }
            return Instance().Scope();
        }

        static const HamJet::Comms::Modbus::ModbusTCPClientDiagnostics* ECSClientDiagnostics( HamJet::Types::HJTypes::DiagnosticInstance instance )
        {
            return ElectricalSystemModelDirector::ECSClientDiagnostics( instance );
        }

        /// Return true if we have detected a loss of communications with the external system.
        /// This involves checking a set of Faults, including but not limited to the ECS Timeout Fault
        /// detected by the Electrical System Manager implementation.
        ///
        static bool ExternalCommunicationsLost();

        /// Direct passthrough of the function with the same name.
        /// @see ElectricalSystemManager::GeneratorStartedUnexpectedly();
        ///
        static bool GeneratorStartedUnexpectedly()
        {
            return Exists() && Instance().GeneratorStartedUnexpectedly();
        }

        /// Direct passthrough of the function with the same name.
        /// @see ElectricalSystemManager::GeneratorStoppedUnexpectedly();
        ///
        static bool GeneratorStoppedUnexpectedly()
        {
            return Exists() && Instance().GeneratorStoppedUnexpectedly();
        }

        /// Direct passthrough of the function with the same name.
        /// @see ElectricalSystemManager::BatteryStringIsDeadFlatAndGeneratorStarted();
        ///
        static bool BatteryStringIsDeadFlatAndGeneratorStarted( const BatteryStringCycler& cycler )
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().BatteryStringIsDeadFlatAndGeneratorStarted( cycler );
        }

        /// Direct passthrough of the function with the same name.
        /// @see ElectricalSystemManager::BatteryStringIsDeadFlatAndGeneratorAlreadyRunningOrFailedToStart();
        ///
        static bool BatteryStringIsDeadFlatAndGeneratorAlreadyRunningOrFailedToStart( const BatteryStringCycler& cycler )
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().BatteryStringIsDeadFlatAndGeneratorAlreadyRunningOrFailedToStart( cycler );
        }

        /// Direct passthrough of the function with the same name.
        /// @see ElectricalSystemManager::BatteryStringIsFlat();
        ///
        static bool BatteryStringIsFlat( const BatteryStringCycler& cycler )
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().BatteryStringIsFlat( cycler );
        }

        /// Direct passthrough of the function with the same name.
        /// @see ElectricalSystemManager::GeneratorStartedDueToBatteryFault();
        ///
        static bool GeneratorStartedDueToBatteryFault()
        {
            return Exists() && Instance().GeneratorStartedDueToBatteryFault();
        }

        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// Handler for changes to the Operating Condition to clear any commands on existing Stopped
        ///
        /// @param psignallingSTM    Pointer to the OperatingConditionSTM
        /// @param previous          Previous state of the state machine
        /// @param current           Current (new) state of the state machine
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

        /// @attribute Handler(ElectricMachineModeOutputUpdated, Function)
        ///
        static void HandleElectricMachineModeOutputUpdated( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                            HamJet::Types::HJTypes::ElectricMachineMode currentMode );

        /// @attribute Handler(ElectricalSystemDemandUpdated, Function)
        ///
        static void HandleElectricalSystemDemandUpdated( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Pass all subscribed Commands to the implemented handler. Templated to take advantage of the Manager interface's
        /// overload set.
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemControlOutput)
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemParametersOutput)
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemSeriesHybridOutput)
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemModuleManualControlOutput)
        ///
        template<typename ParameterPairs>
        static bool HandleCommand( const ParameterPairs& fields, HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
        {
            if ( Exists() )
            {
                return Instance().HandleCommand( fields, ack );
            }
            return false;
        }

    };
}
