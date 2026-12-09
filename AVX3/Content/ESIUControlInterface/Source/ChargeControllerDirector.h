#pragma once
#include "HJDataUtilities/Polyglot.h"

#include "ChargeControllerManager.h"
#include "InTechCCLManager.h"
#include "XCPElectricalSystemManager.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    // A class that doesn't do anything apart from defining a strategy and delegating work to a manager
    // Right now there is only one implementation, but there may validly be none as well.
    class ChargeControllerDirector : public HamJet::Data::Utilities::Polyglot<ChargeControllerDirector, ChargeControllerManager,
                                                                              InTechCCLManager>
    {
    public:
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();


        static_assert( ChargeControllerManager::ExpectedFastTickRate == 10, "Tick rate here must match the Expected Rate" );

        /// @attribute Handler(CommandTick, 10)
        ///
        static void FastTick();

        static_assert( ChargeControllerManager::ExpectedSlowTickRate == 100, "Tick rate here must match the Expected Rate" );

        /// @attribute Handler(CommandTick, 100)
        ///
        static void SlowTick();

        /// @attribute Handler(ElectricalSystemDemandUpdated, Function)
        ///
        static void HandleElectricalSystemDemandUpdated( const HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Returns an empty set of flags (0) if no Instance is fitted.
        /// Just for convenience.
        ///
        static ChargeControllerManager::InletStatusFlags InletStatusFlags()
        {
            return Exists() ? Instance().InletStatus() : ChargeControllerManager::InletStatusFlags{};
        }

        /// Get whether any Plug is Locked.
        /// If a Plug is Locked, that means that the Shore Charging sequence is either:
        /// Waiting for our Electrical System to be Ready (DCLink and Batteries online, Gensets not running (if fitted)),
        /// Waiting for Pre-charge,
        /// Waiting for the Insulation Monitor to be disabled,
        /// Closing the High Voltage contactors,
        /// Charging,
        /// Performing welding detection,
        /// Opening the High Voltage contactors
        /// Waiting for the inlet voltage to drop,
        /// Waiting for the lock to open.
        ///
        /// During this entire window, Gensets (if fitted) must be interlocked.
        /// This is just a small convenience function, but it provides a good place for this comment.
        ///
        static bool PlugIsLocked()
        {
            return InletStatusFlags().Contains( ChargeControllerManager::InletStatusFlags::EnumT::PlugLocked );
        }

        /// Returns the number of inlets fitted to this electrical system.
        /// Returns 0 if no shore charging system is fitted.
        ///
        static uint32_t InletCount()
        {
            return Exists() ? Instance().InletCount() : 0;
        }

        /// vessel wide ShoreCharging Diagnostic
        static const ShoreChargingDiagnostics& Diagnostics()
        {
            if ( Exists() )
            {
                return Instance();
            }
            return DefaultShoreChargingDiagnostic;
        }

        /// Inletspecific Diagnostic
        static const InletDiagnostics* GetInletDiagnostics( HamJet::Types::HJTypes::DiagnosticInstance instance )
        {
            if ( Exists() )
            {
                return Instance().Diagnostics( instance );
            }
            return nullptr;
        }

        /// Direct passthrough of the function with the same name.
        /// @see ChargeControllerManager::HighVoltageContactorsAreUnderconnected();
        ///
        static bool HighVoltageContactorsAreUnderconnected()
        {
            return Exists() && Instance().HighVoltageContactorsAreUnderconnected();
        }

        /// Direct passthrough of the function with the same name.
        /// @see ChargeControllerManager::DisableInsulationMonitoring();
        ///
        static bool DisableInsulationMonitoring()
        {
            return Exists() && Instance().DisableInsulationMonitoring();
        }

        /// Pass all subscribed Commands to the implemented handler. Templated to take advantage of the Manager interface's
        /// overload set.
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNShoreChargingInterfaceOverrides)
        ///
        template<typename ParameterPairs>
        static bool HandleCommand( const ParameterPairs& fields, HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
        {
            if ( Exists() )
            {
                Instance().HandleCommand( fields, ack );
            }
            // This is a Command - we ALWAYS send an Ack
            return true;
        }
    };
}

