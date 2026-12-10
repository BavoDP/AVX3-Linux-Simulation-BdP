/// A single Propulsion Line in the System Model - Bound to a Propulsion Control Unit or Combined Control Unit.
/// Also serves as a bound parent for all other Propulsion-Line Source Owners.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Layout/Source/ListSource.h"

#include "AVX3Protocol/Protocol.h"

#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Collections/Vector.h"

#include "HJTypes/Types.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class SystemModel;
    class PropulsionOutputController;
    class PropulsionErrorController;
    class PropulsionLineUnitMonitor;
    class BackupDemandController;
    class BackupUnitMonitor;
    class LocalDemandController;
    class JetSteering;
    class JetReverse;
    class Engine;
    class Gearbox;
    class FFSController;
    class IOExpander;
    class DirectPropulsionController;
    class ElectricMachineInterface;
    class ExternalHybridControlInterface;
    class ElectricalSystemController;


    /// Collection of Indication Feedback related Sources
    /// Grouped together so they can be added or left out as a group
    struct IndicationFeedbackSources
    {
    public:
        explicit IndicationFeedbackSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> IndicationOpenLoopSteeringFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> IndicationOpenLoopReverseFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolarShortish> IndicationSteeringFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolarShortish> IndicationReverseFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::RPM> IndicationJetShaftSpeedFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageShort> IndicationElectricThrottleContributionFeedback;
    };

    /// Collection of 'Common' Control Feedback related Sources
    /// Grouped together so they can be added or left out as a group
    struct CommonControlFeedbackSources
    {
    public:
        explicit CommonControlFeedbackSources( AVX3PotentialSourceData& groupedSourceData );
        GroupedAutoSource<HamJet::Types::HJTypes::Signal> ControlThrottleFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::GearboxState> ControlShaftEngagementFeedback;
        GroupedAutoSource<bool> ControlForcedNeutral;
        GroupedAutoSource<bool> ControlGearShiftInhibited;
        GroupedAutoSource<bool> GearboxHighRatioIsEngaged;
    };

    /// Collection of Control Feedback related Sources
    /// Grouped together so they can be added or left out as a group
    struct ControlFeedbackSources
    {
    public:
        ControlFeedbackSources( AVX3PotentialSourceData& directSurfaceGroupData, AVX3PotentialSourceData& vectorGroupData );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> ControlSteeringFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> ControlReverseFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> ControlXFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::SignalBipolar> ControlYFeedback;
    };

    /// Collection of Shaft Engagement Control related Sources
    /// Grouped together so they can be added or left out as a group
    struct ShaftEngagementControlStatusSources
    {
    public:
        explicit ShaftEngagementControlStatusSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::AVX3Types::GearboxControlStatus> RemoteGearboxControlStatus;
        GroupedAutoSource<bool> BackupGearboxControlAvailable;
        GroupedAutoSource<bool> LocalGearboxControlAvailable;
    };

    /// Collection of Emergency Disengage related Sources
    /// Grouped together so they can be added or left out as a group
    struct EmergencyDisengageSources
    {
    public:
        explicit EmergencyDisengageSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> IndicateEmergencyDisengageActive;
        GroupedAutoSource<bool> EmergencyDisengageIsInProgress;
    };

    /// Collection of Propulsion-Line Supply related Sources
    /// Grouped together so they can be added or left out as a group
    struct SupplyABSources
    {
    public:
        explicit SupplyABSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::Voltage> SupplyAVoltage;
        GroupedAutoSource<HamJet::Types::HJTypes::Voltage> SupplyBVoltage;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> SupplyAStatus;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> SupplyBStatus;
    };

    /// Collection of Propulsion-Line Sources related to Hybrid Output Controller
    /// Grouped together so they can be added or left out as a group
    struct HybridOutputSources
    {
    public:
        explicit HybridOutputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::AVX3Types::PropulsionLinePowerMode> PowerMode;
        GroupedAutoSource<bool> HybridDieselIsAvailable;
        GroupedAutoSource<bool> HybridElectricIsAvailable;
        GroupedAutoSource<bool> HybridGenerationIsAvailable;
        GroupedAutoSource<bool> HybridBoostIsAvailable;
        GroupedAutoSource<bool> PowerModeIsLocked;
        GroupedAutoSource<bool> ZeroThrustElectricStopIsActive;
        // PENDING: These do come in the same message so they do fit in this group,
        // but could be moved into their own group if the functionality needs to be used outside of EHX.
        GroupedAutoSource<HamJet::Types::AVX3Types::PropulsionLineEvent> UpcomingEvent;
        GroupedAutoSource<HamJet::Types::HJTypes::TimeIntervalShorter> UpcomingEventCountdown;
    };

    /// Collection of Propulsion-Line Sources related to an Electric Machine
    /// Grouped together so they can be added or left out as a group
    struct ElectricMachineStatusSources
    {
    public:
        explicit ElectricMachineStatusSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> ForcedNeutral;
        GroupedAutoSource<bool> InLocal;
    };

    /// Collection of Propulsion-Line Sources which indicate the Next Mode the Propulsion-Line will
    /// enter when the current mode stops requesting.
    /// Grouped together so they can be added or left out as a group
    struct NextModeSources
    {
    public:
        explicit NextModeSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::AVX3Types::PropulsionLineMode> NextMode;
        GroupedAutoSource<HamJet::Types::HJTypes::DirectPropulsionControlPriority> NextDirectPropulsionPriority;
    };

    /// Collection of Propulsion-Line Sources related to DP Interfaces
    /// Grouped together so they can be added or left out as a group
    struct DPInterfaceSources
    {
    public:
        explicit DPInterfaceSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> DPIsAvailable;
        GroupedAutoSource<bool> DPIsOverridden;
        GroupedAutoSource<uint8_t> DPxIsAllowedFlags;
        GroupedAutoSource<HamJet::Types::HJTypes::AngleDegreesBipolar> AzimuthFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::Signal> MagnitudeFeedback;
    };


    /// Collection of Shaft related Sources
    /// Grouped together so they can be added or left out as a group
    struct ShaftStatusSources
    {
    public:
        explicit ShaftStatusSources( AVX3PotentialSourceData& groupedSourceData );
        GroupedAutoSource<HamJet::Types::HJTypes::ShaftBrakeStatus> ShaftBrakeStatus;
        GroupedAutoSource<bool> PowerLimitIsActive;
    };

    /// A single Propulsion Line in the System Model - Bound to a Propulsion Control Unit.
    /// Also serves as a bound parent for all other Propulsion-Line Source Owners.
    ///
    class PropulsionLine : public SystemFunction
    {
    public:
        PropulsionLine();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // It is important that this function is ONLY called in SystemModel::HandleControlMethodUpdated
        // otherwise the change detection in that function won't work properly!
        void EnableDisableControlMethodDependentSources( HamJet::Types::HJTypes::ControlMethod method );

        /// 'Bound Location' is set according to the Binding Data. The PropulsionControlUnit has a
        /// 'Reported Location' - which is what the Unit thinks its location is.
        HamJet::Types::HJTypes::PropulsionLineLocation BoundLocation() const { return _boundLocation; }
        void SetBoundLocation( HamJet::Types::HJTypes::PropulsionLineLocation boundLocation ) { _boundLocation = boundLocation; }

        HamJet::Types::HJTypes::JetRole Role() const { return _role; }
        void SetRole( HamJet::Types::HJTypes::JetRole role ) { _role = role; }

        bool ShaftEngagementControlIsFitted() const { return _shaftEngagementControlIsFitted; }
        void SetShaftEngagementControlIsFitted( bool isFitted ) { _shaftEngagementControlIsFitted = isFitted; }

        // For internal combustion vessels, this controls whether Backflush is available
        // For hybrids, this controls whether Backflush is available when in Diesel/Generation/Boost modes
        // For electric, Backflush may be available either by Gearbox Backflush or Electric Backflush
        // To determine if Backflush is available, use BackflushControlIsAvailableNow
        void SetGearboxBackflushIsFitted( bool isFitted ) { _gearboxBackflushIsFitted = isFitted; }

        // For internal combustion vessels, this has no effect
        // For hybrids, this controls whether Backflush is available when in Electric modes
        // For electric, Backflush may be available either by Gearbox Backflush or Electric Backflush
        // To determine if Backflush is available, use BackflushControlIsAvailableNow
        void SetElectricBackflushIsFitted( bool isFitted ) { _electricBackflushIsFitted = isFitted; }

        /// Is backflush control available given the current power mode and propulsion line mode?
        /// The current power mode only comes into play for Parallel/External hybrid, and if the source is not functional
        /// this method will assume the mode isn't Electric.
        /// The current propulsion-line mode is only relevant for External hybrid, and if the source is not functional
        /// this method will assume the mode isn't Backup or Local.
        /// An invalid VesselPropulsionType will assume Diesel-only
        ///
        bool BackflushControlIsAvailableNow( HamJet::Types::HJTypes::VesselPropulsionType propulsionType ) const;

        /// Does the backflush availability depend on power mode?
        bool BackflushAvailabilityDependsOnPowerMode( HamJet::Types::HJTypes::VesselPropulsionType propulsionType ) const;

        // 'Derive' the Reverse Duct Feedback from the Boost Jet Shaft Engagement State.
        // This will be the same as the Reverse Duct Control Feedback but in the same units as Indication Feedback, and always
        // available (even when SRT Control Feedback is not being received). It is available for use when:
        //  a) It is regarded as too expensive to add *ALL* of the Control Feedbacks just to get Reverse; and/or
        //  2) Feedback is required in *ALL* Control Modes - even Vectored...
        HamJet::Types::HJTypes::PercentageBipolarShortish BoostJetDerivedReverseFeedback() const;

        // Sources
        // These Sources are MANDATORY - no need to Add them
        const Source<HamJet::Types::AVX3Types::PropulsionLineMode>& Mode() const { return _mode; }
        const Source<bool>& PropulsionLineIndicationIsEnabled() const { return _propulsionLineIndicationIsEnabled; }

        const Source<bool>& IndicateEmergencyDisengageActive() const;
        const Source<bool>& EmergencyDisengageIsInProgress() const;
        void AddEmergencyDisengageSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfEmergencyDisengageSources = sizeof( EmergencyDisengageSources );

        const Source<bool>& InterlocksOverridden() const;
        void AddInterlocksOverriddenSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfInterlocksOverriddenSource = sizeof( GroupedAutoSource<bool> );

        const Source<bool>& JetSetupInProgress() const;
        void AddJetSetupInProgressSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfJetSetupInProgressSource = sizeof( GroupedAutoSource<bool> );

        const Source<HamJet::Types::HJTypes::DirectPropulsionControlPriority>& DirectPropulsionInControlPriority() const;
        void AddDirectPropulsionInControlPrioritySource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfDirectPropulsionInControlPrioritySource = sizeof( GroupedAutoSource<HamJet::Types::HJTypes::DirectPropulsionControlPriority> );

        const Source<HamJet::Types::AVX3Types::PropulsionLinePowerMode>& PowerMode() const;
        const Source<bool>& HybridDieselIsAvailable() const;
        const Source<bool>& HybridElectricIsAvailable() const;
        const Source<bool>& HybridGenerationIsAvailable() const;
        const Source<bool>& HybridBoostIsAvailable() const;
        const Source<bool>& PowerModeIsLocked() const;
        const Source<bool>& ZeroThrustElectricStopIsActive() const;
        const Source<HamJet::Types::AVX3Types::PropulsionLineEvent>& UpcomingEvent() const;
        const Source<HamJet::Types::HJTypes::TimeIntervalShorter>& UpcomingEventCountdown() const;
        bool PowerModeIsAvailable( HamJet::Types::AVX3Types::PropulsionLinePowerMode powerMode ) const;

        void AddHybridOutputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfHybridOutputSources = sizeof( HybridOutputSources );

        const Source<bool>& ElectricMachineForcedNeutral() const;
        const Source<bool>& ElectricMachineInLocal() const;
        void AddElectricMachineStatusSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfElectricMachineStatusSources = sizeof( ElectricMachineStatusSources );

        const Source<HamJet::Types::HJTypes::ShaftBrakeStatus>& ShaftBrakeStatus() const;
        const Source<bool>& PowerLimitIsActive() const;
        void AddShaftStatusSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfShaftStatusSources = sizeof( ShaftStatusSources );

        const Source<bool>& DPIsAvailable() const;
        const Source<bool>& DPIsOverridden() const;
        const Source<uint8_t>& DPxIsAllowedFlags() const;
        const Source<HamJet::Types::HJTypes::AngleDegreesBipolar>& AzimuthFeedback() const;
        const Source<HamJet::Types::HJTypes::Signal>& MagnitudeFeedback() const;
        void AddDPInterfaceSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfDPInterfaceSources = sizeof( DPInterfaceSources );

        const Source<HamJet::Types::HJTypes::IncDec>& IndicationOpenLoopSteeringFeedback() const;
        const Source<HamJet::Types::HJTypes::IncDec>& IndicationOpenLoopReverseFeedback() const;
        const Source<HamJet::Types::HJTypes::PercentageBipolarShortish>& IndicationSteeringFeedback() const;
        const Source<HamJet::Types::HJTypes::PercentageBipolarShortish>& IndicationReverseFeedback() const;
        const Source<HamJet::Types::HJTypes::RPM>& IndicationJetShaftSpeedFeedback() const;
        const Source<HamJet::Types::HJTypes::PercentageShort>& IndicationElectricThrottleContributionFeedback() const;
        void AddIndicationFeedbackSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfIndicationFeedbackSources = sizeof( IndicationFeedbackSources );

        const Source<HamJet::Types::HJTypes::Signal>& ControlThrottleFeedback() const;
        // This non-const overload is only required to allow the Unit Tests to "cheat":
        Source<HamJet::Types::HJTypes::GearboxState>& ControlShaftEngagementFeedback();
        const Source<HamJet::Types::HJTypes::GearboxState>& ControlShaftEngagementFeedback() const;
        const Source<bool>& ControlGearShiftInhibited() const;
        const Source<bool>& ControlForcedNeutral() const;
        const Source<bool>& GearboxHighRatioIsEngaged() const;
        // NOTE: This ONLY adds the Control Throttle and Shaft Engagement Feedback sources!
        // If you want ALL of the Control Feedback sources, use AddControlFeedbackSources() below...
        // BUT DO NOT USE BOTH!!! That will add the Common ones TWICE!!!
        void AddCommonControlFeedbackSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfCommonControlFeedbackSources = sizeof( CommonControlFeedbackSources );

        const Source<HamJet::Types::HJTypes::PercentageBipolar>& ControlSteeringFeedback() const;
        const Source<HamJet::Types::HJTypes::PercentageBipolar>& ControlReverseFeedback() const;
        // These non-const overloads are only required to allow the Unit Tests to "cheat":
        Source<HamJet::Types::HJTypes::SignalBipolar>& ControlXFeedback();
        const Source<HamJet::Types::HJTypes::SignalBipolar>& ControlXFeedback() const;
        Source<HamJet::Types::HJTypes::SignalBipolar>& ControlYFeedback();
        const Source<HamJet::Types::HJTypes::SignalBipolar>& ControlYFeedback() const;
        // NOTE: This also adds the 'Common' Control Feedback sources (Throttle and Shaft Engagement)!
        void AddControlFeedbackSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfControlFeedbackSources = sizeof( ControlFeedbackSources ) + SizeOfCommonControlFeedbackSources;

        const Source<HamJet::Types::AVX3Types::GearboxControlStatus>& RemoteGearboxControlStatus() const;
        const Source<bool>& BackupGearboxControlAvailable() const;
        const Source<bool>& LocalGearboxControlAvailable() const;

        void AddShaftEngagementControlStatusSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfShaftEngagementControlStatusSources = sizeof( ShaftEngagementControlStatusSources );

        const Source<HamJet::Types::HJTypes::Voltage>& SupplyAVoltage() const;
        const Source<HamJet::Types::HJTypes::Voltage>& SupplyBVoltage() const;
        const Source<HamJet::Types::HJTypes::Discrete>& SupplyAStatus() const;
        const Source<HamJet::Types::HJTypes::Discrete>& SupplyBStatus() const;
        void AddSupplyABSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfSupplyABSources = sizeof( SupplyABSources );

        const Source<HamJet::Types::AVX3Types::PropulsionLineMode>& NextMode() const;
        const Source<HamJet::Types::HJTypes::DirectPropulsionControlPriority>& NextDirectPropulsionPriority() const;
        void AddNextModeSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfNextModeSources = sizeof( NextModeSources );


        const Source<HamJet::Types::HJTypes::TimeIntervalTremendouslyHighLong>& JetOperatingTime() const;
        void AddJetOperatingTimeSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfJetOperatingTimeSource = sizeof( AutoSource<HamJet::Types::HJTypes::TimeIntervalTremendouslyHighLong> );

        void AddAllOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAllOptionalSources =
            SizeOfEmergencyDisengageSources +
            SizeOfIndicationFeedbackSources +
            SizeOfControlFeedbackSources +
            SizeOfShaftEngagementControlStatusSources +
            SizeOfSupplyABSources +
            SizeOfHybridOutputSources +
            SizeOfElectricMachineStatusSources +
            SizeOfShaftStatusSources +
            SizeOfJetOperatingTimeSource;
            // NOTE: Excludes:
            // InterlocksOverridden Source
            // JetSetupInProgress Source
            // DirectControlPriority Source
            // DPInterface Sources
            // NextMode Sources

        // Model
        void SetParentSystem( SystemModel& parentSystem );
        SystemModel* ParentSystem() const { return _pparentSystem; }

        void LinkSourceOwner( AVX3::PropulsionOutputController& propulsionOutputController );
        AVX3::PropulsionOutputController* PropulsionOutputController() const { return _ppropulsionOutputController; }

        void LinkSourceOwner( AVX3::PropulsionErrorController& propulsionErrorController );
        AVX3::PropulsionErrorController* PropulsionErrorController() const { return _ppropulsionErrorController; }

        /// PropulsionLineUnitMonitors come in pairs, one for each side of the Propulsion-Line Bus
        static constexpr uint32_t PropulsionLineUnitMonitorCount = 2;
        void LinkSourceOwner( AVX3::PropulsionLineUnitMonitor& propulsionUnitMonitorA,
                              AVX3::PropulsionLineUnitMonitor& propulsionUnitMonitorB );
        AVX3::PropulsionLineUnitMonitor* PropulsionLineUnitMonitor( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const;

        void LinkSourceOwner( AVX3::BackupDemandController& backupDemandController );
        AVX3::BackupDemandController* BackupDemandController() const { return _pbackupDemandController; }

        void LinkSourceOwner( AVX3::BackupUnitMonitor& backupUnitMonitor );
        AVX3::BackupUnitMonitor* BackupUnitMonitor() const { return _pbackupUnitMonitor; }

        void LinkSourceOwner( AVX3::LocalDemandController& localDemandController );
        AVX3::LocalDemandController* LocalDemandController() const { return _plocalDemandController; }

        void LinkSourceOwner( AVX3::JetSteering& systemFunction );
        AVX3::JetSteering* JetSteering() const { return _pjetSteering; }
        void LinkSourceOwner( AVX3::JetReverse& systemFunction );
        AVX3::JetReverse* JetReverse() const { return _pjetReverse; }

        void LinkSourceOwner( AVX3::Engine& engine );
        AVX3::Engine* Engine() { return _pengine; }
        const AVX3::Engine* Engine() const { return _pengine; }

        void LinkSourceOwner( AVX3::Gearbox& gearbox );
        AVX3::Gearbox* Gearbox() { return _pgearbox; }
        const AVX3::Gearbox* Gearbox() const { return _pgearbox; }

        void LinkSourceOwner( AVX3::FFSController& ffsController );
        AVX3::FFSController* FFSController() { return _pffsController; }
        const AVX3::FFSController* FFSController() const { return _pffsController; }

        void LinkSourceOwner( AVX3::IOExpander& systemFunction );
        AVX3::IOExpander* IOExpander() const { return _pioExpander; }

        void LinkSourceOwner( AVX3::DirectPropulsionController& systemFunction );
        AVX3::DirectPropulsionController* DirectPropulsionController( uint_fast8_t index ) const;
        AVX3::DirectPropulsionController* DirectPropulsionController( HamJet::Types::HJTypes::DirectPropulsionControlPriority targetPriority ) const;
        AVX3::DirectPropulsionController* DirectPropulsionController( HamJet::Types::AVX3Types::DesignReference targetReference ) const;

        void LinkSourceOwner( AVX3::ExternalHybridControlInterface& systemFunction );
        AVX3::ExternalHybridControlInterface* ExternalHybridControlInterface() { return _pexternalHybridControlInterface; }
        const AVX3::ExternalHybridControlInterface* ExternalHybridControlInterface() const { return _pexternalHybridControlInterface; }

        void LinkSourceOwner( AVX3::ElectricalSystemController& electricalSystemController );
        AVX3::ElectricalSystemController* ElectricalSystemController() const { return _pelectricalSystemController; }

        using ElectricMachineInterfaceArray = HamJet::RTE::Collections::ReferenceVector<ElectricMachineInterface,
                                                                               SystemConstraints::MaximumElectricMachineInterfacesPerPropulsionLine>;

        void AddElectricMachineInterface( AVX3::ElectricMachineInterface& electricMachineInterface );
        ElectricMachineInterfaceArray& ElectricMachineInterfaces() { return _electricMachineInterfaces; }
        const ElectricMachineInterfaceArray& ElectricMachineInterfaces() const { return _electricMachineInterfaces; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Propulsion-Line Mode, Emergency Disengage, Shaft-Engagement Control and
        /// Hybrid Output Sources by processing PropulsionLineStatus messages (expected from Propulsion Line Control Nodes)
        static void UpdatePropulsionLineMode( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update IndicationFeedback Sources by processing PropulsionIndicationFeedback messages
        /// (expected from Propulsion Line Control Nodes)
        static void UpdateIndicationFeedback( const HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update DirectSurfaceControlFeedback Sources by processing PropulsionControlFeedback messages
        /// (expected from Propulsion Line Control Nodes)
        static void UpdateDirectSurfaceControlFeedback( const HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback& message,
                                                        AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update VectorControlFeedback Sources by processing PropulsionVectorControlFeedback messages
        /// (expected from Propulsion Line Control Nodes)
        static void UpdateVectorControlFeedback( const HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback& message,
                                                 AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update SupplyABStatus Sources by processing SupplyStatus messages
        /// (expected from Propulsion Line Control Nodes)
        static void UpdateSupplyABStatus( const HamJet::Protocols::AVX3Protocol::SupplyStatus& message,
                                          AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update DPInterface Sources by processing DirectPropulsionControlFeedback messages
        /// (expected from  Propulsion Line Control Nodes)
        static void Update( const HamJet::Protocols::AVX3Protocol::DirectPropulsionControlFeedback& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update the Jet Operating Time by processing PropulsionLineCounters messages
        /// (expected from Propulsion Line Control Nodes)
        static void UpdatePropulsionLineCounters( const HamJet::Protocols::AVX3Protocol::PropulsionLineCounters& message,
                                                  AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Determines if a given Propulsion-Line is "Available" as availability is defined by Systems
        /// Currently Available means that the Propulsion-Line's gearbox is NotFitted or in Drive
        ///
        bool IsAvailable() const;

    private:
        // Triggers

        /// Indicates, to any handlers, that the Propulsion-Line Mode, Emergency Disengage,
        /// Shaft-Engagement Control or Hybrid Output sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(PropulsionLineModeUpdated, Function)
        ///
        static void PropulsionLineModeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Indication Feedback sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(IndicationFeedbackUpdated, Function)
        ///
        static void IndicationFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Throttle Control Feedback sources have been updated,
        /// or have been 'Ticked'
        /// Please note that ControlShaftEngagementFeedbackUpdated and one of DirectSurface/VectorControlFeedbackUpdated will also be triggered after this.
        /// Please subscribe to one of these triggers to avoid double-triggered.
        ///
        /// @attribute Trigger(ControlThrottleFeedbackUpdated, Function)
        ///
        static void ControlThrottleFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Shaft-Engagement Control Feedback sources have been updated,
        /// or have been 'Ticked'
        /// Please note that ControlThrottleFeedbackUpdated and one of DirectSurface/VectorControlFeedbackUpdated will also be triggered after this.
        /// Please subscribe to one of these triggers to avoid double-triggered.
        ///
        /// @attribute Trigger(ControlShaftEngagementFeedbackUpdated, Function)
        ///
        static void ControlShaftEngagementFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the S/R Control Feedback sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(DirectSurfaceControlFeedbackUpdated, Function)
        ///
        static void DirectSurfaceControlFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Vector X/Y Control Feedback sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(VectorControlFeedbackUpdated, Function)
        ///
        static void VectorControlFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Power Supply sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(SupplyABStatusUpdated, Function)
        ///
        static void SupplyABStatusUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the DP Interface sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(DPInterfaceUpdated, Function)
        ///
        static void DPInterfaceUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Jet Operating Time has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(JetOperatingTimeUpdated, Function)
        ///
        static void JetOperatingTimeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags );


        // Helper functions
        /// The rate at which some of the Sources in this Propulsion-Line are sent depends on the Propulsion-Line Mode.
        ///
        void UpdatePropulsionLineModeDependentSourceTimeouts();


        // Properties
        HamJet::Types::HJTypes::PropulsionLineLocation _boundLocation;
        HamJet::Types::HJTypes::JetRole _role;
        bool _shaftEngagementControlIsFitted;
        bool _gearboxBackflushIsFitted;
        bool _electricBackflushIsFitted;
        // Sources
        AVX3PotentialSourceData _propulsionLineStatusGroupData;
        GroupedAutoSource<HamJet::Types::AVX3Types::PropulsionLineMode> _mode;
        GroupedAutoSource<bool> _propulsionLineIndicationIsEnabled;
        EmergencyDisengageSources* _pemergencyDisengageSources;
        GroupedAutoSource<bool>* _pinterlocksOverridden;
        GroupedAutoSource<bool>* _pjetSetupInProgress;
        GroupedAutoSource<HamJet::Types::HJTypes::DirectPropulsionControlPriority>* _pdpInControlPriority;
        HybridOutputSources* _phybridOutputSources;
        ShaftEngagementControlStatusSources* _pshaftEngagementControlSources;
        ElectricMachineStatusSources* _pelectricMachineStatusSources;
        ShaftStatusSources* _pshaftStatusSources;
        AVX3PotentialSourceData _dpInterfaceGroupData;
        DPInterfaceSources* _pdpInterfaceSources;

        AVX3PotentialSourceData _indicationFeedbackGroupData;
        IndicationFeedbackSources* _pindicationFeedbackSources;

        AVX3PotentialSourceData _directSurfaceControlFeedbackGroupData;
        AVX3PotentialSourceData _vectorControlFeedbackGroupData;
        ControlFeedbackSources* _pcontrolFeedbackSources;

        AVX3PotentialSourceData _commonControlFeedbackGroupData;
        CommonControlFeedbackSources* _pcommonControlFeedbackSources;


        AVX3PotentialSourceData _supplyStatusGroupData;
        SupplyABSources* _psupplyABSources;

        NextModeSources* _pnextModeSources;

        // NOTE - Make this a grouped source if we add any more propulsion-line counters
        AutoSource<HamJet::Types::HJTypes::TimeIntervalTremendouslyHighLong>* _pjetOperatingTimeSource;

        // Model
        SystemModel* _pparentSystem;

        // Linked Source Owners
        AVX3::PropulsionOutputController* _ppropulsionOutputController;
        AVX3::PropulsionErrorController* _ppropulsionErrorController;
        AVX3::PropulsionLineUnitMonitor* _ppropulsionLineUnitMonitors[PropulsionLineUnitMonitorCount];
        AVX3::BackupDemandController* _pbackupDemandController;
        AVX3::BackupUnitMonitor* _pbackupUnitMonitor;
        AVX3::LocalDemandController* _plocalDemandController;
        // PENDING: Consider renaming Jet, Engine, and Gearbox to JetManager, EngineManager, and GearboxManager
        AVX3::JetSteering* _pjetSteering;
        AVX3::JetReverse* _pjetReverse;
        AVX3::Engine* _pengine;
        AVX3::Gearbox* _pgearbox;
        AVX3::FFSController* _pffsController;
        AVX3::IOExpander* _pioExpander;
        AVX3::DirectPropulsionController* _pdpControllers[SystemConstraints::MaximumDPUnitsPerPropulsionLineBus];
        AVX3::ExternalHybridControlInterface* _pexternalHybridControlInterface;
        AVX3::ElectricalSystemController* _pelectricalSystemController;
        ElectricMachineInterfaceArray _electricMachineInterfaces;

    };
}
// namespace HamJet::Models::SystemModels::AVX3
