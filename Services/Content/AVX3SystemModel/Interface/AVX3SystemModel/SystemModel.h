/// The Top-Level System Model.
///

#pragma once

// Includes
#include "HamRTime/Collections/Vector.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/UnitHeap.h"

#include "AVX3SystemModel/Layout/Source/Source.h"
#include "AVX3SystemModel/Layout/Area/Area.h"
#include "AVX3SystemModel/Layout/Area/EngineerHMI.h"
#include "AVX3SystemModel/Layout/DisplayController.h"
#include "AVX3SystemModel/Layout/Autopilot.h"
#include "AVX3SystemModel/Layout/AdvancedController.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "AVX3SystemModel/Layout/AutopilotController.h"
#include "AVX3SystemModel/Layout/RemoteErrorController.h"
#include "AVX3SystemModel/Layout/RemoteUnitMonitor.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"
#include "AVX3SystemModel/Layout/RemoteNetworkExtender.h"
#include "AVX3SystemModel/Layout/CombinedUnitMonitor.h"
#include "AVX3SystemModel/Layout/CrossBusUnitMonitor.h"
#include "AVX3SystemModel/Layout/AssociatedAlarmAckOrSilenceHMI.h"
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystemInterface.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystem.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/EnergyStorageSystem.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionErrorController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLineUnitMonitor.h"
#include "AVX3SystemModel/Layout/PropulsionLine/BackupDemandController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/BackupUnitMonitor.h"
#include "AVX3SystemModel/Layout/PropulsionLine/LocalDemandController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetReverse.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Engine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Gearbox.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ExternalHybridControlInterface.h"
#include "AVX3SystemModel/Layout/PropulsionLine/FFSController.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    /// The Top-Level System Model
    ///
    class SystemModel : public ISystemFunction
    {
    public:
        SystemModel() :
            _plocalDisplayController( nullptr ),
            _passociatedAlarmAckOrSilenceController( nullptr ),
            _plocalnotificationIndicator( nullptr )
        { }

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        /// Abstract Source Owner - not directly bound to any Unit.
        /// @see ISystemFunction::BoundUnit
        const Unit* BoundUnit() const override { return nullptr; }


        /// Clear the SystemModel to an original state (empty all the Lists).
        /// Doesn't have to do ANYTHING else - everything is constructed from NEW every time.
        ///
        void Clear();

        /// Get the name of the Control Station at the given indices.
        /// Returns ControlStationName::Unknown if the Control Station can't be found in the System Model
        ///
        HamJet::Types::HJTypes::ControlStationName ControlStationName( uint32_t areaIndex, uint32_t controlStationIndex ) const;

        /// Get the name of the Control Station at the given indices.
        /// Returns ControlStationName::Unknown if the Control Station can't be found in the System Model
        ///
        HamJet::Types::HJTypes::ControlStationName ControlStationName( GlobalControlStationIndex globalIndex ) const;

        /// Re-evaluate all ControlMethod Dependant Sources whenever the ControlMethod changes.
        /// Effectively has: attribute Handler(ControlMethodUpdated, Function)
        /// But we don't rely on that Triggers/Handlers infrastructure explicitly being used.
        static void HandleControlMethodUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Re-evaluate all FFSStatus Dependant Sources whenever the FFSStatus changes.
        /// Effectively has: attribute Handler(FFSStatusUpdated, Function)
        /// But we don't rely on that Triggers/Handlers infrastructure explicitly being used.
        static void HandleFFSStatusUpdated( FFSController& ffsController, const SourceEvents& eventFlags );

        // Properties
        IModelItem* FindSource( HamJet::Types::AVX3Types::DiagnosticCode code, ISystemFunction* powner, uint_fast8_t index = 0 );
        Area* FindArea( uint32_t areaIndex );
        EngineeringStation* FindEngineeringStation( uint32_t areaIndex, uint32_t engineeringStationIndex );
        EngineeringStation* FindEngineeringStation( EngineeringStation::GlobalEngineeringStationIndex globalIndex );
        ControlStation* FindControlStation( uint32_t areaIndex, uint32_t controlStationIndex );
        const ControlStation* FindControlStation( uint32_t areaIndex, uint32_t controlStationIndex ) const;
        ControlStation* FindControlStation( GlobalControlStationIndex globalIndex );
        const ControlStation* FindControlStation( GlobalControlStationIndex globalIndex ) const;
        OperatingPosition* FindOperatingPosition( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex );
        StandardControlSet* FindStandardControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex,
                                                    uint32_t standardControlSetIndex );
        StandardControlSet* FindStandardControlSet( uint32_t globalIndex );
        ThreeAxisControlSet* FindThreeAxisControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex,
                                                      uint32_t threeAxisControlSetIndex );
        ThreeAxisControlSet* FindThreeAxisControlSet( uint32_t globalIndex );
        TargetedControlSet* FindTargetedControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex );
        TargetedControlSet* FindTargetedControlSet( uint32_t globalIndex );
        NavigationControlSet* FindNavigationControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex );
        NavigationControlSet* FindNavigationControlSet( uint32_t globalIndex );
        RemoteControlSet* FindRemoteControlSet( uint32_t globalIndex );
        BackupControlSet* FindBackupControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t backupControlSetIndex );
        FireFightingControlSet* FindFireFightingControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t fifiControlSetIndex );
        SupportInterface* FindSupportInterface( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t supportInterfaceIndex );
        AdvancedController* FindAdvancedController( uint32_t advancedControllerIndex );
        Autopilot* FindAutopilot( uint32_t autopilotIndex = 0 );
        RemoteController* FindRemoteController( uint32_t remoteControllerIndex );
        RemoteDemandController* FindRemoteDemandController( uint32_t remoteControllerIndex );
        AutopilotController* FindAutopilotController( uint32_t remoteControllerIndex );
        RemoteErrorController* FindRemoteErrorController( uint32_t remoteControllerIndex );
        RemoteNotificationController* FindRemoteNotificationController( uint32_t remoteControllerIndex );
        RemoteUnitMonitor* FindRemoteUnitMonitor( uint32_t remoteUnitMonitorIndex );
        PropulsionLine* FindPropulsionLine( uint32_t propulsionLineIndex );
        PropulsionLine* FindPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location );
        const PropulsionLine* FindPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;
        PropulsionOutputController* FindPropulsionOutputController( uint32_t propulsionLineIndex );
        PropulsionOutputController* FindPropulsionOutputController( HamJet::Types::HJTypes::PropulsionLineLocation location );
        BackupDemandController* FindBackupDemandController( uint32_t propulsionLineIndex );
        LocalDemandController* FindLocalDemandController( uint32_t propulsionLineIndex );
        JetSteering* FindJetSteering( uint32_t propulsionLineIndex );
        JetReverse* FindJetReverse( uint32_t propulsionLineIndex );
        DualInput* FindDualInput( HamJet::Types::AVX3Types::DesignReference target );
        ExternalHybridControlInterface* FindExternalHybridControlInterface( uint32_t propulsionLineIndex );

        // Model
        // Just to reduce the noise and line length below, consider a SystemModel::ReferenceVector to be
        // identical to a HamJet::RTE::Collections::ReferenceVector
        template<typename T, uint32_t Capacity>
        using ReferenceVector = HamJet::RTE::Collections::ReferenceVector<T, Capacity>;

        using AreaVector = ReferenceVector<Area, SystemConstraints::MaximumAreas>;
        using AdvancedControllerVector = ReferenceVector<AdvancedController, SystemConstraints::MaximumAdvancedControllers>;
        using AutopilotVector = ReferenceVector<Autopilot, SystemConstraints::MaximumAutopilots>;
        using VesselIOExpanderVector = ReferenceVector<VesselIOExpander, SystemConstraints::MaximumVesselIOExpanders>;
        using RemoteControllerVector = ReferenceVector<RemoteController, SystemConstraints::MaximumRemoteControllers>;
        using PropulsionLineVector = ReferenceVector<PropulsionLine, SystemConstraints::MaximumPropulsionLines>;
        using RemoteNetworkExtenderVector = ReferenceVector<RemoteNetworkExtender, SystemConstraints::MaximumRemoteNetworkExtendersPerExtensionBus>;
        using ElectricalSystemInterfaceVector = ReferenceVector<ElectricalSystemInterface, SystemConstraints::MaximumElectricalSystemInterfaces>;

        AreaVector& Areas() { return _areas; }
        const AreaVector& Areas() const { return _areas; }

        AdvancedControllerVector& AdvancedControllers() { return _advancedControllers; }
        const AdvancedControllerVector& AdvancedControllers() const { return _advancedControllers; }

        AutopilotVector& Autopilots() { return _autopilots; }
        const AutopilotVector& Autopilots() const { return _autopilots; }

        VesselIOExpanderVector& VesselIOExpanders() { return _vesselIOExpanders; }
        const VesselIOExpanderVector& VesselIOExpanders() const { return _vesselIOExpanders; }

        RemoteControllerVector& RemoteControllers() { return _remoteControllers; }
        const RemoteControllerVector& RemoteControllers() const { return _remoteControllers; }

        // WARNING! Read this if you are dealing with a problem regarding propulsion line location on >2 jets system!
        // Propulsion Lines are not stored in the order of PropulsionLineLocation enum values in _propulsionLines.
        // We've been caught out so many times using propulsionLineIndex as the PropulsionLineLocation!
        PropulsionLineVector& PropulsionLines() { return _propulsionLines; }
        const PropulsionLineVector& PropulsionLines() const { return _propulsionLines; }

        RemoteNetworkExtenderVector& LocalRemoteNetworkExtenders() { return _localRemoteNetworkExtenders; }
        const RemoteNetworkExtenderVector& LocalRemoteNetworkExtenders() const { return _localRemoteNetworkExtenders; }
        RemoteNetworkExtenderVector& PeerRemoteNetworkExtenders() { return _peerRemoteNetworkExtenders; }
        ElectricalSystemInterfaceVector& ElectricalSystemInterfaces() { return _electricalSystemInterfaces; }
        const ElectricalSystemInterfaceVector& ElectricalSystemInterfaces() const { return _electricalSystemInterfaces; }
        const RemoteNetworkExtenderVector& PeerRemoteNetworkExtenders() const { return _peerRemoteNetworkExtenders; }

        // Flattened Model Collections (for quick iteration by Checks)
        using StandardControlSetVector = ReferenceVector<StandardControlSet, SystemConstraints::MaximumStandardControlSets>;
        using ThreeAxisControlSetVector = ReferenceVector<ThreeAxisControlSet, SystemConstraints::MaximumThreeAxisControlSets>;
        using TargetedControlSetVector = ReferenceVector<TargetedControlSet, SystemConstraints::MaximumTargetedControlSets>;
        using NavigationControlSetVector = ReferenceVector<NavigationControlSet, SystemConstraints::MaximumNavigationControlSets>;
        using OperatorHMIVector = ReferenceVector<OperatorHMI, SystemConstraints::MaximumOperatorHMIs>;
        using EngineerHMIVector = ReferenceVector<EngineerHMI, SystemConstraints::MaximumEngineerHMIs>;
        using UserHMIVector = ReferenceVector<UserHMI, SystemConstraints::MaximumUserHMIs>;
        using EngineeringStationVector = ReferenceVector<EngineeringStation, SystemConstraints::MaximumEngineeringStations>;
        using NotificationIndicatorVector = ReferenceVector<NotificationIndicator, SystemConstraints::MaximumNotificationIndicators>;
        // NOTE: TOTAL Control Stations - including External Control Interfaces
        using ControlStationVector = ReferenceVector<ControlStation, SystemConstraints::MaximumTotalControlStations>;

        StandardControlSetVector& StandardControlSets() { return _standardControlSets; }
        const StandardControlSetVector& StandardControlSets() const { return _standardControlSets; }
        ThreeAxisControlSetVector& ThreeAxisControlSets() { return _threeAxisControlSets; }
        const ThreeAxisControlSetVector& ThreeAxisControlSets() const { return _threeAxisControlSets; }
        TargetedControlSetVector& TargetedControlSets() { return _targetedControlSets; }
        const TargetedControlSetVector& TargetedControlSets() const { return _targetedControlSets; }
        NavigationControlSetVector& NavigationControlSets() { return _navigationControlSets; }
        const NavigationControlSetVector& NavigationControlSets() const { return _navigationControlSets; }
        // NOTE: This excludes Targeted and Navigation Control Sets because it is only used for RemoteActionMonitor setting up Guidance
        // Notifications - so really it's a count of GUIDABLE RemoteControlSets...
        uint32_t RemoteControlSetCount() const { return _standardControlSets.Count() + _threeAxisControlSets.Count(); }

        OperatorHMIVector& OperatorHMIs() { return _operatorHMIs; }
        const OperatorHMIVector& OperatorHMIs() const { return _operatorHMIs; }

        EngineerHMIVector& EngineerHMIs() { return _engineerHMIs; }
        const EngineerHMIVector& EngineerHMIs() const { return _engineerHMIs; }

        // PENDING: This is a small (23*4 bytes) waste of memory... It could be saved by adding a UserHMI::Type and adding Caster support,
        // at the expense of refactoring a bunch of other code.
        UserHMIVector& UserHMIs() { return _userHMIs; }
        const UserHMIVector& UserHMIs() const { return _userHMIs; }

        EngineeringStationVector& EngineeringStations() { return _engineeringStations; }
        const EngineeringStationVector& EngineeringStations() const { return _engineeringStations; }

        /// Notification Indicators owned by Operating Positions
        /// Does NOT include the LocalNotificationIndicator (if present) - use LocalNotificationIndicator to retireve that
        NotificationIndicatorVector& NotificationIndicators() { return _notificationIndicators; }
        const NotificationIndicatorVector& NotificationIndicators() const { return _notificationIndicators; }

        ControlStationVector& ControlStations() { return _controlStations; }
        const ControlStationVector& ControlStations() const { return _controlStations; }

        /// NOTE that currently we only ever build ONE of these for the LOCAL Unit - it's not a per-SDU thing.
        HamJet::Models::SystemModels::AVX3::DisplayController* LocalDisplayController() { return _plocalDisplayController; }
        const HamJet::Models::SystemModels::AVX3::DisplayController* LocalDisplayController() const { return _plocalDisplayController; }
        void SetLocalDisplayController( HamJet::Models::SystemModels::AVX3::DisplayController* plocalDisplayController )
            { _plocalDisplayController = plocalDisplayController; }

        // NOTE that currently we only ever build ONE of these for the input associated with the LOCAL Unit - it's not a per-XCIU thing.
        HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* AssociatedAlarmAckOrSilenceHMI() { return _passociatedAlarmAckOrSilenceController; }
        const HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* AssociatedAlarmAckOrSilenceHMI() const { return _passociatedAlarmAckOrSilenceController; }
        void SetAssociatedAlarmAckOrSilenceHMI( HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* passociatedAlarmAckOrSilenceController )
            { _passociatedAlarmAckOrSilenceController = passociatedAlarmAckOrSilenceController; }


        /// NOTE that SDUConsole and HRIURemoteInterface nodes only ever build ONE of these for the SDU at the LOCAL Operating Position
        /// Other nodes may build one per-SDU: those are accessed separately via NotificationIndicators()
        HamJet::Models::SystemModels::AVX3::NotificationIndicator* LocalNotificationIndicator() { return _plocalnotificationIndicator; }
        const HamJet::Models::SystemModels::AVX3::NotificationIndicator* LocalNotificationIndicator() const { return _plocalnotificationIndicator; }
        void SetLocalNotificationIndicator( HamJet::Models::SystemModels::AVX3::NotificationIndicator* pnotificationIndicator )
        {
            _plocalnotificationIndicator = pnotificationIndicator;
        }


        // This is intended to be called by NodeTracker when it sees the first valid Design Reference for a Unit.
        // This looks for that Unit in the System Model and if it exists, the physical Unit gets bound to it's relevant Source Owner(s).
        // SystemModel is built directly after NodeTracker is Clear()ed, and in the same thread as NodeTracker message Handlers - so the
        // SystemModel will ALWAYS be built when the NodeTracker sees something for the first time.
        void BindSystemFunctions( Unit& unit );

        // This is intended to be called by NodeTracker when it first Acquires a unit.
        void BindLocalFunctions( Unit& unit );

        // Helper function to get the mux owning node of the system function provider.
        static const HamJet::Models::SystemModels::AVX3::Node* MuxOwningNode( const ISystemFunction& function );

    private:

        static const bool _Trace = false;

        static constexpr DualInput::UnitConfiguration _AllUnitConfigurations[] = { DualInput::UnitConfiguration::Combined,
                                                                                   DualInput::UnitConfiguration::Reverse,
                                                                                   DualInput::UnitConfiguration::Throttle,
                                                                                   DualInput::UnitConfiguration::Mixed
                                                                                 };

        // Never copy or move a System Model 'cause we should always be using references to it!
        SystemModel( const SystemModel& other ) = delete;
        SystemModel( const SystemModel&& other ) = delete;

        // Model
        AreaVector _areas;
        AdvancedControllerVector _advancedControllers;
        AutopilotVector _autopilots;
        VesselIOExpanderVector _vesselIOExpanders;
        RemoteControllerVector _remoteControllers;
        PropulsionLineVector _propulsionLines;
        RemoteNetworkExtenderVector _localRemoteNetworkExtenders;
        RemoteNetworkExtenderVector _peerRemoteNetworkExtenders;
        ElectricalSystemInterfaceVector _electricalSystemInterfaces;
        // NOTE that currently we only ever build ONE of these for the LOCAL Unit - it's not a per-SDU thing.
        HamJet::Models::SystemModels::AVX3::DisplayController* _plocalDisplayController;
        // NOTE that currently we only ever build ONE of these for the input associated with the LOCAL Unit - it's not a per-XCIU thing.
        HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* _passociatedAlarmAckOrSilenceController;
        // NOTE that SDUConsole and HRIURemoteInterface nodes only ever build ONE of these for the SDU at the LOCAL Operating Position
        HamJet::Models::SystemModels::AVX3::NotificationIndicator* _plocalnotificationIndicator;

        // Flattened Model Collections (for quick iteration by Checks)
        StandardControlSetVector _standardControlSets;
        ThreeAxisControlSetVector _threeAxisControlSets;
        TargetedControlSetVector _targetedControlSets;
        NavigationControlSetVector _navigationControlSets;
        OperatorHMIVector _operatorHMIs;
        EngineerHMIVector _engineerHMIs;
        UserHMIVector _userHMIs;
        EngineeringStationVector _engineeringStations;
        NotificationIndicatorVector _notificationIndicators;
        ControlStationVector _controlStations;

        /// Bind each type of Unit to its designed System Functions:
        void BindACU( AdvancedControlUnit& acu );
        void BindBIU( BackupInputUnit& biu );
        void BindCCU( CombinedControlUnit& ccu );
        void BindDLU( DualLeverUnit& dlu );
        void BindDPIU( DirectPropulsionInterfaceUnit& unit );
        void BindFFCU( FireFightingControlUnit& ffcu );
        void BindHJU( HelmJoystickUnit& hju );
        void BindHRIU( HandheldRemoteInterfaceUnit& hriu );
        void BindHTU( HelmTillerUnit& htu );
        void BindHWU( HelmWheelUnit& hwu );
        void BindESIU( ElectricalSystemInterfaceUnit& esiu );
        void BindJCU( JetControlUnit& jcu );
        void BindLCU( LocalControlUnit& lcu );
        void BindMBU( MouseBoatUnit& mbu );
        void BindMJU( ManoeuvringJoystickUnit& mju );
        void BindNTU( NetworkTeeUnit& ntu );
        void BindPCU( PropulsionControlUnit& pcu );
        void BindPCXU( PropulsionControlExpansionUnit& pcxu );
        void BindSDU( StationDisplayUnit& sdu );
        void BindSJU( SteeringJoystickUnit& sju );
        void BindSTU( SupportToolUnit& stu );
        void BindVCU( VesselControlUnit& vcu );
        void BindVDRIU( VoyageDataRecorderInterfaceUnit& vdriu );
        void BindXCIU( ExternalControlInterfaceUnit& xciu );
        void BindXIU( ExternalInterfaceUnit& xiu );

        /// Bind each type of Unit to its Local Functions:
        void BindSDULocalFunctions( StationDisplayUnit& sdu );

        /// Bind a unit to the SystemFunction in the array given where the Provider Reference
        /// of the System Function matches the Design Reference of the unit.
        /// Templated so that it has access to the specific BindSourceOwner overloads for the actual
        /// unit type. The implementation is in the .cpp file as it's only used internally.
        ///
        /// This function can reduce boilerplate where there is a simple relationship between units and system functions.
        /// More complex relationships will require custom implementations to handle the details.
        ///
        template<typename UnitT, typename ArrayT>
        bool BindToDesignedSystemFunction( UnitT& unit, ArrayT& systemFunctionArray );

        // Standard logging functions
        void LogBindingStart( Unit& unit, const char* pfunctionContext );
        void LogBindingResult( bool success );
        void LogNotImplemented( Unit& unit, const char* pfunctionContext );

        /// List 'Find' Predicate used for matching to the correct Unit by Design Reference
        /// Example Usage:
        /// SystemModels::AVX3::RemoteController* premoteController =
        /// _psystemModel->RemoteControllers().Find( MatchByReference, designRef );
        ///
        template<typename BoundSourceOwnerT>
        static bool MatchByReference( const BoundSourceOwnerT& item, const HamJet::Types::AVX3Types::DesignReference& target )
        {
            return ( item.ProviderReference() == target );
        }

        /// List 'Find' Predicate used for matching to the correct Unit by Design Reference and OperatorHMIRole
        static bool MatchByReferenceAndRole( const OperatorHMI& item, const HamJet::Types::AVX3Types::DesignReference& target,
                                             const HamJet::Types::AVX3Types::OperatorHMIRole& role )
        {
            return ( ( item.Role == role ) && ( item.ProviderReference() == target ) );
        }

        /// List 'Find' Predicate used for matching to the correct Propulsion-Line by JCU Steering Design Reference
        ///
        static bool MatchPropulsionLineJetSteeringByReference( const PropulsionLine& item,
                                                               const HamJet::Types::AVX3Types::DesignReference& target )
        {
            return ( item.JetSteering() != nullptr ) && ( item.JetSteering()->ProviderReference() == target);
        }

        /// List 'Find' Predicate used for matching to the correct Propulsion-Line by JCU Reverse Design Reference
        ///
        static bool MatchPropulsionLineJetReverseByReference( const PropulsionLine& item,
                                                              const HamJet::Types::AVX3Types::DesignReference& target )
        {
            return ( item.JetReverse() != nullptr ) && ( item.JetReverse()->ProviderReference() == target);
        }

        /// List 'Find' Predicate used for matching to the correct Propulsion-Line by LCU Design Reference
        ///
        static bool MatchPropulsionLineLocalDemandControllerByReference( const PropulsionLine& item,
                                                                         const HamJet::Types::AVX3Types::DesignReference& target )
        {
            return ( item.LocalDemandController() != nullptr ) &&
                   ( item.LocalDemandController()->ProviderReference() == target);
        }

        /// List 'Find' Predicate used for matching to the correct Propulsion-Line by PCXU Design Reference
        ///
        static bool MatchPropulsionLineIOExpanderByReference( const PropulsionLine& item,
                                                              const HamJet::Types::AVX3Types::DesignReference& target )
        {
            return ( item.IOExpander() != nullptr ) && ( item.IOExpander()->ProviderReference() == target );
        }

        /// List 'Find' Predicate used for matching to the correct Propulsion-Line by DPIU Design Reference
        /// NOTE that this only finds the correct *Propulsion-Line* - a search of the DirectPropulsionController's will then be required
        /// to find the correct System Function match.
        ///
        static bool MatchPropulsionLineByDirectControllerReference( const PropulsionLine& item,
                                                                    const HamJet::Types::AVX3Types::DesignReference& target )
        {
            return ( item.DirectPropulsionController( target ) != nullptr );
        }

    };

}
// namespace HamJet::Models::SystemModels::AVX3
