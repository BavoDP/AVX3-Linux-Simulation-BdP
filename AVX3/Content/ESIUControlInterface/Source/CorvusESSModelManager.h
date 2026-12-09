/// ESIU Control Interface Corvus ESS Model Manager
///
/// Manages the model of the Corvus ESS that a ESIUControlInterface has
///

#pragma once

// Includes
#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Collections/Vector.h"
#include "Cyclers.h"

#include "CorvusESSModel/CorvusESSModel.h"
#include "CorvusESSModel/BatterySystemController.h"
#include "CorvusESSModel/BatteryString.h"
#include "CorvusESSModel/BackupBatterySystemController.h"
#include "CorvusESSModel/BatteryStack.h"
#include "AVX3NodeRecords/ESIUControlInterfaceNodeRecord.h"
#include "CorvusESSModel/RedundantModbusInterface.h"


namespace AVX3
{
class CorvusESSModelManager : public HamJet::RTE::Patterns::Highlander<CorvusESSModelManager>
{
public:
    CorvusESSModelManager() :
        _modelItemHeap( _modelItemMemory, _RequiredSizeOfModelItemHeap ),
        _modbusClientHeap( _modbusClientMemory, _RequiredSizeOfModbusClientHeap ),
        _dyfunctionalSourceID( HamJet::Types::HJTypes::DiagnosticCode::None )
    {
    }

    using CorvusESSBindingSection = ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection;
    using BSCModbusParameterData = ESIUControlInterfaceNodeRecord::ParametersSection::
                                   ElectricalControlSystemSection::BSCModbusTCPSocketSequenceData;

    /// Get whether the Parameters are supported.
    /// Returns a diagnostic string if they are not, nullptr otherwise.
    ///
    static const char* ParametersAreSupported( const CorvusESSBindingSection& binding, const BSCModbusParameterData& parameters );

    /// Handle new parameters are loaded - calls UpdateSystemModel
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// This only checks the Heartbeats from the clients, which are only incremented once a second.
    /// There's no need for this to be a fast tick.
    /// If there is redundancy available, the switching is performed on this tick.
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Tick();
    static_assert( HamJet::Comms::Modbus::MonitoredModbusInterface::ExpectedTickPeriod == 1000 );

    /// (Re)Build the SystemModel
    ///
    void UpdateSystemModel();

    /// Check if any sources in this Model have lost functionality
    ///
    bool LostFunctionality();

    /// Check all of the Heaps we own to see if any have failed to acquire
    ///
    bool FailedToAcquire() const
    {
        return _modelItemHeap.FailedToAcquire();
    }

    HamJet::Models::System::CorvusESS::CorvusESSModel& SystemModel() { return _model; }

    // PENDING: This will return the active client. We may also want to expose the backup client, or the Primary and Secondary clients specifically.
    const HamJet::Comms::Modbus::ModbusTCPClientDiagnostics* ClientDiagnostics( HamJet::Types::HJTypes::DiagnosticInstance instance ) const;

    using InterfaceStatus = HamJet::Models::System::CorvusESS::RedundantModbusInterface::Status;

    // Each Redundant Modbus Interface has a Status corresponding to the Connection to the Modbus Server,
    // which is based on combining the presence or absence of ConnectionFaults on the underlying Monitored Modbus TCP Clients.
    // Returns whether any of the Redundant Modbus Interfaces have a Status that matches the value passed in.
    bool AnyInterfaceConnectionStatusIs( InterfaceStatus status ) const;

    // Each Redundant Modbus Interface has a Status corresponding to the reliability of the Connection to the Modbus Server,
    // which is based on combining the presence or absence of IntermittentConnection on the underlying Monitored Modbus TCP Clients.
    // Returns whether any of the Redundant Modbus Interfaces have a Status that matches the value passed in.
    bool AnyInterfaceConnectionReliabilityStatusIs( InterfaceStatus status ) const;

    // Each Redundant Modbus Interface has a Status corresponding to the Communication to the Modbus Server,
    // which is based on combining the presence or absence of CommunicationFaults on the underlying Monitored Modbus TCP Clients.
    // Returns whether any of the Redundant Modbus Interfaces have a Status that matches the value passed in.
    bool AnyInterfaceCommunicationStatusIs( InterfaceStatus status ) const;

    // Each Redundant Modbus Interface has a Status corresponding to the BSC Heartbeat from the Modbus Server,
    // which is based on combining the presence or absence of Heartbeat Functionality on each of the redundant BSCs.
    // Returns whether any of the Redundant Modbus Interfaces have a Status that matches the value passed in.
    bool AnyInterfaceBSCStatusIs( InterfaceStatus status ) const;

    // Does any interface have at least some level of communication to the BSC?
    // Will return true if an interface has communication, even if it is not redundant and/or the BSc has timed out
    // This cannot be derived using the above methods as "CommunicationStatus" failure is masked on "ConnectedStatus" failure
    bool AnyInterfaceHasBSCCommunications() const;

    /// Does the Interface referenced by the given cycler have InterfaceStatus::RedundancyLost,
    /// for any of the Connection, Communication, or BSC levels?
    /// Excludes the Connection Reliability Status.
    ///
    bool InterfaceRedundancyLost( const BatteryStringGroupCycler& cycler );

    /// Does the Interface referenced by the given cycler have InterfaceStatus::LostFunctionality,
    /// for any of the Connection, Communication, or BSC levels?
    ///
    bool InterfaceFunctionalityLost( const BatteryStringGroupCycler& cycler );

    static bool IsGen1Interface();
    static bool IsGen4Interface();

private:
    static const bool _Trace = false;

    /// Clear the contained model, and reclaim everything it acquired back into
    /// the model item heap. Doesn't have to do anything else - everything is
    /// constructed from new every time.
    ///
    void ClearModel();

    /// Pre-populate the Modbus Interfaces.
    /// The Socket (IP Address and Port for each BSC), will be initialised from the ESIUControlInterfaceParameters and Heartbeat will be prepared with an initial countdown,
    ///
    /// Must be called ONCE before accessing the _interfaces, on a System Model rebuild.
    ///
    void PrepareModbusInterfaces();

    /// Build a model of a control system from Binding Data.
    /// Protected so inheriting classes can decide whether to build directly, or from a Trigger.
    ///
    void BuildSystemModel();

    /// Notify other classes that the System Model this class manages has been updated
    ///
    /// @attribute Trigger(CorvusESSModelUpdated, Function)
    ///
    static void CorvusESSModelUpdated();

    bool InterfaceHasStatus( const BatteryStringGroupCycler& cycler, const InterfaceStatus status );

    HamJet::Models::System::CorvusESS::BatteryStringGroup* BuildGen1BatteryStringGroup( uint8_t stringGroupIndex,
                                                                                        HamJet::Comms::Modbus::ModbusTCPClient& client );
    HamJet::Models::System::CorvusESS::BatteryStringGroup* BuildGen4BatteryStringGroup( uint8_t stringGroupIndex,
                                                                                        HamJet::Comms::Modbus::ModbusTCPClient& client,
                                                                                        HamJet::Comms::Modbus::ModbusTCPClient* psecondaryClient );

    HamJet::Models::System::CorvusESS::BatteryString* BuildGen1BatteryString( uint8_t stringIndex, HamJet::Comms::Modbus::ModbusTCPClient& client,
                                                                              const HamJet::Models::System::CorvusESS::BatterySystemController& controller );
    HamJet::Models::System::CorvusESS::BatteryString* BuildGen4BatteryString( uint8_t stringIndex, HamJet::Comms::Modbus::ModbusTCPClient& client,
                                                                              const HamJet::Models::System::CorvusESS::BatterySystemController& controller );

    HamJet::Models::System::CorvusESS::BatteryStack* BuildGen4BatteryStack( uint8_t stringGroupIndex, HamJet::Comms::Modbus::ModbusTCPClient& client );

    /// Model Item Heap Sizing Helpers.
    /// The Model Item Source Owner Heap for a given inheriting class can be
    /// sized by summing the sizes below for all of the required items
    /// in the particular model.

    static constexpr uint32_t _MaximumBatterySystemControllerSize =
        ( sizeof( HamJet::Models::System::CorvusESS::BatterySystemController ) *
            HamJet::Models::System::CorvusESS::SystemConstraints::MaximumBatterySystemControllers );

    static constexpr uint32_t _MaximumBackupBatterySystemControllerSize =
        ( sizeof( HamJet::Models::System::CorvusESS::BackupBatterySystemController ) *
          HamJet::Models::System::CorvusESS::SystemConstraints::MaximumBatterySystemControllers );

    static constexpr uint32_t _MaximumBatteryStringHeapSize =
        ( sizeof( HamJet::Models::System::CorvusESS::BatteryString ) *
          HamJet::Models::System::CorvusESS::SystemConstraints::MaximumBatteryStrings );

    static constexpr uint32_t _MaximumBatteryStringGroupHeapSize =
        ( sizeof( HamJet::Models::System::CorvusESS::BatteryStringGroup ) *
          HamJet::Models::System::CorvusESS::SystemConstraints::MaximumBatteryStringGroups );

    static constexpr uint32_t _MaximumBatteryStackHeapSize =
        ( sizeof( HamJet::Models::System::CorvusESS::BatteryStack ) *
          HamJet::Models::System::CorvusESS::SystemConstraints::MaximumBatteryStacks );

    // Model item heap
    HamJet::RTE::Memory::Heap _modelItemHeap;
    static const uint32_t _RequiredSizeOfModelItemHeap =
        _MaximumBatterySystemControllerSize +
        _MaximumBackupBatterySystemControllerSize +
        _MaximumBatteryStringHeapSize +
        _MaximumBatteryStringGroupHeapSize+
        _MaximumBatteryStackHeapSize;
    uint8_t _modelItemMemory[_RequiredSizeOfModelItemHeap];

    HamJet::Models::System::CorvusESS::CorvusESSModel _model;

    // There is one (potentially redundant) Modbus Interface per Battery System Controller:
    static uint32_t constexpr _MaximumModbusInterfaces = HamJet::Models::System::CorvusESS::SystemConstraints::MaximumBatterySystemControllers;

    using RedundantModbusInterface = HamJet::Models::System::CorvusESS::RedundantModbusInterface;
    // Modbus Client Heap
    HamJet::RTE::Memory::Heap _modbusClientHeap;
    static constexpr uint32_t _RequiredSizeOfModbusClientHeap =
        RedundantModbusInterface::RequiredSizeOfModbusClientHeap *
        _MaximumModbusInterfaces;
    uint8_t _modbusClientMemory[_RequiredSizeOfModbusClientHeap];

    HamJet::RTE::Collections::FixedSizeVector<RedundantModbusInterface, _MaximumModbusInterfaces> _interfaces;

    HamJet::Types::HJTypes::DiagnosticCode _dyfunctionalSourceID;
};

}
